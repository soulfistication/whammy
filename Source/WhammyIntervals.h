#pragma once

#include <cmath>

namespace whammy
{

enum class Interval
{
    twoOctUp = 0,
    oneOctUp,
    fifthUp,
    fourthUp,
    secondDown,
    fourthDown,
    fifthDown,
    oneOctDown,
    twoOctDown,
    diveBomb,
    harmonyOctUp,
    harmonyFifthUp,
    harmonyFourthUp,
    harmonyOctDown,
    harmonyFifthDown,
    harmonyFourthDown,
    count
};

inline int intervalSemitones(Interval interval)
{
    switch (interval)
    {
        case Interval::twoOctUp:        return 24;
        case Interval::oneOctUp:        return 12;
        case Interval::fifthUp:         return 7;
        case Interval::fourthUp:        return 5;
        case Interval::secondDown:      return -2;
        case Interval::fourthDown:      return -5;
        case Interval::fifthDown:       return -7;
        case Interval::oneOctDown:      return -12;
        case Interval::twoOctDown:      return -24;
        case Interval::diveBomb:        return -36;
        case Interval::harmonyOctUp:    return 12;
        case Interval::harmonyFifthUp:  return 7;
        case Interval::harmonyFourthUp: return 5;
        case Interval::harmonyOctDown:  return -12;
        case Interval::harmonyFifthDown:return -7;
        case Interval::harmonyFourthDown:return -5;
        default:                        return 0;
    }
}

inline bool isHarmonyInterval(Interval interval)
{
    return interval >= Interval::harmonyOctUp;
}

inline const char* intervalName(Interval interval)
{
    switch (interval)
    {
        case Interval::twoOctUp:         return "2 Oct Up";
        case Interval::oneOctUp:         return "1 Oct Up";
        case Interval::fifthUp:          return "5th Up";
        case Interval::fourthUp:         return "4th Up";
        case Interval::secondDown:       return "2nd Down";
        case Interval::fourthDown:       return "4th Down";
        case Interval::fifthDown:        return "5th Down";
        case Interval::oneOctDown:       return "1 Oct Down";
        case Interval::twoOctDown:       return "2 Oct Down";
        case Interval::diveBomb:         return "Dive Bomb";
        case Interval::harmonyOctUp:     return "Oct + Dry";
        case Interval::harmonyFifthUp:   return "5th + Dry";
        case Interval::harmonyFourthUp:  return "4th + Dry";
        case Interval::harmonyOctDown:   return "Oct - Dry";
        case Interval::harmonyFifthDown: return "5th - Dry";
        case Interval::harmonyFourthDown:return "4th - Dry";
        default:                         return "Unknown";
    }
}

inline float semitonesToRatio(float semitones)
{
    return std::pow(2.0f, semitones / 12.0f);
}

} // namespace whammy
