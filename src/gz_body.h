// gz_body.h - what a guitar's strings are bolted to: fourteen bodies and the small room they stand in (Acousticz).
//
// A body is (1) its lowest resonances - the air in the box, the top, the back - as ringing filters, so Size and Ring can
// move them while you play, and (2) everything above, where modes crowd together: a hundred and sixty of them drawn at
// random from a seed, with the density, damping and tilt of that kind of box, summed once into a short stereo impulse
// (each microphone hears every mode in its own proportion). No recordings.
//
// SPDX-License-Identifier: MIT
#pragma once

#include "gz_dsp.h"

namespace gz {

struct BodyMode { float f, q, db; };
struct BodyModel
{
    const char* name;
    BodyMode low[6];                                                   // air, top, back ... (f = 0: none)
    float curve[6][2];                                                 // Hz, dB of the crowd above them
    float q;                                                           // how long the crowd rings
    float direct;                                                      // the attack that goes straight to the microphone
    uint32_t seed;
    int count;                                                         // modes in the crowd
};
constexpr int kBodies = 14;
constexpr float kLowDb = 21;                                           // the low resonances against the crowd above them
inline const BodyModel& bodyModel(int i)
{
    static const BodyModel m[kBodies] = {
        { "Dreadnought", {{98,9,5},{186,16,10},{232,18,5},{376,22,2},{455,24,1}}, {{260,0},{600,1},{1500,1},{3200,3},{6500,-3},{13000,-14}}, 30, 0.35f, 101, 160 },
        { "Jumbo", {{86,9,7},{164,15,9},{205,18,7},{330,22,2},{412,24,2}}, {{260,1},{600,0},{1500,-1},{3200,3},{6500,-1},{13000,-11}}, 34, 0.35f, 202, 160 },
        { "Parlor", {{122,9,6},{238,15,9},{305,18,6},{470,20,4},{610,22,3}}, {{300,1},{700,4},{1500,3},{3000,1},{6000,-6},{13000,-18}}, 24, 0.32f, 303, 140 },
        { "Classical", {{101,10,5},{204,14,10},{256,16,5},{392,18,3},{510,20,1}}, {{280,1},{650,1},{1400,0},{2800,-3},{5500,-11},{12000,-26}}, 22, 0.20f, 404, 150 },
        { "Archtop", {{132,7,5},{228,10,8},{310,12,6},{520,14,5},{800,16,3}}, {{300,1},{700,3},{1300,5},{2500,3},{5000,-6},{12000,-22}}, 14, 0.40f, 505, 130 },
        { "Resonator", {{142,8,5},{262,16,8},{415,24,9},{690,34,9},{1120,42,8},{1830,50,6}}, {{300,-2},{700,3},{1500,7},{3000,8},{6000,1},{13000,-12}}, 52, 0.45f, 606, 170 },
        { "Banjo", {{232,7,7},{355,10,9},{548,12,8},{790,14,6},{1130,16,5}}, {{300,-2},{700,4},{1500,6},{3200,6},{6500,1},{13000,-10}}, 11, 0.75f, 707, 150 },
        { "Cigar Box", {{176,9,10},{342,14,9},{520,18,8},{745,20,6},{980,22,5}}, {{300,0},{700,4},{1400,4},{2800,0},{5500,-7},{12000,-20}}, 20, 0.35f, 808, 110 },
        { "Ukulele", {{284,9,9},{398,14,10},{560,16,6},{840,20,3}}, {{350,1},{800,3},{1600,2},{3200,-1},{6000,-9},{12000,-24}}, 22, 0.22f, 909, 120 },
        { "Glass", {{208,60,6},{431,90,8},{866,120,8},{1409,150,7},{2213,170,6},{3127,180,4}}, {{300,-6},{800,-2},{1800,4},{3600,8},{7000,7},{14000,-3}}, 130, 0.25f, 1010, 150 },
        { "Oil Drum", {{74,26,12},{139,44,11},{211,52,10},{327,60,9},{463,70,8},{688,80,7}}, {{300,3},{700,4},{1500,2},{3000,0},{6000,-6},{12000,-18}}, 95, 0.20f, 1111, 170 },
        { "Barn Door", {{62,6,10},{117,8,9},{188,9,7},{301,10,6},{487,11,4}}, {{280,2},{600,2},{1300,-2},{2600,-6},{5200,-13},{12000,-28}}, 9, 0.18f, 1212, 150 },
        { "Tea Kettle", {{318,30,8},{624,46,9},{977,60,9},{1530,70,8},{2310,80,7},{3480,90,5}}, {{300,-8},{800,0},{1700,6},{3400,7},{6500,2},{13000,-10}}, 80, 0.22f, 1313, 120 },
        { "Icebox", {{110,20,8},{220,40,7},{331,60,6},{662,80,5},{1325,100,5},{2651,120,5}}, {{300,-3},{700,-5},{1500,-3},{3000,3},{6000,6},{14000,2}}, 160, 0.15f, 1414, 190 },
    };
    return m[i < 0 ? 0 : i >= kBodies ? kBodies - 1 : i];
}

struct BodyBank
{
    static constexpr int kTaps = 1024;
    Impulse ir[kBodies];
    float level[kBodies];
    explicit BodyBank(double fs)
    {
        for (int b = 0; b < kBodies; ++b)
        {
            const BodyModel& m = bodyModel(b);
            Rng r{ m.seed * 2654435761u + 5 };
            std::vector<double> l((size_t)kTaps, 0.0), rr((size_t)kTaps, 0.0);
            const double lo = std::log(m.curve[0][0]), hi = std::log(std::min(13500.0, 0.44 * fs));
            for (int k = 0; k < m.count; ++k)
            {
                // one mode in each slice of a scale halfway between equal steps and octaves: modes crowd with pitch
                const double u = (k + r.uni()) / m.count, f = std::exp(lo + (hi - lo) * std::pow(u, 0.72));
                double db = m.curve[5][1];
                for (int c = 0; c < 5; ++c)
                    if (f >= m.curve[c][0] && f < m.curve[c + 1][0])
                        db = mix(m.curve[c][1], m.curve[c + 1][1], (float)(std::log(f / m.curve[c][0]) / std::log((double)m.curve[c + 1][0] / m.curve[c][0])));
                const double q = m.q * (0.6 + 0.8 * r.uni()) * std::pow(f / 800.0, 0.22), w = kTau * f / fs, d = std::exp(-w / (2 * q));
                const double a = std::pow(10.0, (db + 5.0 * r.bi()) / 20) * (1 - d * d) * 1.6, sign = r.next() & 1 ? 1 : -1;
                const double pan = 0.75 * r.bi(), gl = a * sign * (1 - pan), gr = a * sign * (1 + pan);
                const double ph = 0.6 * r.bi(), c2 = 2 * d * std::cos(w), d2 = d * d;
                double y1 = std::sin(ph - w) / d, y2 = std::sin(ph - 2 * w) / d2;
                for (int n = 0; n < kTaps; ++n) { const double y = c2 * y1 - d2 * y2; y2 = y1; y1 = y; l[(size_t)n] += gl * y; rr[(size_t)n] += gr * y; }
            }
            // the two microphones as loud as each other, for a string's falling spectrum (a one-pole stands in for it)
            {
                double el = 1e-12, er = 1e-12, a1 = 0, b1 = 0;
                for (int n = 0; n < kTaps; ++n) { a1 += 0.06 * (l[(size_t)n] - a1); b1 += 0.06 * (rr[(size_t)n] - b1); el += a1 * a1 + 0.02 * l[(size_t)n] * l[(size_t)n]; er += b1 * b1 + 0.02 * rr[(size_t)n] * rr[(size_t)n]; }
                const double k = std::pow(er / el, 0.25);
                for (int n = 0; n < kTaps; ++n) { l[(size_t)n] *= k; rr[(size_t)n] /= k; }
            }
            // how loud a string sounds through all of it, so every body plays at one level
            std::vector<double> re(4096, 0.0), im(4096, 0.0);
            for (int n = 0; n < kTaps; ++n)
            {
                const double t = (double)(n - kTaps * 5 / 8) / (kTaps * 3 / 8), g = t > 0 ? 0.5 + 0.5 * std::cos(3.14159265 * t) : 1;
                l[(size_t)n] *= g; rr[(size_t)n] *= g;
                re[(size_t)n] = 0.5 * (l[(size_t)n] + rr[(size_t)n]);
            }
            re[0] += m.direct;
            for (const BodyMode& q : m.low) if (q.f > 0) { Biquad z; z.mode(q.f, q.q * (&q == m.low ? 0.7f : 1.0f), dbGain(q.db - kLowDb), fs); double x = 1; for (int n = 0; n < 4096; ++n) { re[(size_t)n] += z.run((float)x); x = 0; } }
            fft(re, im, false);
            double sum = 0;
            for (int k = 4; k < 1500; ++k) { const double f = k * fs / 4096, w = 1 / (1 + (f / 180) * (f / 180)) * (f > 1500 ? 2.5 : 1.0) * (f < 130 ? 0.3 : 1.0); sum += (re[(size_t)k] * re[(size_t)k] + im[(size_t)k] * im[(size_t)k]) * w; }
            level[b] = (float)(15.0 / std::sqrt(sum));
            ir[b].taps = kTaps;
            for (int n = 0; n < kTaps; ++n) { ir[b].l[kTaps - 1 - n] = (float)l[(size_t)n]; ir[b].r[kTaps - 1 - n] = (float)rr[(size_t)n]; }
        }
    }
};
inline const BodyBank* bodyBank(double fs)                             // constructor or prepare() only
{
    static std::mutex lock;
    static std::vector<std::pair<int, std::unique_ptr<BodyBank>>> banks;
    std::lock_guard<std::mutex> g(lock);
    const int key = (int)(fs + 0.5);
    for (auto& b : banks) if (b.first == key) return b.second.get();
    banks.emplace_back(key, std::unique_ptr<BodyBank>(new BodyBank(fs)));
    return banks.back().second.get();
}

struct BodySet
{
    int body = 0;
    float size = 0.5f, ring = 0.5f, amount = 0.8f;                     // Size: bigger is lower; Amount: 0 = the bare string
    float mic = 0.4f, low = 0, high = 0, width = 1;                    // mic: 0 at the sound hole .. 1 at the neck; dB; 0..2
    float room = 0.2f, roomSize = 0.4f, roomTone = 0.5f;
};

class Body
{
public:
    void prepare(float fs, const BodyBank* bank) { fs_ = fs; bank_ = bank; reset(); }
    void reset()
    {
        hist_.clear();
        for (auto& m : low_) m.clear();
        for (auto& e : eq_) e.clear();
        body_ = -1; fade_ = 0; w_ = 0; hp_ = 0;
        std::memset(d_, 0, sizeof d_); std::memset(lp_, 0, sizeof lp_); std::memset(pre_, 0, sizeof pre_);
    }
    void set(const BodySet& s)
    {
        const bool first = body_ < 0;
        if (first) { body_ = s.body; fade_ = 1; }
        want_ = s.body;
        const bool tune = first || swapped_ || s.size != s_.size || s.ring != s_.ring, tone = first || s.mic != s_.mic || s.low != s_.low || s.high != s_.high;
        s_ = s; swapped_ = false;
        if (tune)
        {
            const BodyModel& m = bodyModel(body_);
            const float k = std::exp2(0.9f * (0.5f - s.size)), q = std::pow(4.0f, s.ring - 0.5f) ;
            for (int i = 0; i < 6; ++i)
                if (m.low[i].f > 0) low_[i].mode(m.low[i].f * k, m.low[i].q * q * (i ? 1.0f : 0.7f), dbGain(m.low[i].db - kLowDb + 5 * (s.ring - 0.5f)), fs_);
                else { low_[i] = Biquad{}; low_[i].b0 = 0; }
        }
        if (tone)
            for (int c = 0; c < 2; ++c)
            {
                eq_[c].lowShelf(210, s.low + 4.0 - 10.0 * s.mic, fs_);
                eq_[2 + c].highShelf(3200, s.high + 3.0 + 6.0 * s.mic, fs_);
            }
        static const float ms[4] = { 23.7f, 31.1f, 37.9f, 44.3f };
        const float z = 0.45f + 1.55f * s.roomSize;
        const float t60 = 0.18f * std::pow(9.0f, s.roomSize);
        for (int i = 0; i < 4; ++i)
        {
            len_[i] = std::min(kRoom - 2, (int)(ms[i] * z * 0.001f * fs_));
            fb_[i] = 0.5f * std::exp(-6.9078f * ms[i] * z * 0.001f / t60);
        }
        damp_ = 0.12f + 0.75f * s.roomTone * s.roomTone;
    }
    void run(float x, float& l, float& r)
    {
        if (want_ != body_)
        {
            fade_ -= 1.0f / (0.008f * fs_);
            if (fade_ <= 0) { body_ = want_; fade_ = 0; swapped_ = true; for (auto& m : low_) m.clear(); set(s_); }
        }
        else if (fade_ < 1) fade_ = std::min(1.0f, fade_ + 1.0f / (0.015f * fs_));
        const BodyModel& m = bodyModel(body_);
        hist_.push(x);
        float a, b;
        hist_.stereo(bank_->ir[body_], a, b);
        float even = 0, odd = 0;
        for (int i = 0; i < 6 && m.low[i].f > 0; ++i) (i & 1 ? odd : even) += low_[i].run(x);
        const float g = s_.amount, dry = 0.9f * (1 - g) + m.direct * g;
        l = (a + even + 0.8f * odd) * g + dry * x; r = (b + 0.8f * even + odd) * g + dry * x;
        const float mid = 0.5f * (l + r), side = 0.5f * (l - r) * s_.width, lv = bank_->level[body_] * fade_;
        l = eq_[2].run(eq_[0].run(mid + side)) * lv; r = eq_[3].run(eq_[1].run(mid - side)) * lv;
        if (s_.room > 0.001f)
        {
            // four delays through a Hadamard mixer: a wooden room, a second long at most
            w_ = (w_ + 1) & (kRoom - 1);
            float o[4];
            for (int i = 0; i < 4; ++i) { lp_[i] += damp_ * (d_[i][(w_ - len_[i]) & (kRoom - 1)] - lp_[i]); o[i] = lp_[i]; }
            const float p = o[0] + o[1], q = o[0] - o[1], u = o[2] + o[3], v = o[2] - o[3];
            pre_[w_ & 1023] = 0.5f * (l + r);
            const float inL = pre_[(w_ - 307) & 1023] * 0.7f + 0.3f * l, inR = pre_[(w_ - 463) & 1023] * 0.7f + 0.3f * r;
            d_[0][w_] = inL + fb_[0] * (p + u); d_[1][w_] = inR + fb_[1] * (q + v);
            d_[2][w_] = -inR + fb_[2] * (p - u); d_[3][w_] = inL + fb_[3] * (q - v);
            const float amt = s_.room * 0.85f;
            l += amt * (o[0] - 0.7f * o[2] + 0.5f * o[3]); r += amt * (o[1] + 0.7f * o[3] - 0.5f * o[2]);
        }
    }
    void flush() { for (auto& m : low_) m.flush(); for (auto& e : eq_) e.flush(); for (float& v : lp_) if (std::fabs(v) < 1e-15f) v = 0; }

private:
    static constexpr int kRoom = 8192;
    float fs_ = 44100;
    const BodyBank* bank_ = nullptr;
    BodySet s_;
    int body_ = -1, want_ = 0, w_ = 0, len_[4] = { 100, 100, 100, 100 };
    bool swapped_ = false;
    float fade_ = 0, hp_ = 0, damp_ = 0.4f, fb_[4] = {}, lp_[4] = {}, pre_[1024] = {}, d_[4][kRoom] = {};
    FirHistory hist_;
    Biquad low_[6], eq_[4];
};

}  // namespace gz
