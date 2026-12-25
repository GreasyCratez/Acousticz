// gz_guitar.h - what Acousticz and Electricz have in common as plugins: MIDI, parameters, the sequencer grids, the screen.
// The plugin's own .cpp derives from gz::Guitar and adds what the strings go through (a body, or pickups and an amp).
//
// Threads: prepare() and reset() may come from the MPC's screen thread while process() runs, so they only leave a note.
// Changing a value by hand and loading a project look different: a load changes many parameters in one block. Only a lone
// change counts as a touch (a chord pad strums, a pattern knob writes its grid); a load never makes a sound by itself.
//
// The very last two parameters, after the pictures, are the player's own: what the keys are (KEYS) and the chord they play.
// Programs stop before them, so choosing one leaves them alone, and a project saved without them plays as it always did.
//
// SPDX-License-Identifier: MIT
#pragma once

#include "gp_params.h"
#include "gp_bank.h"
#include "gz_player.h"

namespace gz {

class Guitar : public mpc::Plugin
{
public:
    explicit Guitar(const mpc::PluginInfo& info) : mpc::Plugin(info)
    {
        using namespace gp;
        std::vector<float> seed((size_t)Count);
        for (int i = 0; i < Count; ++i)
        {
            mpc::Param d = descriptor(i);
            if ((i >= kSound && i < kShown) || (i >= kp1 && i <= kplatex)) d.automatable = false;
            addParam(d);
            seed[(size_t)i] = d.def;
            shownNow_[i] = d.def; last_[i] = d.def;
        }
        for (const auto& b : factoryBank)
        {
            std::vector<float> p = seed;
            bool strum = false, tab = false, song = false;
            for (int j = 0; j < b.count; ++j)
            {
                const int id = b.values[j].id;
                p[(size_t)id] = b.values[j].value;
                strum |= id >= ks01 && id < ka01; tab |= id >= kn601 && id < kl1; song |= id >= kc1r && id <= kc8t;
            }
            auto put = [&p](int i, float v) { p[(size_t)i] = v; };
            if (!strum) strumGrid(pick(p[kstrumpat], kStrums), put);
            if (!tab) tabGrid(pick(p[kpickpat], kPickings), put);
            if (!song) changes(pick(p[kprog], kSongs), pick(p[kkey], 12), put);
            p.resize((size_t)kShown);
            addProgram(b.name, p);
        }
    }

    bool formatValue(int i, float v, std::string& out) override
    {
        using namespace gp;
        if (i >= kShown) return false;
        if (i == kkeymode || i == kkeychord) return false;             // added after the picture-only ones, but read on screen
        if (i >= kSound || (i >= kp1 && i <= kplatex)) { out.clear(); return true; }
        char b[24];
        if (i == kcapo || i == kposition) { if (v < 0.5f) out = i == kcapo ? "None" : "Nut"; else { std::snprintf(b, sizeof b, "Fret %d", (int)(v + 0.5f)); out = b; } return true; }
        if (own(i, v, out)) return true;
        if (i == kbar && std::fabs(v) < 0.05f) { out = "Off"; return true; }
        const char* u = unitOf[i];
        if (!*u) return false;
        out = param(i).display(v) + " " + u;
        return true;
    }
    void prepare(double, int) override { clear_.store(true, std::memory_order_release); }
    void reset() override { clear_.store(true, std::memory_order_release); }

    void process(mpc::ProcessContext& ctx) override
    {
        using namespace gp;
        if (ctx.numOutputs < 1) return;
        const float rate = ctx.sampleRate >= 16000 && ctx.sampleRate <= 192000 ? (float)ctx.sampleRate : 44100.0f;
        const bool fresh = clear_.exchange(false, std::memory_order_acq_rel) || rate != fs_;
        if (fresh)
        {
            fs_ = rate;
            strings_.prepare(rate); player_.prepare(rate); begin(rate);
            vol_ = -1; phase_ = 0; squeak_ = 0; quiet_ = (int)(2 * rate); looks_ = 0; queueN_ = 0; oneShot_ = false;
        }
        read(fresh);
        hands();
        double bpm = ctx.transport.bpm;
        if (!ctx.transport.tempoValid || !(bpm >= 20 && bpm <= 400)) bpm = 120;
        Clock c; c.playing = ctx.transport.playing; c.ppq = ctx.transport.ppqValid; c.bpm = bpm; c.pos = ctx.transport.ppqPos;
        player_.clock(c);
        derive(p_);

        int e = 0, done = 0;
        float l[Player::kTick], r[Player::kTick];
        const float gain = dbGain(p_[kvolume]);
        if (vol_ < 0) vol_ = gain;
        while (done < ctx.numFrames)
        {
            while (e < ctx.numMidiEvents && ctx.midi[e].sampleOffset <= done) midi(ctx.midi[e++]);
            if (phase_ == 0)
            {
                strings_.levels();
                player_.tick(strings_);
                feel_.bend = player_.bendNow + p_[ktune] * 0.01f;
                strings_.set(feel_); strings_.tick(Player::kTick);
                if (player_.squeak > 0) { if (player_.playing() || strings_.count()) { squeak_ = player_.squeak * p_[ksqueak] * 0.01f; squeakHz_ = 1500 + 900 * rng_.uni(); } player_.squeak = 0; }
            }
            int n = std::min(Player::kTick - phase_, ctx.numFrames - done);
            if (e < ctx.numMidiEvents) n = std::min(n, std::max(1, ctx.midi[e].sampleOffset - done));
            voice(l, r, n);
            for (int i = 0; i < n; ++i)
            {
                vol_ += 0.002f * (gain - vol_);
                ctx.outputs[0][done + i] = soft(l[i] * vol_);
                if (ctx.numOutputs > 1) ctx.outputs[1][done + i] = soft(r[i] * vol_);
            }
            phase_ = (phase_ + n) % Player::kTick;
            done += n;
        }
        while (e < ctx.numMidiEvents) midi(ctx.midi[e++]);
        flush();
        show(ctx.numFrames);
    }

protected:
    // ---- the plugin's own part ------------------------------------------------------------------------------------------
    virtual void begin(float fs) = 0;                                  // audio thread: clear everything, allocate nothing
    virtual void derive(const float* p) = 0;                           // parameters -> settings, once a block
    virtual void voice(float* l, float* r, int n) = 0;                 // up to kTick samples; calls strings_.run() for each
    virtual void flush() {}
    virtual int glow() { return -1; }                                  // a last picture of the plugin's own, or -1
    virtual bool own(int, float, std::string&) { return false; }

    // fingers sliding on wound strings
    float handNoise()
    {
        if (squeak_ < 0.0005f) return 0;
        squeak_ *= 1 - 22.0f / fs_; squeakHz_ += (squeakHz_ > 900 ? -5500.0f : 0.0f) / fs_;
        const float w = kTau * squeakHz_ / fs_, x = rng_.bi() * squeak_ * 0.05f;
        sLow_ += w * sBand_; const float high = x - sLow_ - 0.12f * sBand_; sBand_ += w * high;
        return sBand_;
    }

    float fs_ = 0, p_[gp::Count] = {};
    Strings strings_;
    Player player_;
    Strings::Feel feel_;
    Rng rng_;

private:
    static constexpr int kShown = gp::kkeymode;                        // one past the last picture
    static float soft(float x)
    {
        const float a = std::fabs(x);
        if (a <= 0.75f) return x;
        const float y = 0.75f + 0.25f * (1 - 1 / (1 + (a - 0.75f) * 4));
        return x < 0 ? -y : y;
    }
    template <class Put> static void strumGrid(int which, Put put)
    {
        const char* s = strumPattern(which).s;
        for (int k = 0; k < 16; ++k) { put(gp::ks01 + k, (float)stepKind(s[k])); put(gp::ka01 + k, stepAccent(s[k]) ? 1.0f : 0.0f); }
    }
    template <class Put> static void tabGrid(int which, Put put)
    {
        uint8_t b[16];
        pickingBits(which, b);
        for (int i = 0; i < 6; ++i) for (int k = 0; k < 16; ++k) put(gp::kn601 + 16 * i + k, b[k] >> i & 1 ? 1.0f : 0.0f);
    }
    template <class Put> static void changes(int which, int key, Put put)
    {
        const Song& s = song(which);
        for (int k = 0; k < 8; ++k)
        {
            put(gp::kc1r + 2 * k, (float)((key + s.chord[k][0]) % 12)); put(gp::kc1r + 2 * k + 1, (float)s.chord[k][1]);
            put(gp::kl1 + k, (float)(s.lane[k] - 1));
        }
        put(gp::ksonglen, (float)s.len);
    }

    // a value of ours: change it, and tell the MPC a few a block
    void put(int i, float v)
    {
        if (std::fabs(get(i) - v) > 1e-4f) set(i, v);
        p_[i] = last_[i] = v;
        if (!queued_[i]) { queued_[i] = true; queue_[queueN_++] = i; }
    }

    void read(bool fresh)
    {
        using namespace gp;
        int changed[8], n = 0;
        for (int i = 0; i < kSound; ++i)
        {
            float v = get(i);
            if (!std::isfinite(v)) v = param(i).def;
            p_[i] = v;
            if (v != last_[i]) { if (n < 8) changed[n] = i; ++n; last_[i] = v; }
        }
        const float set = get(kkeychord); const bool chosen = set != setOld_; setOld_ = set;
        if (fresh || n >= 5)                                           // a project or a program: take it as it is
        {
            if (n >= 5) quiet_ = std::max(quiet_, (int)(1.0f * fs_));
            player_.finger(1 - p_[kplate], p_[kplatex], true);
            return;
        }
        auto write = [this](int i, float v) { if (std::fabs(p_[i] - v) > 1e-4f) put(i, v); };
        bool plate = false;
        for (int q = 0; q < n; ++q)
        {
            const int i = changed[q];
            if (i >= kp1 && i <= kp8) { tapped_[i - kp1] = true; }
            else if (i == kplate || i == kplatex) plate = true;
            else if (i == kstrumpat) strumGrid(pick(p_[i], kStrums), write);
            else if (i == kpickpat) tabGrid(pick(p_[i], kPickings), write);
            else if (i == kprog) changes(pick(p_[i], kSongs), pick(p_[kkey], 12), write);
            else if (i == kkey)                                        // the whole song moves to the new key
            {
                const int d = pick(p_[i], 12) - key_;
                for (int k = 0; k < 8; ++k) write(kc1r + 2 * k, (float)(((pick(p_[kc1r + 2 * k], 12) + d) % 12 + 12) % 12));
            }
        }
        if (plate) player_.finger(1 - p_[kplate], p_[kplatex], false);
        if (chosen && pick(get(kkeymode), kHandModes) != kHandChord) put(kkeymode, (float)kHandChord);      // a chord chosen for the keys: they play it
    }
    void hands()
    {
        using namespace gp;
        Hands& h = hands_;
        const float* p = p_;
        h.by = pick(get(kkeymode), kHandModes); h.set = pick(get(kkeychord), kTypes + 1);
        h.play = pick(p[kplay], kPlays); h.keys = pick(p[kkeys], kKeyModes); h.key = key_ = pick(p[kkey], 12); h.scale = pick(p[kscale], 4);
        h.tuning = pick(p[ktuning], kTunings); h.capo = pick(p[kcapo], 13); h.voicing = pick(p[kvoicing], kVoicings); h.position = pick(p[kposition], 13);
        h.hold = p[khold] > 0.5f; h.twelve = p[ktwelve] > 0.5f;
        for (int k = 0; k < 8; ++k) { h.chordRoot[k] = pick(p[kc1r + 2 * k], 12); h.chordType[k] = pick(p[kc1r + 2 * k + 1], kTypes); h.lane[k] = 1 + pick(p[kl1 + k], 8); }
        h.strumRate = pick(p[ksrate], 4); h.strumLen = pick(p[kslen], 17); h.pickRate = pick(p[kprate], 4); h.pickLen = pick(p[kplen], 17);
        for (int k = 0; k < 16; ++k)
        {
            h.steps[k] = (uint8_t)pick(p[ks01 + k], kStepKinds); h.accent[k] = p[ka01 + k] > 0.5f;
            uint8_t b = 0;
            for (int i = 0; i < 6; ++i) if (p[kn601 + 16 * i + k] > 0.5f) b |= (uint8_t)(1u << i);
            h.bits[k] = b;
        }
        h.swing = p[kswing] * 0.01f; h.speed = p[kspeed] * 0.01f; h.human = p[khuman] * 0.01f; h.upstroke = p[kupstroke] * 0.01f;
        h.velo = p[kvelo] * 0.01f; h.thumb = p[kthumb] * 0.01f; h.release = p[krelease] * 0.01f;
        h.pos = 0.045f * std::pow(10.5f, p[kpickpos] * 0.01f); h.edge = p[kedge] * 0.01f; h.scrape = p[kscrape] * 0.01f;
        h.vibrato = p[kvib] * 0.01f; h.vibRate = p[kvrate]; h.bendRange = p[kbend]; h.bar = p[kbar];
        h.song = pick(p[ksong], 3); h.songBars = pick(p[kbars], 4); h.songLen = pick(p[ksonglen], 9);
        player_.set(h);
        feel_.set = pick(p[kstrings], kStringSets); feel_.sustain = p[ksustain] * 0.01f; feel_.age = p[kage] * 0.01f; feel_.palm = p[kpalm] * 0.01f;
        feel_.buzz = p[kbuzz] * 0.01f; feel_.stiff = p[kstiff] * 0.01f; feel_.drone = p[kdrone] * 0.01f; feel_.couple = p[kcouple] * 0.01f;
        for (int k = 0; k < 8; ++k) if (tapped_[k]) { tapped_[k] = false; player_.tapChord(k); touched_[k] = true; if (h.by == kHandChord) put(kkeychord, (float)(h.chordType[k] + 1)); }   // and that is the chord on the keys
    }
    void midi(const mpc::MidiEvent& e)
    {
        if (e.isNoteOn()) player_.noteOn(strings_, e.note(), e.velocity());
        else if (e.isNoteOff()) player_.noteOff(strings_, e.note());
        else if (e.isPitchBend()) player_.bend(e.pitchBend() / 8192.0f);
        else if (e.isController())
        {
            if (e.controller() == 1) player_.wheel(e.controllerValue() / 127.0f);
            else if (e.controller() == 64) player_.pedal(e.controllerValue() >= 64);
            else if (e.controller() == 120 || e.controller() == 123) player_.allOff(strings_);
            else if (e.controller() == 121) { player_.wheel(0); player_.bend(0); }
        }
    }
    // ---- the screen: values we changed first, then the pictures, at most eight a block -------------------------------------
    void show(int frames)
    {
        using namespace gp;
        int sent = 0;
        while (queueN_ > 0 && sent < 8)
        {
            const int i = queue_[--queueN_];
            queued_[i] = false;
            notifyHostParameterChanged(i); ++sent;
        }
        const int lit = player_.playing() || strings_.count() > 0 || player_.sounded() ? player_.chordNow() : -1;
        for (int k = 0; k < 8; ++k)
        {
            const float want = lit == k ? 1.0f : 0.0f;
            if (p_[kp1 + k] != want || touched_[k]) { touched_[k] = false; put(kp1 + k, want); }
        }
        if (quiet_ > 0) { quiet_ -= frames; return; }
        if ((looks_ -= frames) > 0 || sent >= 8) return;
        looks_ = (int)(fs_ / 24);
        const Frets& f = player_.frets();
        int low = 99, high = 0;
        for (int i = 0; i < 6; ++i) if (f.f[i] > 0) { low = std::min(low, f.f[i]); high = std::max(high, f.f[i]); }
        const int neck = high <= 5 ? 0 : std::min(15, low - 1);
        const int extra = glow();
        const int total = kShown - kSound;
        for (int q = 0; q < total && sent < 8; ++q)
        {
            const int i = kSound + (turn_ + q) % total;
            int v = 0;
            if (i <= kv1)
            {
                const int s = i - kv6;
                const float a = std::max(strings_.level(s), strings_.level(s + 6));
                v = a < 0.004f ? 0 : std::min(11, 1 + (int)(10.5f * std::sqrt(std::min(1.0f, a * 1.7f))));
            }
            else if (i <= kd1) { const int g = f.f[i - kd6]; v = g < 0 ? 0 : g == 0 ? 1 : std::min(6, std::max(2, 1 + g - neck)); }
            else if (i == kneck) v = neck;
            else if (i == kstepnow) v = player_.stepNow;
            else if (i == ksongnow) v = player_.songNow;
            else v = std::max(0, extra);
            if ((float)v == shownNow_[i]) continue;
            shownNow_[i] = (float)v;
            set(i, (float)v); notifyHostParameterChanged(i); ++sent;
        }
        turn_ = (turn_ + 5) % total;
    }

    std::atomic<bool> clear_{ true };
    Hands hands_;
    float last_[gp::Count] = {}, shownNow_[gp::Count] = {};
    bool queued_[gp::Count] = {}, tapped_[8] = {}, touched_[8] = {}, oneShot_ = false;
    int queue_[gp::Count] = {}, queueN_ = 0, key_ = 7, phase_ = 0, quiet_ = 0, looks_ = 0, turn_ = 0;
    float setOld_ = 1, vol_ = -1, squeak_ = 0, squeakHz_ = 1500, sLow_ = 0, sBand_ = 0;
};

}  // namespace gz
