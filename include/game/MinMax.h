#ifndef GAME_MINMAX_H
#define GAME_MINMAX_H

/*
 * Out-of-line min/max function templates (by reference, like std::min/std::max but ties
 * return b). Instances: Min<int> 0x020A11B0, Max<int> 0x020A11C4, Min<u8> 0x020A237C,
 * Max<u8> 0x020A2390, Min<u32> 0x0200E798.
 */
template <class T> const T &Min(const T &a, const T &b);
template <class T> const T &Max(const T &a, const T &b);

/* Out-of-line clamp (by value): lo if v < lo, hi if v > hi. Instances: Clamp<int> 0x020BB470,
 * Clamp<u16> 0x020BB51C. */
template <class T> T Clamp(const T &v, const T &lo, const T &hi);

#endif
