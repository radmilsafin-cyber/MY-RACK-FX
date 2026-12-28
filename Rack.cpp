#include <juce_audio_utils/juce_audio_utils.h>
#include "BinaryData.h"
using namespace juce;

// пресет: имя;ручки и dry/wet буквами a..u (0..100 %)
#if RACK_FX
 #define PRODUCT "MY FX V1"
 constexpr int N = 8;
 static const char* titles[N] {"REVERB","DELAY","CHORUS","FLANGER","DISTORTION","PHASER","GLITCH","ROTOR"};
 static const int knobsN[N] {3,3,3,3,3,3,3,3};
 static const char* presets[N][16] {
 {"Vintage Plate;kkmg","Vocal Plate;jimf","Small Room;eekf","Drum Room;fdif","Warm Hall;olhg","Bright Hall;nmqg","Cathedral;stkj","Dark Chamber;mmdh","Snare Plate;hjpg","Ambient Wash;uumn","Lead Space;mlnf","Bass Air;ddff","Pad Heaven;rsll","Short Gloss;ffqe","Infinite;uuhk","Dub Spring;irhh"},
 {"Tape Echo;iikg","Slapback;cbmg","Dub Delay;mqfi","Lead Echo;khmf","Long Repeats;rohh","Analog Warm;jjeg","Bright Ping;fiso","Doubler;bamh","Ambient Tail;tnii","Self Oscillate;hugg","Vocal Throw;lgkf","Short Room;cdie","Lo-Fi Echo;kkbh","Space Station;pqji","Rhythm Eighth;hikg","Faded Memory;smdh"},
 {"Classic CE;gkak","Deep Ensemble;fqul","Slow Lush;cokk","Fast Shimmer;ohkj","Vibrato;mjau","Wide Pad;epum","Subtle Glue;ffkg","Juno Style;irak","String Machine;hnuo","Bass Width;dgah","Rotary Feel;qjkk","Seasick;hukn","Clean Guitar;gjkj","Thick Lead;jluk","Dreamy;csum","Detune;bfuk"},
 {"Jet Sweep;dqpk","Slow Jet;bsqk","Metallic;iksl","Gentle Move;ejfi","Electric Lady;gnmk","Through Zero;cunk","Fast Wobble;oiik","Resonator;adtk","Drum Flange;fmkj","Pad Motion;cphj","Robot;ltsm","Subtle Air;eeeg","Vocal Swirl;hkji","Deep Space;bupl","Tremor;tgmk","Classic;gmlk"},
 {"Rodent Classic;kkku","Warm Crunch;ghmu","Tube Edge;emlp","Fuzz Wall;uhiu","Bass Grit;ifmm","Lead Sustain;pmju","Soft Clip;ckmu","Parallel Dirt;sklh","Lo Tone;nclu","Bright Bite;msju","Drum Smash;qlkj","Tape Heat;fimu","Industrial;upiu","Gentle;cimo","Synth Growl;oiju","Radio;lrlu"},
 {"Script 90;gkfk","Slow Orange;coek","Deep Phase;eukk","Fast Swirl;oikk","Jazz Keys;fifh","Funk;kmfj","Twelve Stage;dquk","Subtle;eefg","Space Pad;bskk","Vibe;mkak","Liquid;gpmk","Sweep Lead;ilpk","Underwater;humm","Small Stone;hopk","Frozen;akkj","Psychedelic;juuk"},
 {"Stutter;iiak","Beat Repeat;kkak","Micro Slice;mcak","Crushed;gimk","Data Loss;oeqk","Gentle Skips;ekai","Half Time;kuak","Chaos;uguk","Lo-Fi Glitch;hinm","Rare Accent;cmck","Buzz;ramk","Tape Jam;mqek","Robot Talk;oddk","Broken Disc;saek","Parallel;mkgj","Total Collapse;uauu"},
 {"Slow Chorale;dkku","Fast Tremolo;rmku","Church Organ;eiop","Studio Cabinet;fkiq","Close Mic;pmeu","Far Mic;pksn","Lazy Spin;bfku","Quick Ramp;qsku","Heavy Ramp;qcku","Vibe Keys;ikjq","Guitar Cab;hljo","Pad Spin;gioq","Hyper;uuku","Subtle;eimj","Vintage 122;sjku","Wide Air;gktr"}};
#else
 #define PRODUCT "MY RACK V1"
 constexpr int N = 5;
 static const char* titles[N] {"PRE-AMP","EXPANDER","COMPRESSOR","EQUALIZER","LIMITER"};
 static const int knobsN[N] {6,6,6,7,5};
 static const char* presets[N][16] {
 {"Console 73;hgkbkmu","Clean Gain;hbbakmu","Warm Bass;hipadku","Synth Body;hjnckmu","Vocal Silk;hgkenku","Drum Punch;kklckju","Tape Glue;gjohiku","Bright Lead;hhgeqku","Iron Drive;mqnbkgu","Soft Color;heicluk","Pad Warmth;hhqbluu","Kick Weight;iirahju","Air Only;hcbaskm","Lo Cut Clean;hccikmu","Crunch;oumdkeu","Master Touch;gdgblkk"},
 {"Gentle Clean;fgkdfku","Noise Floor;dkqcdiu","Vocal Gate;hinbgju","Drum Tight;kquabfu","Kick Isolate;mosacdu","Snare Focus;lnradeu","Synth Trim;ggkeehu","Pad Breathe;eehiiqu","Hiss Remove;cmocemu","Soft Expand;feiffku","Hard Gate;iuuabcu","Pluck Snap;jliabdu","Room Reduce;hhlchiu","Bass Define;gikehju","Tail Keeper;egjceru","Parallel;iklcfjk"},
 {"Fast FET;hkbhglu","Smooth Opto;gfjnnju","Bus Glue;jeifkhu","Vocal Level;gheiliu","Drum Smash;cqbdejn","Bass Control;hihjiju","Synth Punch;iglfhiu","Pad Gentle;hdmookt","Lead Forward;ghfgjku","All Buttons;eubcclm","Kick Snap;ijmehiu","Snare Crack;hjkeeju","Parallel Crush;cqbfgok","Master Light;ldnkoeu","Pumping;fmhccju","Transparent;kdjjqfu"},
 {"Flat;kkkkkkku","Low End Trick;oglkkmnu","Air Lift;kkjkkkpu","Synth Bass;ngihljju","Vocal Presence;iiijokmu","Mud Cut;kkfhkkku","Warm Master;mhjklllu","Bright Master;lhjkmqou","Kick Weight;pdghmikt","Lead Cut;hkkknmlu","Pad Smile;mijkjknu","Telephone;akqlokau","Dark Vintage;mijkiigu","Snare Body;jkniniku","Harsh Tamer;kkkkfnju","Club Low;ogikjkmu"},
 {"Master Safe;tqjkau","Loud Master;tmhkfu","Transparent;tsmqbu","Club Level;tkfkhu","Stream -1 dB;sojmcu","Drum Peaks;tndedu","Bass Hold;tnpmcu","Synth Bus;tojkcu","Vocal Catch;tnimcu","Fast Clip;tlbafu","Slow Smooth;tosqcu","Broadcast;rmlmeu","Demo Loud;tifkju","Gentle Three;tqlodu","Lead Ride;sngkdu","Brick Wall;qkikgu"}};
#endif

static String kid(int d, int k) { return "d" + String(d) + "k" + String(k); }
static AudioProcessorValueTreeState::ParameterLayout layout()
{
    AudioProcessorValueTreeState::ParameterLayout l;
    for (int d = 0; d < N; ++d)
    {
        const String first(presets[d][0]);
        const String v = first.fromFirstOccurrenceOf(";", false, false);
        for (int k = 0; k <= knobsN[d]; ++k)
            l.add(std::make_unique<AudioParameterFloat>(ParameterID{kid(d, k), 1}, String(titles[d]) + " " + String(k + 1), 0.0f, 1.0f, (v[k] - 'a') / 20.0f));
        l.add(std::make_unique<AudioParameterBool>(ParameterID{"on" + String(d), 1}, String(titles[d]) + " on", true));
    }
    return l;
}

static float db(float x) { return Decibels::decibelsToGain(x); }
static float coef(float ms, float sr) { return std::exp(-1.0f / (0.001f * ms * sr)); }

struct DelayLine
{
    std::vector<float> b; int w = 0;
    void size(int n) { b.assign((size_t) n, 0.0f); w = 0; }
    void push(float x) { b[(size_t) w] = x; w = (w + 1) % (int) b.size(); }
    float read(float delay) const
    {
        const int n = (int) b.size();
        float p = w - jlimit(1.0f, n - 2.0f, delay); if (p < 0) p += n;
        const int i = (int) p; const float f = p - i;
        return b[(size_t) (i % n)] * (1 - f) + b[(size_t) ((i + 1) % n)] * f;
    }
};

struct Rack : AudioProcessor
{
    AudioProcessorValueTreeState state { *this, nullptr, "STATE", layout() };
    std::atomic<int> order[N];
    std::atomic<bool> bypass { false };
    std::atomic<float> inLvl { 0 }, outLvl { 0 }, gr { 0 }, compOut { 0 }, limPeak { 0 }, limGr { 0 };
    float sr = 44100, k[N][8] {};
    bool on[N] {};
    DelayLine line[2][N];
    IIRFilter flt[2][5];
    Reverb verb;
    float env = 0, envE = 0, gainE = 1, envL = 1, lp[2][N] {}, ap[2][12] {}, fb[2] {}, phase = 0, rotA = 0, rotB = 0, rotSpeed = 1;
    int hold = 0, sliceLeft = 0, sliceLen = 1, slicePos = 0, lookahead = 220;
    bool repeating = false;
    double bpm = 120;
    Random rnd;

    Rack() : AudioProcessor(BusesProperties().withInput("In", AudioChannelSet::stereo(), true).withOutput("Out", AudioChannelSet::stereo(), true))
    { for (int i = 0; i < N; ++i) order[i] = i; }

    bool isBusesLayoutSupported(const BusesLayout& l) const override
    {
        const auto o = l.getMainOutputChannelSet();
        return l.getMainInputChannelSet() == o && (o == AudioChannelSet::mono() || o == AudioChannelSet::stereo());
    }
    float get(const String& id) const { return state.getRawParameterValue(id)->load(); }

    void prepareToPlay(double rate, int) override
    {
        sr = (float) rate;
        for (auto& c : line) for (auto& l : c) l.size((int) (sr * 3));
        for (auto& c : flt) for (auto& f : c) f.reset();
        verb.setSampleRate(rate); verb.reset();
        lookahead = (int) (0.005f * sr);
       #if ! RACK_FX
        setLatencySamples(lookahead);
       #endif
    }
    void releaseResources() override {}

    // обновление фильтров один раз на блок
    void update()
    {
       #if ! RACK_FX
        const float* p = k[0]; const float* e = k[3];
        for (int c = 0; c < 2; ++c)
        {
            flt[c][0].setCoefficients(IIRCoefficients::makeHighPass(sr, 15.0f * std::pow(20.0f, p[3])));
            flt[c][1].setCoefficients(IIRCoefficients::makeLowShelf(sr, 110, 0.7, db(p[2] * 5)));
            flt[c][2].setCoefficients(IIRCoefficients::makeHighShelf(sr, 12000, 0.7, db((p[4] - 0.5f) * 16)));
        }
        eq[0] = IIRCoefficients::makeLowShelf(sr, 30 * std::pow(10.0f, e[1]), 0.6, db((e[0] - 0.5f) * 30));
        eq[1] = IIRCoefficients::makePeakFilter(sr, 150 * std::pow(10.0f, e[3]), 0.8, db((e[2] - 0.5f) * 30));
        eq[2] = IIRCoefficients::makePeakFilter(sr, 1000 * std::pow(8.0f, e[5]), 0.9, db((e[4] - 0.5f) * 30));
        eq[3] = IIRCoefficients::makeHighShelf(sr, jmin(10000.0f, sr * 0.4f), 0.7, db((e[6] - 0.5f) * 30));
        for (int c = 0; c < 2; ++c) for (int i = 0; i < 4; ++i) eqf[c][i].setCoefficients(eq[i]);
       #else
        Reverb::Parameters r; r.roomSize = 0.35f * k[0][0] + 0.64f * k[0][1]; r.damping = 1 - k[0][2];
        r.wetLevel = 0.4f; r.dryLevel = 0; r.width = 1; verb.setParameters(r);
       #endif
    }
    IIRCoefficients eq[4];
    IIRFilter eqf[2][4];

    // x: вход прибора, на выходе обработанный сигнал; dry можно задержать
    void device(int d, float* x, float* dry)
    {
        const float* p = k[d];
        const bool active = on[d];
       #if ! RACK_FX
        const float level = jmax(std::abs(x[0]), std::abs(x[1]));
        if (d == 0 && active)   // преамп: трансформаторное насыщение с чётными гармониками
            for (int c = 0; c < 2; ++c)
            {
                float v = flt[c][0].processSingleSampleRaw(x[c]) * db(p[0] * 36 - 12);
                const float g = 1 + p[1] * 5, bias = 0.25f * p[2];
                v = (std::tanh(v * g + bias) - std::tanh(bias)) / std::sqrt(g);
                v = flt[c][2].processSingleSampleRaw(flt[c][1].processSingleSampleRaw(v));
                x[c] = v * db(p[5] * 30 - 18);
            }
        if (d == 1 && active)   // экспандер
        {
            envE = jmax(level, envE * coef(10, sr));
            const float under = (-70 + p[0] * 70) - Decibels::gainToDecibels(envE);
            float target = 1;
            if (under <= 0) hold = (int) (p[4] * 0.5f * sr);
            else if (hold > 0) --hold;
            else target = db(jmax(-60.0f * p[2], -under * p[1] * 7));
            const float a = coef(target > gainE ? 0.1f + p[3] * p[3] * 100 : 10 + p[5] * p[5] * 2000, sr);
            gainE = target + a * (gainE - target);
            x[0] *= gainE; x[1] *= gainE;
        }
        if (d == 2)             // FET-компрессор
        {
            const float a = coef(level > env ? 0.02f + p[2] * p[2] * 80 : 50 + p[3] * 1050, sr);
            env = level + a * (env - level);
            const float over = Decibels::gainToDecibels(env) - (-48 + p[0] * 48), knee = 0.1f + p[4] * 18;
            const float soft = over >= knee / 2 ? over : over <= -knee / 2 ? 0 : (over + knee / 2) * (over + knee / 2) / (2 * knee);
            const float red = soft * (1 - 1 / (1.5f + p[1] * p[1] * 18.5f));
            gr = active ? red : 0;
            if (active) for (int c = 0; c < 2; ++c) { const float v = x[c] * db(p[5] * 24 - red); x[c] = v - 0.04f * v * v * v; }
            compOut = jmax(std::abs(x[0]), compOut.load() * 0.999f);
        }
        if (d == 3 && active)   // эквалайзер
            for (int c = 0; c < 2; ++c) for (auto& f : eqf[c]) x[c] = f.processSingleSampleRaw(x[c]);
        if (d == 4)             // лимитер с опережением
        {
            const float ceil = db(-12 + p[0] * 12), drive = db(p[4] * 18 - (-24 + p[1] * 24) * 0.5f);
            const float pre = level * drive;
            const float target = pre > ceil ? ceil / pre : 1.0f;
            const float a = coef(target < envL ? 0.1f + (1 - p[3]) * 1.0f : 10 + p[2] * 990, sr);
            envL = target + a * (envL - target);
            for (int c = 0; c < 2; ++c)
            {
                line[c][d].push(x[c]);
                const float late = line[c][d].read((float) lookahead + 1);
                dry[c] = late;
                x[c] = active ? jlimit(-ceil, ceil, late * drive * envL) : late;
            }
            limGr = active ? -Decibels::gainToDecibels(envL) : 0;
            limPeak = jmax(std::abs(x[0]), limPeak.load() * 0.9995f);
        }
       #else
        ignoreUnused(dry);
        if (! active) return;
        const float twoPi = MathConstants<float>::twoPi, ms = sr * 0.001f;
        auto lfo = [&](int c, float hz) { return std::sin(twoPi * (clockSec * hz + c * 0.25f)); };
        if (d == 0) verb.processStereo(x, x + 1, 1);
        if (d == 1)             // ленточное эхо
        {
            const float t = (30 + p[0] * p[0] * 1170) * ms * (1 + 0.002f * lfo(0, 0.7f) + 0.0006f * lfo(0, 6.3f));
            for (int c = 0; c < 2; ++c)
            {
                const float e = line[c][d].read(t);
                lp[c][d] += (0.08f + p[2] * 0.8f) * (e - lp[c][d]);
                line[c][d].push(std::tanh(x[c] + lp[c][d] * p[1] * 1.05f));
                x[c] = lp[c][d];
            }
        }
        if (d == 2)             // BBD-хорус
            for (int c = 0; c < 2; ++c)
            {
                line[c][d].push(x[c]);
                const int voices = 1 + (int) (p[2] * 2.99f);
                float sum = 0;
                for (int v = 0; v < voices; ++v) sum += line[c][d].read((7 + v * 4 + p[1] * 4 * lfo(c + v, 0.1f + p[0] * p[0] * 7)) * ms);
                x[c] = sum / std::sqrt((float) voices);
            }
        if (d == 3)             // фленжер
            for (int c = 0; c < 2; ++c)
            {
                const float e = line[c][d].read((0.3f + p[1] * 4 * (1 + lfo(c, 0.05f + p[0] * p[0] * 3))) * ms);
                line[c][d].push(x[c] + e * p[2] * 0.92f);
                x[c] = 0.7f * (x[c] + e);
            }
        if (d == 4)             // дисторшн с диодным ограничением
            for (int c = 0; c < 2; ++c)
            {
                const float v = x[c] * db(p[0] * 46);
                const float clip = jlimit(-0.7f, 0.7f, v / (1 + 0.5f * std::abs(v)) * 1.4f);
                lp[c][d] += (0.04f + p[1] * p[1] * 0.9f) * (clip - lp[c][d]);
                x[c] = lp[c][d] * p[2] * 1.4f;
            }
        if (d == 5)             // фазер
            for (int c = 0; c < 2; ++c)
            {
                const float hz = 200 * std::pow(2.0f, 2 + 2 * p[1] * lfo(c, 0.05f + p[0] * p[0] * 5));
                const float t = std::tan(MathConstants<float>::pi * hz / sr), a = (t - 1) / (t + 1);
                float v = x[c] + fb[c] * 0.35f;
                const int stages = 4 + 2 * (int) (p[2] * 4);
                for (int s = 0; s < stages; ++s) { const float out = a * v + ap[c][s]; ap[c][s] = v - a * out; v = out; }
                fb[c] = v; x[c] = 0.6f * (x[c] + v);
            }
        if (d == 6)             // глитч: повтор долей в темпе проекта
        {
            if (--sliceLeft <= 0)
            {
                const int div = 1 << (int) ((1 - p[1]) * 3.99f);
                sliceLen = jlimit(64, (int) sr, (int) (sr * 60 / bpm / div));
                sliceLeft = sliceLen * (rnd.nextBool() ? 2 : 4); slicePos = 0;
                repeating = rnd.nextFloat() < p[0];
            }
            for (int c = 0; c < 2; ++c)
            {
                line[c][d].push(x[c]);
                if (repeating && slicePos >= sliceLen) x[c] = line[c][d].read((float) (sliceLen * (slicePos / sliceLen)) + 1);
                if (p[2] > 0.01f) { const float q = std::pow(2.0f, 12 - p[2] * 9); x[c] = std::round(x[c] * q) / q; }
            }
            ++slicePos;
        }
        if (d == 7)             // ротор: рупор и барабан с эффектом Доплера
        {
            rotSpeed += (0.7f + p[0] * p[0] * 6.3f - rotSpeed) * (0.2f + p[1] * p[1] * 4) / sr;
            rotA += rotSpeed / sr; rotA -= std::floor(rotA);
            rotB += rotSpeed * 0.85f / sr; rotB -= std::floor(rotB);
            const float depth = 1 - p[2] * 0.6f;
            for (int c = 0; c < 2; ++c)
            {
                lp[c][d] += 0.11f * (x[c] - lp[c][d]);
                line[c][d].push(x[c] - lp[c][d]);
                const float h = std::sin(twoPi * (rotA + c * 0.3f));
                x[c] = line[c][d].read((1.5f + 0.6f * depth * h) * ms) * (1 + 0.45f * depth * h)
                     + lp[c][d] * (1 + 0.3f * depth * std::sin(twoPi * (rotB + c * 0.3f)));
            }
        }
       #endif
    }
    float clockSec = 0;

    using AudioProcessor::processBlock;
    void processBlock(AudioBuffer<float>& buf, MidiBuffer&) override
    {
        ScopedNoDenormals nd;
        if (auto* h = getPlayHead()) if (auto pos = h->getPosition()) if (auto b = pos->getBpm()) bpm = *b;
        for (int d = 0; d < N; ++d)
        {
            for (int i = 0; i <= knobsN[d]; ++i) k[d][i] = get(kid(d, i));
            on[d] = get("on" + String(d)) > 0.5f && ! bypass.load();
        }
        update();
        const int chans = buf.getNumChannels();
        if (chans < 1 || line[0][0].b.empty()) return;
        float in = 0, out = 0;
        for (int i = 0; i < buf.getNumSamples(); ++i)
        {
            float x[2] { buf.getSample(0, i), buf.getSample(chans > 1 ? 1 : 0, i) };
            in = jmax(in, std::abs(x[0]), std::abs(x[1]));
            clockSec += 1.0f / sr; if (clockSec > 1000) clockSec -= 1000;
            for (int s = 0; s < N; ++s)
            {
                const int d = order[s].load();
                float dry[2] { x[0], x[1] };
                device(d, x, dry);
                const float w = on[d] ? k[d][knobsN[d]] : 1.0f;
                if (on[d]) for (int c = 0; c < 2; ++c) x[c] = dry[c] * (1 - w) + x[c] * w;
            }
            for (int c = 0; c < chans && c < 2; ++c) buf.setSample(c, i, x[c]);
            out = jmax(out, std::abs(x[0]), std::abs(x[1]));
        }
        inLvl = in; outLvl = out;
    }

    void applyOrder()
    {
        auto a = StringArray::fromTokens(state.state.getProperty("order").toString(), " ", "");
        if (a.size() != N) return;
        for (int i = 0; i < N; ++i) order[i] = jlimit(0, N - 1, a[i].getIntValue());
    }
    void restore(const XmlElement& x) { state.replaceState(ValueTree::fromXml(x)); applyOrder(); }
    const String getName() const override { return PRODUCT; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    double getTailLengthSeconds() const override { return 6.0; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const String getProgramName(int) override { return {}; }
    void changeProgramName(int, const String&) override {}
    bool hasEditor() const override { return true; }
    AudioProcessorEditor* createEditor() override;
    void getStateInformation(MemoryBlock& d) override { if (auto x = state.copyState().createXml()) copyXmlToBinary(*x, d); }
    void setStateInformation(const void* d, int n) override { if (auto x = getXmlFromBinary(d, n)) restore(*x); }
};

static Image art()
{
   #if RACK_FX
    return ImageCache::getFromMemory(BinaryData::fx_jpg, BinaryData::fx_jpgSize);
   #else
    return ImageCache::getFromMemory(BinaryData::rack_jpg, BinaryData::rack_jpgSize);
   #endif
}
static Rectangle<int> slot(int i)
{
   #if RACK_FX
    return {60 + (i % 2) * 842, 162 + (i / 2) * 253, 838, 245};
   #else
    return {60, 162 + i * 200, 1680, 192};
   #endif
}
static File userDir()
{
    auto d = File::getSpecialLocation(File::userApplicationDataDirectory).getChildFile(PRODUCT);
    d.createDirectory(); return d;
}
static void leds(Graphics& g, int x, int y, int n, float amount)
{
    for (int i = 0; i < n; ++i)
    {
        g.setColour(i < amount * n ? Colour(i < n * 0.65f ? 0xff3dff70 : i < n * 0.85f ? 0xffffd030 : 0xffff3b30) : Colour(0xff1d241f));
        g.fillRect(x + i * 13, y, 9, 14);
    }
}
static float meter(float gain) { return jlimit(0.0f, 1.0f, (Decibels::gainToDecibels(gain) + 48) / 48); }

struct Look : LookAndFeel_V4
{
    Image img = ImageCache::getFromMemory(BinaryData::knob_png, BinaryData::knob_pngSize);
    void drawRotarySlider(Graphics& g, int x, int y, int w, int h, float pos, float a0, float a1, Slider&) override
    {
        Rectangle<float> r((float) x, (float) y, (float) w, (float) h);
        g.drawImage(img, r);
        const float a = a0 + (a1 - a0) * pos;
        g.setColour(Colour(0xfffff8e8));
        g.drawLine({r.getCentre().getPointOnCircumference(w * 0.15f, a), r.getCentre().getPointOnCircumference(w * 0.47f, a)}, 4.0f);
    }
};
struct Power : ToggleButton
{
    void paintButton(Graphics& g, bool, bool) override
    {
        const bool on = getToggleState();
        g.setColour(Colour(on ? 0xff4dff6a : 0xff24331f)); g.fillEllipse(18, 10, 12, 12);
        g.setColour(Colour(0xff0a0a0c)); g.fillRoundedRectangle(0, 30, 48, 46, 7);
        g.setColour(Colour(on ? 0xffcfd1d5 : 0xff777a80)); g.fillRoundedRectangle(6, 35, 36, 34, 5);
        g.setColour(Colours::white); g.fillRect(10, on ? 40 : 58, 28, on ? 10 : 7);
    }
};

struct Unit : Component
{
    Rack& r; const int d;
    OwnedArray<Slider> knobs;
    OwnedArray<AudioProcessorValueTreeState::SliderAttachment> links;
    Power power;
    AudioProcessorValueTreeState::ButtonAttachment powerLink;
    std::function<void()> dropped;
    ComponentDragger dragger;
    float spin = 0;
    int number = 0;

    Unit(Rack& p, int dev) : r(p), d(dev), powerLink(p.state, "on" + String(dev), power)
    {
        for (int i = 0; i <= knobsN[d]; ++i)
        {
           #if RACK_FX
            const int rad = 34, x = i < 3 ? 100 + i * 104 : 735, y = i < 3 ? 160 : 165;
           #else
            const int rad = d == 3 ? 32 : d == 4 ? 40 : 38, y = 84;
            const int x = i == knobsN[d] ? 1510 : d < 2 ? 340 + i * 120 : d == 2 ? 610 + i * 120 : d == 3 ? 735 + i * 98 : 630 + i * 130;
           #endif
            auto* s = knobs.add(new Slider(Slider::RotaryHorizontalVerticalDrag, Slider::NoTextBox));
            s->setBounds(x - rad, y - rad, 2 * rad, 2 * rad);
            addAndMakeVisible(s);
            links.add(new AudioProcessorValueTreeState::SliderAttachment(r.state, kid(d, i), *s));
        }
       #if RACK_FX
        power.setBounds(748, 40, 48, 78);
       #else
        power.setBounds(1586, 52, 48, 78);
       #endif
        addAndMakeVisible(power);
    }
    void choose()
    {
        PopupMenu m;
        for (int i = 0; i < 16; ++i) m.addItem(i + 1, String(presets[d][i]).upToFirstOccurrenceOf(";", false, false));
        m.showMenuAsync(PopupMenu::Options().withTargetComponent(this), [safe = Component::SafePointer<Unit>(this)](int res) {
            if (safe == nullptr || res <= 0) return;
            const String t(presets[safe->d][res - 1]);
            const String v = t.fromFirstOccurrenceOf(";", false, false);
            for (int i = 0; i <= knobsN[safe->d]; ++i)
                safe->r.state.getParameter(kid(safe->d, i))->setValueNotifyingHost((v[i] - 'a') / 20.0f);
            safe->r.state.state.setProperty("p" + String(safe->d), t.upToFirstOccurrenceOf(";", false, false), nullptr);
            safe->repaint();
        });
    }
    void mouseDown(const MouseEvent& e) override { toFront(false); dragger.startDraggingComponent(this, e); }
    void mouseDrag(const MouseEvent& e) override { dragger.dragComponent(this, e, nullptr); }
    void mouseUp(const MouseEvent& e) override
    {
        if (e.mouseWasDraggedSinceMouseDown()) dropped();
        else if (e.getMouseDownX() < 320) choose();
    }
    void needle(Graphics& g, int x, int y, int w, int h, float v)
    {
        const float a = -0.84f + 1.68f * jlimit(0.0f, 1.0f, v), cx = x + w * 0.5f, cy = (float) (y + h + 22), len = h * 0.98f;
        g.setColour(Colour(0xff111111));
        g.drawLine(cx, (float) (y + h - 4), cx + (len + 4) * std::sin(a), cy - (len + 4) * std::cos(a), 2.5f);
    }
    void paint(Graphics& g) override
    {
        const auto home = slot(d);
        g.drawImage(art(), 0, 0, getWidth(), getHeight(), home.getX(), home.getY(), home.getWidth(), home.getHeight());
        g.setColour(Colour(on() ? 0xff8dffb4 : 0xff888888));
        g.setFont(FontOptions(17.0f, Font::bold));
        const auto name = r.state.state.getProperty("p" + String(d), String(presets[d][0]).upToFirstOccurrenceOf(";", false, false)).toString();
       #if RACK_FX
        Rectangle<int> box(55, 52, 240, 28);
       #else
        Rectangle<int> box(58, 92, 190, 28);
       #endif
        g.setColour(Colour(0xdd07100b)); g.fillRoundedRectangle(box.toFloat(), 5);
        g.setColour(Colour(0xff8dffb4));
        g.drawText(String(number) + "  " + name, box.reduced(8, 0), Justification::centredLeft);
       #if RACK_FX
        const float cy = 122;
        if (d == 1)
            for (float cx : { 460.0f, 595.0f })
            {
                g.setColour(Colour(0xffb9bcc2)); g.fillEllipse(cx - 56, cy - 56, 112, 112);
                g.setColour(Colour(0xff090b10));
                for (int i = 0; i < 3; ++i) g.fillEllipse(cx + 32 * std::cos(spin + i * 2.09f) - 17, cy + 32 * std::sin(spin + i * 2.09f) - 17, 34, 34);
                g.setColour(Colour(0xffc8862c)); g.fillEllipse(cx - 10, cy - 10, 20, 20);
            }
        if (d == 7)
        {
            g.setColour(Colour(0xffe8c58a));
            g.drawEllipse(451, cy - 76, 152, 152, 3);
            for (int i = 0; i < 8; ++i) g.drawLine({ Point<float>(527, cy), Point<float>(527, cy).getPointOnCircumference(66, spin + i * 0.785f) }, 6);
        }
        if (d == 6)
        {
            Random q((int) (spin * 2));
            const uint32 cols[] { 0xffff28a0, 0xff28ffdc, 0xfff0f0f0, 0xff5a3cff };
            for (int i = 0; i < 90; ++i)
            {
                g.setColour(Colour(cols[q.nextInt(4)]));
                g.fillRect(393 + q.nextInt(23) * 11, 48 + q.nextInt(14) * 11, 8 + q.nextInt(3) * 8, 8);
            }
        }
       #else
        if (d == 2) { needle(g, 270, 40, 250, 108, r.gr.load() / 20); needle(g, 1285, 52, 150, 86, meter(r.compOut.load())); }
        if (d == 4) { needle(g, 270, 40, 250, 108, meter(r.limPeak.load())); leds(g, 1280, 70, 9, r.limGr.load() / 12); leds(g, 1280, 96, 9, r.limGr.load() / 12); }
        if (d == 1)
        {
            const float t = r.get(kid(1, 0)), ratio = 1 + r.get(kid(1, 1)) * 7;
            Path p;
            p.startNewSubPath(1085, jmin(146.0f, 146 - 101 * t + 101 * t * ratio));
            p.lineTo(1085 + 300 * t, 146 - 101 * t); p.lineTo(1385, 45);
            Graphics::ScopedSaveState save(g); g.reduceClipRegion(1072, 40, 326, 108);
            g.setColour(Colour(0xff3dff9a)); g.strokePath(p, PathStrokeType(3));
        }
        if (d == 3)
        {
            Path p;
            const float pos[] { 0.08f + 0.14f * r.get(kid(3, 1)), 0.3f + 0.25f * r.get(kid(3, 3)), 0.55f + 0.25f * r.get(kid(3, 5)) };
            for (int i = 0; i <= 100; ++i)
            {
                const float x = i / 100.0f;
                float gain = (r.get(kid(3, 0)) - 0.5f) / (1 + std::exp((x - pos[0] - 0.08f) * 25))
                           + (r.get(kid(3, 6)) - 0.5f) / (1 + std::exp(-(x - 0.85f) * 25))
                           + (r.get(kid(3, 2)) - 0.5f) * std::exp(-std::pow((x - pos[1]) / 0.09f, 2.0f))
                           + (r.get(kid(3, 4)) - 0.5f) * std::exp(-std::pow((x - pos[2]) / 0.09f, 2.0f));
                const float px = 280 + x * 380, py = 95 - gain * 120;
                if (i == 0) p.startNewSubPath(px, py); else p.lineTo(px, py);
            }
            g.setColour(Colour(0xff4fc8ff)); g.strokePath(p, PathStrokeType(3));
        }
       #endif
    }
    bool on() const { return r.get("on" + String(d)) > 0.5f; }
};

struct Panel : Component
{
    Rack& r;
    Panel(Rack& p) : r(p) {}
    void paint(Graphics& g) override
    {
        g.drawImageAt(art(), 0, 0);
        g.setColour(Colour(0xff101114));
        for (int i = 0; i < N; ++i) g.fillRect(slot(i));
        g.setColour(Colour(0xff8dffb4)); g.setFont(FontOptions(26.0f, Font::bold));
        g.drawText(r.state.state.getProperty("preset", "Init").toString(), 742, 56, 370, 42, Justification::centredLeft);
        leds(g, 1480, 55, 16, meter(r.inLvl.load()));
        leds(g, 1480, 89, 16, meter(r.outLvl.load()));
    }
};

struct Editor : AudioProcessorEditor, Timer
{
    Rack& r;
    Look look;
    Panel panel;
    OwnedArray<Unit> units;
    TextButton save {"SAVE"}, byp {"BYPASS ALL"}, list {"RACK PRESETS"};
    TextEditor nameBox;

    Editor(Rack& p) : AudioProcessorEditor(p), r(p), panel(p)
    {
        setLookAndFeel(&look);
        addAndMakeVisible(panel); panel.setBounds(0, 0, 1800, 1180);
        for (int d = 0; d < N; ++d) { auto* u = units.add(new Unit(r, d)); panel.addAndMakeVisible(u); u->dropped = [this, u] { drop(*u); }; }
        for (auto* b : { &save, &byp, &list }) panel.addAndMakeVisible(b);
        save.setBounds(1170, 56, 114, 40); byp.setBounds(1300, 56, 114, 40); list.setBounds(720, 116, 200, 26);
        byp.setClickingTogglesState(true);
        byp.setToggleState(r.bypass.load(), dontSendNotification);
        byp.setColour(TextButton::buttonOnColourId, Colour(0xffc8502c));
        byp.onClick = [this] { r.bypass = byp.getToggleState(); };
        save.onClick = [this] { nameBox.setText(r.state.state.getProperty("preset", "My rack").toString(), false); nameBox.setVisible(true); nameBox.grabKeyboardFocus(); nameBox.selectAll(); };
        list.onClick = [this] { menu(); };
        panel.addChildComponent(nameBox); nameBox.setBounds(730, 56, 400, 42); nameBox.setFont(FontOptions(24.0f));
        nameBox.onEscapeKey = [this] { nameBox.setVisible(false); };
        nameBox.onReturnKey = [this] {
            const auto n = File::createLegalFileName(nameBox.getText().trim());
            nameBox.setVisible(false);
            if (n.isEmpty()) return;
            r.state.state.setProperty("preset", n, nullptr);
            if (auto x = r.state.copyState().createXml()) x->writeTo(userDir().getChildFile(n + ".rack"));
        };
        place();
        setResizable(true, true); setResizeLimits(900, 590, 1800, 1180);
        getConstrainer()->setFixedAspectRatio(1800.0 / 1180.0);
        setSize(1080, 708);
        startTimerHz(30);
    }
    ~Editor() override { setLookAndFeel(nullptr); }
    void resized() override { panel.setTransform(AffineTransform::scale(getWidth() / 1800.0f)); }
    void place()
    {
        for (int s = 0; s < N; ++s)
        {
            auto* u = units[r.order[s].load()];
            u->number = s + 1; u->setBounds(slot(s)); u->repaint();
        }
    }
    void drop(Unit& u)
    {
        int target = 0;
        for (int s = 1; s < N; ++s)
            if (slot(s).getCentre().getDistanceFrom(u.getBounds().getCentre()) < slot(target).getCentre().getDistanceFrom(u.getBounds().getCentre())) target = s;
        Array<int> o;
        for (int s = 0; s < N; ++s) o.add(r.order[s].load());
        o.removeFirstMatchingValue(u.d); o.insert(target, u.d);
        StringArray text;
        for (int s = 0; s < N; ++s) text.add(String(o[s]));
        r.state.state.setProperty("order", text.joinIntoString(" "), nullptr);
        r.applyOrder(); place();
    }
    void menu()
    {
        PopupMenu m;
        auto files = userDir().findChildFiles(File::findFiles, false, "*.rack");
        files.sort();
        for (int i = 0; i < files.size(); ++i) m.addItem(i + 1, files[i].getFileNameWithoutExtension());
        if (files.isEmpty()) m.addItem(1000, "No saved racks yet", false);
        m.showMenuAsync(PopupMenu::Options().withTargetComponent(&list), [safe = Component::SafePointer<Editor>(this), files](int res) {
            if (safe == nullptr || res <= 0 || res > files.size()) return;
            if (auto x = parseXML(files[res - 1])) safe->r.restore(*x);
            safe->place();
        });
    }
    void timerCallback() override
    {
        panel.repaint(720, 40, 1010, 75);
        for (auto* u : units)
        {
            if (u->on()) u->spin += u->d == 7 ? 0.05f + 0.4f * r.get(kid(u->d, 0)) : 0.12f;
            u->repaint();
        }
    }
};

AudioProcessorEditor* Rack::createEditor() { return new Editor(*this); }
AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new Rack(); }
