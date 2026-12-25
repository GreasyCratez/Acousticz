// Acousticz and Electricz: what the player relies on, checked on the real plugin class (no host).
// Tuning, silence after loading, strums on the beat, chord pads, patterns written into the grid, the song lane, every
// factory program, and a stress run at three sample rates with blocks of 1 to 512.
#include "gz_test_first.h"
using E = mpc::MidiEvent;

struct Tested : PLUGIN { using PLUGIN::player_; using PLUGIN::strings_; };
static Rig<Tested> rig;

static E pedal(int v) { E e; e.size = 3; e.data[0] = 0xB0; e.data[1] = 64; e.data[2] = (uint8_t)v; return e; }
// the KEYS buttons: every key plays, at once, whatever the MPC is doing, and stops when it is let go
template <class R> static void byHand(R& rig, int strings)
{
    char s[240];
    static const char* const names[] = { "PADS", "CHORD", "STRINGS", "NOTES" };
    for (int mode = 1; mode < 4; ++mode)
    {
        int dead = 0, rings = 0, tries = 0; std::string which;
        for (bool running : { false, true })
        {
            rig.open(); rig.p->set(kkeymode, (float)mode); rig.p->set(kcouple, 0); rig.p->set(krelease, 10); rig.run(0.1); rig.playing = running; rig.ppq = 0.13;
            for (int k = 24; k <= 108; ++k)
            {
                rig.block(128, { E::noteOn(0, k, 100) }); const float a = rig.run(0.06); rig.run(0.05);
                rig.block(128, { E::noteOff(0, k) }); rig.run(0.55); const float b = rig.run(0.03);
                ++tries; if (a < 0.012f) { ++dead; which += " " + std::to_string(k); } if (b > 0.25f * a) { ++rings; which += " (" + std::to_string(k) + ")"; }
            }
        }
        std::snprintf(s, sizeof s, "KEYS on %s: all keys 24 to 108 sound within 60 ms and stop (%d of %d silent, %d ring on)", names[mode], dead, tries, rings);
        check(!dead && !rings, s + which.substr(0, 90));
        rig.open(); rig.p->set(kkeymode, (float)mode); rig.block(128);
        rig.block(32, { E::noteOn(0, 55, 100), E::noteOff(0, 55, 20) }); const float a = rig.run(0.2); rig.run(2.5); const float b = rig.run(0.1);
        std::snprintf(s, sizeof s, "KEYS on %s: a key shorter than its stroke still plays and stops (%.3f, then %.4f)", names[mode], a, b); check(a > 0.01f && b < 0.01f, s);
        rig.open(); rig.p->set(kkeymode, (float)mode); rig.block(128);
        rig.block(128, { pedal(127) }); rig.block(128, { E::noteOn(0, 55, 100) }); rig.run(0.1); rig.block(128, { E::noteOff(0, 55) }); rig.run(0.5); const float c = rig.run(0.1);
        rig.block(128, { pedal(0) }); rig.run(1.5); const float d = rig.run(0.1);
        std::snprintf(s, sizeof s, "KEYS on %s: the pedal holds it, and lets it go (%.3f, then %.4f)", names[mode], c, d); check(c > 0.01f && d < 0.3f * c, s);
    }
    rig.open(); rig.p->set(kkeymode, 2); rig.p->set(kcouple, 0); rig.block(128);
    int right = 0; static const int white[6] = { 0, 2, 4, 5, 7, 9 };
    for (int oct = 0; oct < 4; ++oct) for (int i = 0; i < strings; ++i)
    {
        rig.run(1.2); rig.block(128, { E::noteOn(0, 48 + 12 * oct + white[i], 100) }); rig.run(0.03);
        int most = 0; for (int q = 1; q < strings; ++q) if (rig.p->strings_.level(q) > rig.p->strings_.level(most)) most = q;
        const int pc = (((int)std::lround(rig.p->strings_.note(i)) - (int)rig.p->get(kc1r)) % 12 + 12) % 12;
        right += most == i && (gz::typeTones((int)rig.p->get(kc1t)) >> pc & 1); rig.block(128, { E::noteOff(0, 48 + 12 * oct + white[i]) });
    }
    std::snprintf(s, sizeof s, "STRINGS: the white keys are the strings, on notes of the chord (%d of %d)", right, 4 * strings); check(right == 4 * strings, s);
    { std::string t; check(!rig.p->formatValue(kkeychord, 1, t) && !rig.p->formatValue(kkeymode, 1, t), "the Key Chord list has its names (the plugin does not blank them)"); }
    rig.open(); rig.p->set(kkeymode, 1); rig.p->set(kkeychord, 5); rig.block(128); rig.p->setProgram(5); rig.block(128); rig.block(128);
    check(rig.p->get(kkeymode) == 1 && rig.p->get(kkeychord) == 5, "a program leaves KEYS and its chord alone");
    rig.open(); rig.run(0.1); rig.p->set(kkeychord, 3); rig.block(128); check(rig.p->get(kkeymode) == 1 && rig.p->get(kkeychord) == 3, "choosing a chord for the keys turns CHORD on");
    rig.p->set(kp3, 1); rig.block(128); rig.block(128); check(rig.p->get(kkeychord) == rig.p->get(kc3t) + 1, "with CHORD on, a chord pad on the screen puts its kind on the keys");
    rig.open(); rig.run(0.1); rig.block(128, { E::noteOn(0, 36, 100) }); rig.run(0.5); rig.p->set(kkeymode, 3); rig.run(2.5); const float q = rig.run(0.2);
    rig.block(128, { E::noteOff(0, 36) }); rig.p->set(kkeymode, 0); const float r = rig.run(0.5);
    check(q < 0.01f && r < 0.01f, "another KEYS button ends what the old one held, and it does not come back");
}

static void chordKeys()                                                // the same chord all the way up the neck
{
    char s[240]; int bad = 0, tries = 0, wide = 0, thin = 0, exact = 0, could = 0; std::string which;
    for (int tun = 0; tun < gz::kTunings; ++tun) for (int voicing = 0; voicing < gz::kVoicings; ++voicing) for (int type = 0; type < gz::kTypes; ++type) for (int key = 24; key <= 108; ++key)
    {
        const gz::Frets r = gz::Fretting::rooted(key, type, tun, voicing);
        const uint16_t tones = gz::typeTones(voicing == gz::kPower ? 11 : type);
        int low = 999, lo = 99, hi = 0, n = 0; bool in = true; uint16_t have = 0;
        for (int i = 0; i < 6; ++i) if (r.f[i] >= 0)
        {
            const int note = gz::tuning(tun).open[i] + r.f[i], pc = (((note - key) % 12) + 12) % 12;
            ++n; low = std::min(low, note); in = in && (tones >> pc & 1) && r.f[i] <= 24; have |= (uint16_t)(1u << pc);
            if (r.f[i] > 0) { lo = std::min(lo, r.f[i]); hi = std::max(hi, r.f[i]); }
        }
        ++tries;
        if (!in || n < 1 || (low - key) % 12) { ++bad; if (which.size() < 80) which += " " + std::to_string(tun) + "/" + std::to_string(voicing) + "/" + std::to_string(type) + "/" + std::to_string(key); }
        wide += hi - lo > 4; thin += n < 2;
        if (tun == 0 && key >= 40 && key <= 72) { ++could; exact += low == key; }
    }
    std::snprintf(s, sizeof s, "CHORD: every key has its own chord with the key at the bottom (%d of %d wrong, %d hands too wide, %d of one string)", bad, tries, wide, thin);
    check(!bad && !wide && thin < tries / 50, s + which);
    std::snprintf(s, sizeof s, "CHORD: E2 to C5 sit exactly on their key (%d of %d)", exact, could); check(exact == could, s);
}

static double pitch(const std::vector<float>& x, double rate, double about)   // autocorrelation peak, interpolated
{
    const int N = 16384; const int off = (int)(0.35 * rate);
    auto ac = [&](int lag) { double s = 0; for (int i = 0; i < N; ++i) s += (double)x[off + i] * x[off + i + lag]; return s; };
    const int many = std::max(1, (int)(0.045 * about));                 // several periods at once: a finer ruler
    const int c = (int)(many * rate / about); int best = c; double top = -1e9;
    for (int k = (int)(c * 0.985); k <= (int)(c * 1.015) + 1; ++k) { const double v = ac(k); if (v > top) { top = v; best = k; } }
    const double a = ac(best - 1), b = top, d = ac(best + 1);
    return many * rate / (best + 0.5 * (a - d) / (a - 2 * b + d));
}

//     guitar_test basics | programs 0..3 | random 0..2 | hand      one part, so that they can run side by side (tools/build_all.py)
int main(int argc, char** argv)
{
    char s[200];
    const std::string part = argc > 1 ? argv[1] : "all"; const int slice = argc > 2 ? std::atoi(argv[2]) : -1;
    auto on = [&part](const char* w) { return part == "all" || part == w; };
    if (on("hand")) { chordKeys(); byHand(rig, 6); }
    if (on("basics")) {
    // nothing sounds by itself after loading, and the value the MPC nudges (parameter 0) is only the volume
    rig.open(); rig.p->set(0, rig.p->get(0));
    check(rig.run(3) < 1e-5f, "silent after loading");

    // pitch
    double worst = 0;
    for (int note : { 40, 45, 52, 57, 64, 69, 76 })
    {
        rig.open();
        for (int i = 0; i < Count; ++i) if (i < kSound && !(i >= kp1 && i <= kplatex)) rig.p->set(i, rig.p->param(i).def);
        rig.p->set(kplay, 3); rig.p->set(khuman, 0); rig.p->set(ktune, 0); rig.p->set(kcouple, 0);
        rig.block(128); rig.block(128, { E::noteOn(0, note, 100) }); rig.run(1.2);
        const double hz = 440 * std::pow(2.0, (note - 69) / 12.0), c = 1200 * std::log2(pitch(rig.l, rig.rate, hz) / hz);
        if (std::getenv("SHOW")) std::printf("     note %d %+.2f\n", note, c);
        if (std::fabs(c) > std::fabs(worst)) worst = c;
    }
    std::snprintf(s, sizeof s, "single notes in tune, E2 to E5 (furthest %+.1f cents)", worst); check(std::fabs(worst) < 6, s);

    // a pattern stands on the song's grid, whatever the block size
    for (int block : { 32, 128, 500 })
    {
        rig.open();
        for (int i = 0; i < 16; ++i) { rig.p->set(ks01 + i, i % 4 ? 0.f : 1.f); }
        rig.block(64); rig.p->set(kplay, 1); rig.p->set(khuman, 0); rig.p->set(kswing, 0); rig.p->set(ksrate, 1); rig.p->set(kspeed, 0); rig.p->set(ksong, 0);
        rig.block(64);
        rig.playing = true; rig.ppq = 3.9; rig.bpm = 97;
        double at[4] = {}; int found = 0, count = 0; float env = 0, sum = 0, old = 0; float best[4] = {}; bool down = false;   // an attack = a jump in the treble, 0.7 ms at a time
        while (rig.ppq < 7.4)
        {
            const double p0 = rig.ppq;
            if (!down) { rig.block(block, { E::noteOn(0, 36, 100) }); down = true; } else rig.block(block);
            for (int i = 0; i < block; ++i)
            {
                const double t = p0 + i * rig.bpm / (60 * rig.rate);
                const float a = rig.L[i] + rig.R[i]; sum += (a - old) * (a - old); old = a;
                if (++count < 32) continue;
                const float e = std::sqrt(sum / 32); sum = 0; count = 0;
                const int beat = (int)std::lround(t) - 4;                  // the sharpest rise near each beat
                if (beat >= 0 && beat < 4 && std::fabs(t - 4 - beat) < 0.3 && e / (env + 0.0005f) > best[beat]) { best[beat] = e / (env + 0.0005f); at[beat] = t; }
                env += 0.15f * (e - env);
            }
        }
        double off = 0;
        for (float b : best) found += b > 2;
        for (int k = 0; k < 4; ++k) { const double e = (at[k] - std::round(at[k])) * 60000 / rig.bpm; off = std::max(off, std::fabs(e)); }
        std::snprintf(s, sizeof s, "strums land on the beat, blocks of %d (%d found, furthest %.1f ms)", block, found, off);
        if (std::getenv("SHOW")) for (int k = 0; k < 4; ++k) std::printf("     %.4f\n", at[k]);
        check(found == 4 && off < 9, s);
    }

    // a chord pad on the screen plays without any key
    rig.open(); rig.p->set(kplay, 0); rig.block(128); rig.p->set(kp3, 1); check(rig.run(1) > 0.02f, "a chord pad on the screen plays");

    // the touch strip of PLAY: a tap plucks the string that is drawn under it (gz_geom.py STRING_Y: the middle of each sixth), a brush all six
    {
        int right = 0;
        for (int k = 0; k < 6; ++k)
        {
            rig.open(); rig.p->set(kplay, 0); rig.p->set(kcouple, 0); rig.block(128); rig.run(2.2);      // the picture keeps still for two seconds after a load
            rig.p->set(kplate, 1 - (k + 0.5f) / 6); rig.block(128); rig.run(0.25);
            int top = 0; for (int i = 1; i < 6; ++i) if (rig.p->get(kv6 + i) > rig.p->get(kv6 + top)) top = i;
            int moving = 0; for (int i = 0; i < 6; ++i) moving += rig.p->get(kv6 + i) > 0;
            right += top == k && moving == 1;                              // and only that one
        }
        std::snprintf(s, sizeof s, "a tap plucks the string under it (%d of 6)", right); check(right == 6, s);
        rig.open(); rig.p->set(kplay, 0); rig.block(128); rig.run(2.2); rig.p->set(kplate, 0.98f); rig.block(128); rig.run(0.02);
        for (int i = 1; i <= 8; ++i) { rig.p->set(kplate, 0.98f - 0.12f * i); rig.run(0.012); }
        rig.run(0.2);                                                  // the picture follows 24 times a second, eight values at a time
        int rang = 0; for (int i = 0; i < 6; ++i) rang += rig.p->get(kv6 + i) > 0;
        std::snprintf(s, sizeof s, "a brush down the strip rings the strings (%d of 6)", rang); check(rang == 6, s);
    }

    // choosing a pattern writes it into the grid; loading a program does not disturb its own grid
    rig.open(); rig.block(128);
    std::vector<float> before; for (int i = 0; i < 16; ++i) before.push_back(rig.p->get(ks01 + i));
    rig.p->set(kstrumpat, 5); rig.block(128); rig.block(128);
    bool moved = false; for (int i = 0; i < 16; ++i) moved |= rig.p->get(ks01 + i) != before[(size_t)i];
    check(moved, "the Strumming knob writes the grid");
    rig.p->set(ks02, 4); rig.block(128); check(rig.p->get(ks02) == 4, "one step stays as it was set");
    rig.p->set(kkey, 2); rig.block(128);
    { rig.p->set(kkey, 9); const float root = rig.p->get(kc1r); rig.block(128); check((int)(rig.p->get(kc1r) - root + 12) % 12 == 7, "Key moves the chords"); }

    }
    // every program: sounds, stays inside, stops after the key is released, sits in the middle
    if (on("programs")) {
    rig.open();
    int bad = 0; float loudest = 0; double slowest = 0, balance = 0; std::string which, heavy;
    for (int n = 0; n < rig.p->numPrograms(); ++n)
    {
        if (slice >= 0 && n % 4 != slice) continue;
        rig.open(44100, n); rig.playing = true; rig.spent = rig.seconds = 0;
        const int play = (int)rig.p->get(kplay);
        rig.block(128, { E::noteOn(0, play >= 3 ? 52 : 36, 100) });
        const float a = rig.run(2.5);
        double x = 1e-12, y = 1e-12; for (size_t i = 0; i < rig.l.size(); ++i) { x += rig.l[i] * rig.l[i]; y += rig.r[i] * rig.r[i]; }
        balance = std::max(balance, std::fabs(10 * std::log10(x / y)));
        if (rig.spent / rig.seconds > slowest) { slowest = rig.spent / rig.seconds; heavy = rig.p->programName(n); }
        rig.block(128, { E::noteOff(0, play >= 3 ? 52 : 36) }); rig.playing = false; rig.run(13); const float tail = rig.run(1);
        if (a < 0.03f || !rig.finite || rig.top > 1 || tail > 0.02f) { ++bad; which += std::string(" ") + rig.p->programName(n) + (tail > 0.02f ? "(rings on)" : ""); }
        loudest = std::max(loudest, rig.top);
    }
    std::snprintf(s, sizeof s, "%d programs play, stay in range and end (loudest %.2f)%s", rig.p->numPrograms(), loudest, which.c_str()); check(!bad, s);
    std::snprintf(s, sizeof s, "left and right agree within %.1f dB", balance); check(balance < 7, s);
    std::printf("     heaviest program %s: %.2f %% of one core of this computer\n", heavy.c_str(), 100 * slowest);

    }
    // anything at all, at any block size
    unsigned seed = 1; auto rnd = [&seed] { seed = seed * 1664525u + 1013904223u; return (seed >> 8) / 16777216.0f; };
    if (on("random")) for (int which = 0; which < 3; ++which)
    {
        if (slice >= 0 && which != slice) continue;
        const double sr = which == 0 ? 44100 : which == 1 ? 48000 : 96000;
        rig.open(sr); rig.inside = 0; rig.playing = true;
        for (int k = 0; k < 1500; ++k)
        {
            if (k % 3 == 0) { const int i = (int)(rnd() * kSound); const auto& q = rig.p->param(i); float v = q.min + rnd() * (q.max - q.min); if (q.kind != mpc::Param::Kind::Float) v = std::round(v); rig.p->set(i, v); }
            if (k % 200 == 199) rig.ppq = rnd() * 64;
            if (k % 40 == 39) rig.p->set(rnd() < 0.7f ? kkeymode : kkeychord, std::floor(rnd() * 4));
            if (k % 50 == 49) rig.block(16, { pedal(rnd() < 0.5f ? 0 : 127) });
            if (k % 333 == 332) rig.p->setProgram((int)(rnd() * rig.p->numPrograms()));
            const int n = 1 + (int)(rnd() * 511), note = 24 + (int)(rnd() * 72);
            if (rnd() < 0.3f) rig.block(n, { E::noteOn(0, note, 1 + (int)(rnd() * 126)) });
            else if (rnd() < 0.4f) rig.block(n, { E::noteOff(0, note) });
            else rig.block(n);
        }
        std::snprintf(s, sizeof s, "random use at %.0f Hz (peak %.2f)", sr, rig.top); check(rig.finite && rig.top <= 1, s);
        std::snprintf(s, sizeof s, "process() allocates nothing (%ld)", rig.inside); check(!rig.inside, s);
    }
    std::printf(failures ? "%d FAILED\n" : "all passed\n", failures);
    return failures != 0;
}
