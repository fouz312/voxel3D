// px.h - pixel helpers shared by the content registry and the procedural art.
#pragma once
#include <algorithm>
#include <cstdint>
namespace vx {
using Px = uint32_t;  // bytes in memory: R,G,B,A (little endian) = raylib PIXELFORMAT_UNCOMPRESSED_R8G8B8A8
inline int cl(int v) { return std::max(0, std::min(255, v)); }
inline Px rgba(int r, int g, int b, int a = 255) { return (uint32_t)cl(r) | ((uint32_t)cl(g) << 8) | ((uint32_t)cl(b) << 16) | ((uint32_t)cl(a) << 24); }
inline int pr(Px p) { return p & 255; }
inline int pg(Px p) { return (p >> 8) & 255; }
inline int pb(Px p) { return (p >> 16) & 255; }
inline int pa(Px p) { return (p >> 24) & 255; }
inline Px shade(Px c, int d) { return rgba(pr(c) + d, pg(c) + d, pb(c) + d, pa(c)); }

}  // namespace vx
