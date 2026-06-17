#pragma once

#include <JuceHeader.h>
#include <array>
#include <vector>

namespace whammy
{

enum class ShifterMode
{
    classic,
    chords
};

// Dual-head delay-line pitch shifter modeled after the classic Whammy algorithm.
// Classic mode uses a short buffer and sharp crossfades for the signature glitch.
// Chords mode uses a longer buffer and smoother Hann-window crossfades.
class PitchShifter
{
public:
    void prepare(double sampleRate, int maxBlockSize);
    void reset();
    void setMode(ShifterMode mode);
    void setPitchRatio(float ratio);
    void processBlock(juce::AudioBuffer<float>& buffer);
    float processSample(int channel, float input);

private:
    struct ChannelState
    {
        std::vector<float> delayBuffer;
        float writePos = 0.0f;
        std::array<float, 2> readPos { 0.0f, 0.0f };
        std::array<float, 2> crossfade { 1.0f, 0.0f };
        int activeHead = 0;
        float glitchHold = 0.0f;
    };

    float readInterpolated(const ChannelState& state, float position) const;
    float processSample(ChannelState& state, float input);
    void configureForMode();
    float crossfadeWeight(float phase, bool smooth) const;

    double sampleRate = 44100.0;
    ShifterMode mode = ShifterMode::chords;
    float pitchRatio = 1.0f;
    int bufferSize = 4096;
    float headSpacing = 2048.0f;
    float classicGlitchAmount = 0.0f;

    std::array<ChannelState, 2> channels;
};

} // namespace whammy
