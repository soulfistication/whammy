#include "PitchShifter.h"
#include <cmath>

namespace whammy
{

void PitchShifter::prepare(double newSampleRate, int /*maxBlockSize*/)
{
    sampleRate = newSampleRate;
    configureForMode();
    reset();
}

void PitchShifter::configureForMode()
{
    if (mode == ShifterMode::classic)
    {
        bufferSize = juce::jmax(512, static_cast<int>(sampleRate * 0.022));
        headSpacing = static_cast<float>(bufferSize) * 0.5f;
        classicGlitchAmount = 1.0f;
    }
    else
    {
        bufferSize = juce::jmax(2048, static_cast<int>(sampleRate * 0.09));
        headSpacing = static_cast<float>(bufferSize) * 0.5f;
        classicGlitchAmount = 0.0f;
    }

    for (auto& channel : channels)
        channel.delayBuffer.assign(static_cast<size_t>(bufferSize), 0.0f);
}

void PitchShifter::reset()
{
    for (auto& channel : channels)
    {
        std::fill(channel.delayBuffer.begin(), channel.delayBuffer.end(), 0.0f);
        channel.writePos = 0.0f;
        channel.readPos[0] = 0.0f;
        channel.readPos[1] = headSpacing;
        channel.crossfade[0] = 1.0f;
        channel.crossfade[1] = 0.0f;
        channel.activeHead = 0;
        channel.glitchHold = 0.0f;
    }
}

void PitchShifter::setMode(ShifterMode newMode)
{
    if (mode != newMode)
    {
        mode = newMode;
        configureForMode();
        reset();
    }
}

void PitchShifter::setPitchRatio(float ratio)
{
    pitchRatio = juce::jlimit(0.125f, 8.0f, ratio);
}

float PitchShifter::crossfadeWeight(float phase, bool smooth) const
{
    phase = juce::jlimit(0.0f, 1.0f, phase);

    if (smooth)
        return 0.5f - 0.5f * std::cos(juce::MathConstants<float>::twoPi * phase);

    return phase < 0.5f ? 1.0f : 0.0f;
}

float PitchShifter::readInterpolated(const ChannelState& state, float position) const
{
    while (position < 0.0f)
        position += static_cast<float>(bufferSize);

    while (position >= static_cast<float>(bufferSize))
        position -= static_cast<float>(bufferSize);

    const auto index = static_cast<int>(position);
    const auto nextIndex = (index + 1) % bufferSize;
    const auto fraction = position - static_cast<float>(index);

    const auto sample0 = state.delayBuffer[static_cast<size_t>(index)];
    const auto sample1 = state.delayBuffer[static_cast<size_t>(nextIndex)];

    return sample0 + fraction * (sample1 - sample0);
}

float PitchShifter::processSample(ChannelState& state, float input)
{
    const auto writeIndex = static_cast<int>(state.writePos) % bufferSize;
    state.delayBuffer[static_cast<size_t>(writeIndex)] = input;

    const bool smoothCrossfade = mode == ShifterMode::chords;
    const auto head0 = state.activeHead;
    const auto head1 = 1 - head0;

    const auto distance0 = std::fmod(state.writePos - state.readPos[head0] + static_cast<float>(bufferSize),
                                     static_cast<float>(bufferSize));
    const auto distance1 = std::fmod(state.writePos - state.readPos[head1] + static_cast<float>(bufferSize),
                                     static_cast<float>(bufferSize));

    const auto fadePhase0 = distance0 / headSpacing;
    const auto fadePhase1 = distance1 / headSpacing;

    state.crossfade[head0] = crossfadeWeight(fadePhase0, smoothCrossfade);
    state.crossfade[head1] = crossfadeWeight(fadePhase1, smoothCrossfade);

    auto output = readInterpolated(state, state.readPos[head0]) * state.crossfade[head0]
                + readInterpolated(state, state.readPos[head1]) * state.crossfade[head1];

    if (classicGlitchAmount > 0.0f)
    {
        if (state.glitchHold > 0.0f)
        {
            output *= 0.65f + 0.35f * std::sin(state.glitchHold * 37.0f);
            state.glitchHold -= 1.0f / static_cast<float>(sampleRate);
        }

        if (fadePhase0 < 0.04f || fadePhase1 < 0.04f)
            state.glitchHold = 0.006f;
    }

    state.writePos += 1.0f;
    if (state.writePos >= static_cast<float>(bufferSize))
        state.writePos -= static_cast<float>(bufferSize);

    for (int head = 0; head < 2; ++head)
    {
        state.readPos[static_cast<size_t>(head)] += pitchRatio;

        if (state.readPos[static_cast<size_t>(head)] >= static_cast<float>(bufferSize))
        {
            state.readPos[static_cast<size_t>(head)] -= static_cast<float>(bufferSize);

            if (head == state.activeHead)
                state.activeHead = 1 - state.activeHead;
        }
    }

    return output;
}

float PitchShifter::processSample(int channel, float input)
{
    const auto channelIndex = juce::jlimit(0, 1, channel);
    return processSample(channels[static_cast<size_t>(channelIndex)], input);
}

void PitchShifter::processBlock(juce::AudioBuffer<float>& buffer)
{
    const auto numChannels = juce::jmin(buffer.getNumChannels(), 2);
    const auto numSamples = buffer.getNumSamples();

    for (int sample = 0; sample < numSamples; ++sample)
    {
        for (int channel = 0; channel < numChannels; ++channel)
        {
            const auto input = buffer.getSample(channel, sample);
            const auto output = processSample(channel, input);
            buffer.setSample(channel, sample, output);
        }
    }
}

} // namespace whammy
