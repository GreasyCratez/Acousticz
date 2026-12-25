// GreasyCratez Acousticz: an acoustic guitar you play by chords. No samples: strings, body and room are computed.
//
// Signal flow:
//   keys, chord pads, the touch strip, or the sequencers (STRUM, PICK, SONG)
//     -> Player (src/gz_player.h): a chord becomes six frets, a stroke becomes six plucks a few milliseconds apart
//     -> Strings (src/gz_strings.h): six (or twelve) waveguide strings, two planes of vibration each, joined at the bridge
//     -> Body (src/gz_body.h): low resonances as ringing filters + a stereo impulse of 160 crowded modes, then a small room
//     -> Volume -> soft limit -> out
//
// The parameter list lives in tools/panel.py (it writes src/gp_params.h); ids and order are permanent once released.
// Parameter 0 is Volume because the MPC nudges parameter 0 on every load. The last fifteen only drive the picture.
#include "gz_guitar.h"
#include "gz_body.h"
#include "gc_preset_report.h"

using namespace gp;

class Acousticz : public gz::Guitar
{
public:
    Acousticz() : gz::Guitar(info()) { bank_ = gz::bodyBank(44100); }

    void prepare(double rate, int block) override
    {
        bank_.store(gz::bodyBank(rate));                               // built here, never in process()
        gz::Guitar::prepare(rate, block);
    }

protected:
    static mpc::PluginInfo info()
    {
        mpc::PluginInfo i;
        i.name = "Acousticz"; i.vendor = "GreasyCratez"; i.isInstrument = true;
        i.uniqueId = MPC_FOURCC('A', 'c', 's', 'z');
        i.version = 2010;                                              // 0.2.1 = X*10000 + Y*1000 + Z*10
        i.numInputs = 0; i.numOutputs = 2; i.tailSamples = 441000;
        return i;
    }
    void begin(float fs) override { body_.prepare(fs, bank_.load()); }
    void derive(const float* p) override
    {
        gz::BodySet s;
        s.body = gz::pick(p[kbody], gz::kBodies);
        s.size = p[ksize] * 0.01f; s.ring = p[kring] * 0.01f; s.amount = p[kamount] * 0.01f;
        s.mic = p[kmic] * 0.01f; s.low = p[klow]; s.high = p[khigh]; s.width = p[kwidth] * 0.01f;
        s.room = p[kroom] * 0.01f; s.roomSize = p[krsize] * 0.01f; s.roomTone = p[krtone] * 0.01f;
        body_.set(s);
    }
    void voice(float* l, float* r, int n) override
    {
        for (int i = 0; i < n; ++i)
        {
            float x = 0;
            if (strings_.count()) { strings_.run(); for (int q = 0; q < strings_.count(); ++q) x += strings_.out(strings_.index(q)); }
            body_.run(0.33f * x + handNoise(), l[i], r[i]);
        }
    }
    void flush() override { body_.flush(); }

private:
    gz::Body body_;
    std::atomic<const gz::BodyBank*> bank_{ nullptr };
};
GC_PLUGIN_ENTRY(Acousticz)
