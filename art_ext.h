// art_ext.h - procedural painters for the registry's tile specs and item icons. Included at the end of art.h.
#pragma once
namespace vx {
inline float nz(uint32_t seed, int x, int y, int k = 0) { return hash3(seed, x, y, k); }
inline Px jit(Px c, uint32_t seed, int x, int y, int amp) { return shade(c, (int)((nz(seed, x, y, 1) - .5f) * 2 * amp)); }
inline Px mix(Px a, Px b, float t) { return rgba((int)(pr(a) + (pr(b) - pr(a)) * t), (int)(pg(a) + (pg(b) - pg(a)) * t), (int)(pb(a) + (pb(b) - pb(a)) * t), (int)(pa(a) + (pa(b) - pa(a)) * t)); }

inline Tex paintSpec(int id) {
  Tex t; const Reg& R = reg(); int i = id - T_COUNT;
  if (i < 0 || i >= (int)R.tiles.size()) { t = speckle(255, 0, 255, 0, 1); return t; }
  const TileSpec& sp = R.tiles[i];
  const Px a = sp.a, b = sp.b ? sp.b : shade(sp.a, -40), c = sp.c ? sp.c : shade(sp.a, 40);
  const uint32_t sd = sp.seed; const int arg = sp.arg;
  auto P = [&](int x, int y, Px v) { if (x >= 0 && x < 16 && y >= 0 && y < 16) t.at(x, y) = v; };
  t.fill(0);
  switch (sp.pat) {
    case P_SPECKLE: for (int y = 0; y < 16; y++) for (int x = 0; x < 16; x++) { Px v = jit(a, sd, x, y, 14); if (nz(sd, x, y, 5) < .18f) v = jit(b, sd, x, y, 10); P(x, y, v); } break;
    case P_STONE: for (int y = 0; y < 16; y++) for (int x = 0; x < 16; x++) P(x, y, jit(a, sd, x, y, 10));
      for (int k = 0; k < 5; k++) { int cx = (int)(nz(sd, k, 0, 8) * 14), cy = (int)(nz(sd, k, 1, 8) * 14); P(cx, cy, b); P(cx + 1, cy, b); P(cx, cy + 1, b); } break;
    case P_COBBLE: for (int y = 0; y < 16; y++) for (int x = 0; x < 16; x++) { Px v = jit(a, sd, x, y, 14); if ((x + 3 * (y / 5)) % 5 == 0 || y % 5 == 0) v = shade(v, -38); P(x, y, v); }
      if (arg == 1) for (int k = 0; k < 36; k++) P((int)(nz(sd, k, 2, 9) * 16), (int)(nz(sd, k, 3, 9) * 16), jit(b, sd, k, 0, 12)); break;
    case P_BRICKS: for (int y = 0; y < 16; y++) for (int x = 0; x < 16; x++) { Px v = jit(a, sd, x, y, 10); if (y % 4 == 3 || (x + ((y / 4) % 2) * 4) % 8 == 0) v = b; P(x, y, v); }
      if (arg == 1) for (int k = 0; k < 40; k++) P((int)(nz(sd, k, 2, 9) * 16), (int)(nz(sd, k, 3, 9) * 16), shade(b, 20)); break;
    case P_TILES: for (int y = 0; y < 16; y++) for (int x = 0; x < 16; x++) { Px v = jit(a, sd, x, y, 8); if (x % 8 == 7 || y % 8 == 7) v = b; else if (x % 8 == 0 || y % 8 == 0) v = shade(a, 22); P(x, y, v); }
      if (arg == 1) for (int k = 0; k < 28; k++) P((int)(nz(sd, k, 2, 9) * 16), (int)(nz(sd, k, 3, 9) * 16), jit(rgba(70, 110, 60), sd, k, 4, 12)); break;
    case P_PLANKS: for (int y = 0; y < 16; y++) for (int x = 0; x < 16; x++) { Px v = jit(a, sd, x, y, 8); if (y % 4 == 3 || x == ((y / 4) % 2 ? 3 : 11)) v = shade(v, -28); P(x, y, v); } break;
    case P_LOGSIDE: for (int y = 0; y < 16; y++) for (int x = 0; x < 16; x++) { int d = (int)((nz(sd, x, 0, 3) - .5f) * 40); P(x, y, rgba(pr(a) + d, pg(a) + d * 3 / 4, pb(a) + d / 2)); } break;
    case P_LOGTOP: for (int y = 0; y < 16; y++) for (int x = 0; x < 16; x++) { float d = std::max(std::fabs(x - 7.5f), std::fabs(y - 7.5f)); P(x, y, d > 6.5f ? c : ((int)d % 2 ? a : b)); } break;
    case P_ORE: { Px oc = a, base = b; bool nether = arg == 2;
      for (int y = 0; y < 16; y++) for (int x = 0; x < 16; x++) P(x, y, jit(base, sd + 1, x, y, nether ? 14 : 10));
      if (arg == 3) { for (int y = 0; y < 16; y++) for (int x = 0; x < 16; x++) if (nz(sd, x / 3, y / 3, 6) > .5f) P(x, y, jit(a, sd, x, y, 12)); break; }
      for (int k = 0; k < 6; k++) { int cx = 2 + (int)(nz(sd, k, 1, 2) * 12), cy = 2 + (int)(nz(sd, k, 2, 3) * 12); for (int dy = 0; dy < 2; dy++) for (int dx = 0; dx < 2; dx++) if (nz(sd, k * 7 + dx, dy, 5) > .2f) P(cx + dx, cy + dy, shade(oc, (int)((nz(sd, cx + dx, cy + dy, 9) - .5f) * 30))); }
      break; }
    case P_WOOL: for (int y = 0; y < 16; y++) for (int x = 0; x < 16; x++) { Px v = jit(a, sd, x, y, 7); if ((x + y) % 4 == 0) v = shade(v, -9); P(x, y, v); } break;
    case P_GLASS: { int mode = arg;
      for (int y = 0; y < 16; y++) for (int x = 0; x < 16; x++) {
        bool edge = x == 0 || y == 0 || x == 15 || y == 15; Px v;
        if (mode == 3) v = (x == 7 || x == 8 || y == 7 || y == 8) ? rgba(pr(a), pg(a), pb(a), 255) : rgba(0, 0, 0, 0);
        else if (mode == 0) v = edge ? rgba(200, 235, 245, 235) : (x == y && x < 7 && x > 1) ? rgba(255, 255, 255, 170) : rgba(190, 225, 240, 55);
        else if (mode == 1) v = edge ? rgba(pr(a), pg(a), pb(a), 235) : (x == y && x < 7 && x > 1) ? rgba(255, 255, 255, 140) : rgba(pr(a), pg(a), pb(a), 120);
        else v = edge ? rgba(pr(a) / 2, pg(a) / 2, pb(a) / 2, 245) : rgba(pr(a) / 2, pg(a) / 2, pb(a) / 2, 190);
        P(x, y, v); } break; }
    case P_CONCRETE: for (int y = 0; y < 16; y++) for (int x = 0; x < 16; x++) P(x, y, jit(a, sd, x, y, 3)); break;
    case P_POWDER: for (int y = 0; y < 16; y++) for (int x = 0; x < 16; x++) P(x, y, jit(a, sd, x, y, 12)); break;
    case P_TERRA: for (int y = 0; y < 16; y++) for (int x = 0; x < 16; x++) { Px v = jit(a, sd, x, y, 5); if (y % 6 == 0) v = shade(v, -8); P(x, y, v); } break;
    case P_GLAZED: for (int y = 0; y < 16; y++) for (int x = 0; x < 16; x++) {
        int pat = arg % 8;
        bool on = pat == 0 ? ((x + y) % 8 < 3) : pat == 1 ? (std::abs(x - 7) + std::abs(y - 7) < 5) : pat == 2 ? ((x / 4 + y / 4) % 2) : pat == 3 ? (x % 8 < 2 || y % 8 < 2) : pat == 4 ? (std::hypot(x - 7.5f, y - 7.5f) < 5.f && std::hypot(x - 7.5f, y - 7.5f) > 2.5f) : pat == 5 ? (std::abs(x - y) < 2 || std::abs(x + y - 15) < 2) : pat == 6 ? (x > 3 && x < 12 && y > 3 && y < 12 && (x + y) % 2) : (y % 5 == 2 || x % 5 == 2);
        Px v = on ? ((arg / 8) ? c : shade(a, 50)) : a; if (x == 0 || y == 0 || x == 15 || y == 15) v = b; P(x, y, shade(v, (int)((nz(sd, x, y, 2) - .5f) * 6))); } break;
    case P_SMOOTH: for (int y = 0; y < 16; y++) for (int x = 0; x < 16; x++) { Px v = jit(a, sd, x, y, 4); if (x == 0 || y == 0) v = shade(a, 12); if (x == 15 || y == 15) v = b; P(x, y, v); } break;
    case P_CHISEL: for (int y = 0; y < 16; y++) for (int x = 0; x < 16; x++) { Px v = jit(a, sd, x, y, 5); int d = std::max(std::abs(x * 2 - 15), std::abs(y * 2 - 15)); if (d >= 13) v = b; else if (d >= 9 && d <= 10) v = shade(a, -22); else if (d < 5) v = shade(a, 16); P(x, y, v); } break;
    case P_PILLAR: for (int y = 0; y < 16; y++) for (int x = 0; x < 16; x++) { Px v = jit(a, sd, x, y, 4); if (x < 2 || x > 13 || y < 2 || y > 13) v = b; P(x, y, v); } break;
    case P_FLUTE: for (int y = 0; y < 16; y++) for (int x = 0; x < 16; x++) { Px v = jit(a, sd, x, y, 4); if (x % 4 == 0) v = b; else if (x % 4 == 1) v = shade(a, 14); P(x, y, v); } break;
    case P_LEAVES: for (int y = 0; y < 16; y++) for (int x = 0; x < 16; x++) P(x, y, jit(a, sd, x, y, 28));
      for (int k = 0; k < 40; k++) { int x = (int)(nz(sd, k, 0, 7) * 16), y = (int)(nz(sd, k, 1, 7) * 16); P(x, y, shade(t.at(x, y), -45)); } break;
    case P_PLANT:
      switch (arg) {
        case 2: for (int x = 2; x < 14; x++) { int h = 4 + (int)(nz(sd, x, 0, 2) * 9); for (int y = 16 - h; y < 16; y++) P(x, y, jit(y < 16 - h + 2 ? c : a, sd, x, y, 12)); } break;
        case 3: for (int k = 0; k < 5; k++) for (int y = 3; y < 16; y++) { int x = 8 + (int)((k - 2) * (16 - y) * .45f); P(x, y, jit(k % 2 ? a : b, sd, x, y, 10)); } break;
        case 4: for (int k = 0; k < 22; k++) P(2 + (int)(nz(sd, k, 0, 3) * 12), 2 + (int)(nz(sd, k, 1, 3) * 12), jit(a, sd, k, 3, 20)); break;
        case 5: for (int k = 0; k < 16; k++) { P(k, k, a); P(15 - k, k, a); } for (int k = 0; k < 16; k++) { P(8, k, shade(a, -20)); P(k, 8, shade(a, -20)); } break;
        case 6: for (int y = 0; y < 16; y++) { P(7, y, jit(a, sd, 7, y, 12)); P(8, y, jit(b, sd, 8, y, 12)); if (y % 5 == 2) { P(5, y, a); P(10, y, a); P(4, y - 1, c); P(11, y - 1, c); } } break;
        case 7: for (int y = 0; y < 16; y++) for (int x = 0; x < 16; x++) if (std::hypot(x - 7.5f, y - 7.5f) < 7.f && !(x > 7 && y > 6 && y < 9)) P(x, y, jit(a, sd, x, y, 14)); break;
        case 8: for (int y = 0; y < 16; y++) for (int x = 0; x < 16; x++) if (x < 3 || x > 12 || y < 2 || (nz(sd, x, y, 3) < .2f)) P(x, y, jit(a, sd, x, y, 20)); break;
        case 9: for (int k = 0; k < 9; k++) for (int y = 4; y < 16; y++) { int x = 8 + (int)((k - 4) * (16 - y) * .3f); if (nz(sd, k, y, 3) < .8f) P(x, y, a); } break;
        case 11: for (int k = 0; k < 6; k++) for (int y = 5; y < 16; y++) { int x = 8 + (int)((k - 3) * (16 - y) * .35f); P(x, y, jit(k % 2 ? a : b, sd, x, y, 14)); } break;
        default: break; }
      break;
    case P_FLOWER: { for (int y = 7; y < 16; y++) { P(7, y, b); P(8, y, shade(b, -20)); }
      if (arg == 8) { for (int y = 4; y < 9; y++) for (int x = 4; x < 12; x++) if (std::hypot(x - 7.5f, y - 6.f) < 4.3f) P(x, y, a); for (int y = 9; y < 16; y++) { P(7, y, c); P(8, y, c); } break; }
      for (int dy = -2; dy <= 2; dy++) for (int dx = -2; dx <= 2; dx++) if (std::abs(dx) + std::abs(dy) <= 3) P(7 + dx, 4 + dy, (dx == 0 && dy == 0) ? ((arg == 6 || arg == 3) ? b : c) : a);
      if (arg == 3) for (int dy = -3; dy <= 3; dy++) for (int dx = -3; dx <= 3; dx++) if (dx * dx + dy * dy <= 9) P(7 + dx, 4 + dy, jit(a, sd, dx, dy, 15));
      break; }
    case P_LAMP: for (int y = 0; y < 16; y++) for (int x = 0; x < 16; x++) { Px v = jit(a, sd, x, y, 8); if ((x + y) % 6 == 0) v = b; if (arg == 1 && (x == 7 || x == 8)) v = c; P(x, y, v); } break;
    case P_RUNES: for (int y = 0; y < 16; y++) for (int x = 0; x < 16; x++) { Px v = jit(a, sd, x, y, 6); if (nz(sd, x / 2, y / 2, 5) > .78f && (x % 2 == 0)) v = jit(b, sd, x, y, 20); P(x, y, v); } break;
    case P_STRIPES: for (int y = 0; y < 16; y++) for (int x = 0; x < 16; x++) { Px v = jit(a, sd, x, y, 6);
        switch (arg) { case 0: if (y % 4 == 3) v = b; break; case 1: if (x % 4 == 3) v = b; break; case 2: if ((x + y) % 4 < 1) v = b; break; case 3: if (x % 4 == 1 && y % 3) v = rgba(240, 230, 150); else if (x % 8 == 0) v = b; break;
          case 4: if (x % 4 == 0) v = b; if (x % 4 == 1) v = shade(a, 14); break; case 5: if (x % 5 == 0) v = b; if (y > 13) v = shade(a, -30); break;
          case 6: { bool eye = (x >= 3 && x <= 5 && y >= 4 && y <= 6) || (x >= 10 && x <= 12 && y >= 4 && y <= 6); bool mouth = y >= 9 && y <= 11 && x >= 3 && x <= 12 && (x % 3 != 1); if (eye || mouth) v = c; break; }
          case 7: if (nz(sd, x / 3, y / 3, 5) > .6f) v = b; if (x == 0 || y == 0 || x == 15 || y == 15) v = c; break; default: break; }
        P(x, y, v); } break;
    case P_MOSS: for (int y = 0; y < 16; y++) for (int x = 0; x < 16; x++) { Px v = jit(a, sd, x, y, 16); if (nz(sd, x, y, 4) < .3f) v = jit(b, sd, x, y, 10); P(x, y, v); } break;
    case P_CRYSTAL: for (int y = 0; y < 16; y++) for (int x = 0; x < 16; x++) { Px v = jit(a, sd, x, y, 10); int d = (x * 3 + y * 2) % 14; if (d < 2) v = c; else if (d == 7) v = b; P(x, y, v); } break;
    case P_WART: for (int y = 0; y < 16; y++) for (int x = 0; x < 16; x++) { Px v = jit(a, sd, x, y, 14); if (nz(sd, x / 2, y / 2, 3) > .6f) v = jit(b, sd, x, y, 12); P(x, y, v); } break;
    case P_CRACKED: for (int y = 0; y < 16; y++) for (int x = 0; x < 16; x++) P(x, y, jit(a, sd, x, y, 10));
      for (int k = 0; k < 4; k++) { int x = (int)(nz(sd, k, 0, 6) * 14), y = (int)(nz(sd, k, 1, 6) * 14); for (int s2 = 0; s2 < 7; s2++) P(x + s2 / 2, y + s2, arg == 1 ? c : b); } break;
    case P_GRASSY: for (int y = 0; y < 16; y++) for (int x = 0; x < 16; x++) { Px v = jit(a, sd, x, y, 12); if (arg == 1) { int d = 3 + (int)(nz(sd, x, 0, 2) * 3); if (y < d) v = jit(b, sd, x, y, 12); } else if (nz(sd, x, y, 4) < .3f) v = jit(b, sd, x, y, 10); P(x, y, v); } break;
    case P_DRIPS: for (int y = 0; y < 16; y++) for (int x = 0; x < 16; x++) { Px v = jit(a, sd, x, y, 10); if (arg == 0 && (x + y * 2) % 7 == 0) v = b; if (arg == 1) { int w = std::max(0, 6 - y / 2); v = (std::abs(x - 7) <= w) ? jit(a, sd, x, y, 12) : 0; } P(x, y, v); } break;
    case P_BASALT: for (int y = 0; y < 16; y++) for (int x = 0; x < 16; x++) { Px v = jit(a, sd, x, y, 8); if (arg == 1) { if (x % 4 == 0) v = b; else if (x % 4 == 1) v = shade(a, 10); } else if ((x + y) % 5 == 0) v = b; P(x, y, v); } break;
    case P_SNOWDRIFT: for (int y = 0; y < 16; y++) for (int x = 0; x < 16; x++) { Px v = jit(a, sd, x, y, 5); if (y % 5 == 4) v = b; P(x, y, v); } break;
    case P_TORCH: for (int y = 5; y < 16; y++) { P(7, y, jit(rgba(110, 80, 40), sd, 7, y, 10)); P(8, y, jit(rgba(90, 64, 30), sd, 8, y, 10)); }
      for (int y = 2; y < 6; y++) for (int x = 6; x < 10; x++) P(x, y, (y == 2 || x == 6) ? shade(a, 40) : a); break;
    case P_NOTE: for (int y = 0; y < 16; y++) for (int x = 0; x < 16; x++) { Px v = jit(a, sd, x, y, 6); if (x == 0 || y == 0 || x == 15 || y == 15) v = b; P(x, y, v); }
      if (arg == 4) { for (int x = 3; x < 13; x++) { P(x, 9, rgba(80, 50, 30)); P(x, 10, rgba(60, 36, 20)); } for (int y = 5; y < 9; y++) for (int x = 5; x < 11; x++) P(x, y, (x + y) % 2 ? rgba(255, 150, 30) : rgba(255, 220, 80)); } break;
    case P_LANTERN: for (int y = 0; y < 16; y++) for (int x = 0; x < 16; x++) { Px v = 0; bool body = x >= 4 && x <= 11 && y >= 5 && y <= 13; bool frame = body && (x == 4 || x == 11 || y == 5 || y == 13); bool top = (y >= 3 && y <= 4 && x >= 5 && x <= 10) || (y == 2 && x >= 7 && x <= 8); if (frame || top) v = jit(b, sd, x, y, 6); else if (body) v = jit(a, sd, x, y, 12); P(x, y, v); } break;
    case P_DIAMONDS: for (int y = 0; y < 16; y++) for (int x = 0; x < 16; x++) { Px v = jit(a, sd, x, y, 6); int dx = std::abs(x % 8 - 3), dy = std::abs(y % 8 - 3); if (dx + dy <= 2) v = shade(a, 30 - (dx + dy) * 20); if (x == 0 || y == 0 || x == 15 || y == 15) v = b; P(x, y, v); } break;
    case P_PRISM: for (int y = 0; y < 16; y++) for (int x = 0; x < 16; x++) { Px v = jit(a, sd, x, y, 10); if (((x + y) % 9 == 0) || ((x - y + 16) % 11 == 0)) v = b; P(x, y, v); } break;
    default: t = speckle(255, 0, 255, 0, 1); break;
  }
  return t;
}

inline Tex paintItem(const ItemDef& d, int id) {
  Tex t; t.fill(0);
  auto P = [&](int x, int y, Px c) { if (x >= 0 && x < 16 && y >= 0 && y < 16) t.at(x, y) = c; };
  const Px col = d.c1, dk = d.c2, lt = d.c3, brown = rgba(112, 78, 42), darkb = rgba(84, 58, 30);
  const uint32_t sd = (uint32_t)id * 977u + 3;
  switch (d.icon) {
    case IC_INGOT: for (int y = 5; y <= 10; y++) for (int x = 3 + (10 - y); x <= 11 + (10 - y); x++) P(x, y, y == 5 ? lt : y == 10 ? dk : col); break;
    case IC_GEM: for (int y = 0; y < 16; y++) for (int x = 0; x < 16; x++) { int dd = (int)(std::fabs(x - 7.5f) + std::fabs(y - 7.5f)); if (dd <= 6) P(x, y, dd >= 6 ? dk : (x < 8 && y < 8) ? lt : col); } break;
    case IC_DUST: for (int k = 0; k < 50; k++) P(3 + (int)(nz(sd, k, 0) * 10), 5 + (int)(nz(sd, k, 1) * 7), jit(col, sd, k, 3, 24)); break;
    case IC_LUMP: for (int y = 0; y < 16; y++) for (int x = 0; x < 16; x++) if (std::hypot(x - 7.5f, y - 8.f) < 4.6f + nz(sd, x, y) * .8f) P(x, y, (x + y < 14) ? jit(lt, sd, x, y, 10) : jit(col, sd, x, y, 14)); break;
    case IC_STICK: case IC_ROD: for (int i = 0; i < 11; i++) { P(3 + i, 13 - i, d.icon == IC_ROD ? col : brown); P(4 + i, 13 - i, d.icon == IC_ROD ? dk : darkb); } break;
    case IC_PICK: case IC_AXE: case IC_SHOVEL: case IC_HOE:
      for (int i = 0; i < 10; i++) { P(3 + i, 13 - i, brown); P(4 + i, 13 - i, darkb); }
      if (d.icon == IC_PICK) { for (int x = 4; x <= 13; x++) { P(x, 3, col); P(x, 4, dk); } P(4, 5, col); P(13, 5, col); P(3, 6, dk); P(14, 6, dk); }
      if (d.icon == IC_AXE) { for (int dy = 2; dy <= 7; dy++) for (int dx = 8; dx <= 12; dx++) P(dx, dy, dy < 4 ? lt : col); for (int dy = 3; dy <= 6; dy++) P(7, dy, dk); }
      if (d.icon == IC_SHOVEL) { for (int dy = 1; dy <= 5; dy++) for (int dx = 10; dx <= 14; dx++) if (!((dx == 10 || dx == 14) && (dy == 1 || dy == 5))) P(dx, dy, dx == 10 ? lt : col); }
      if (d.icon == IC_HOE) { for (int x = 8; x <= 13; x++) { P(x, 3, col); P(x, 2, dk); } P(8, 4, col); P(8, 5, dk); }
      break;
    case IC_SWORD: for (int i = 0; i < 9; i++) { P(5 + i, 11 - i, col); P(6 + i, 11 - i, lt); P(5 + i, 12 - i, dk); } for (int i = 0; i < 4; i++) P(3 + i, 9 + i, darkb); P(2, 14, brown); P(3, 13, brown); P(4, 12, brown); break;
    case IC_HELM: for (int y = 3; y <= 8; y++) for (int x = 3; x <= 12; x++) P(x, y, (y == 3 || x == 3) ? lt : (y == 8 || x == 12) ? dk : col); for (int y = 9; y <= 12; y++) for (int x : {3, 4, 5, 10, 11, 12}) P(x, y, x < 8 ? col : dk); break;
    case IC_CHEST: for (int y = 2; y <= 13; y++) for (int x = 2; x <= 13; x++) { if (y < 6 && x >= 6 && x <= 9) continue; P(x, y, (y == 2 || x == 2) ? lt : (y == 13 || x == 13) ? dk : col); } break;
    case IC_LEGS: for (int y = 2; y <= 6; y++) for (int x = 3; x <= 12; x++) P(x, y, (y == 2) ? lt : col); for (int y = 7; y <= 14; y++) for (int x : {3, 4, 5, 6, 9, 10, 11, 12}) P(x, y, x < 8 ? col : dk); break;
    case IC_BOOTS: for (int y = 8; y <= 13; y++) for (int x = 2; x <= 6; x++) P(x, y, (x == 2 || y == 8) ? lt : col); for (int y = 8; y <= 13; y++) for (int x = 9; x <= 13; x++) P(x, y, (x == 13 || y == 13) ? dk : col); break;
    case IC_FOOD: for (int y = 0; y < 16; y++) for (int x = 0; x < 16; x++) if ((x - 7) * (x - 7) / 25.f + (y - 8) * (y - 8) / 16.f <= 1.f) P(x, y, (x + y < 14) ? lt : dk); P(5, 7, col); P(9, 9, col); break;
    case IC_CROP: for (int y = 0; y < 16; y++) for (int x = 0; x < 16; x++) { float dd = std::fabs(x - 7.5f) / 3.5f + std::fabs(y - 9.f) / 5.5f; if (dd < 1.f) P(x, y, (x < 8 && y < 9) ? lt : col); } P(7, 3, rgba(70, 150, 50)); P(8, 3, rgba(70, 150, 50)); P(8, 2, rgba(70, 150, 50)); break;
    case IC_BOTTLE: for (int y = 7; y <= 14; y++) for (int x = 4; x <= 11; x++) if (std::hypot(x - 7.5f, y - 10.5f) < 4.2f) P(x, y, (y > 9) ? col : rgba(200, 230, 240, 180)); for (int y = 3; y <= 6; y++) for (int x = 6; x <= 9; x++) P(x, y, rgba(200, 230, 240, 200)); P(6, 2, brown); P(7, 2, brown); P(8, 2, brown); P(9, 2, brown); break;
    case IC_BOOK: for (int y = 2; y <= 13; y++) for (int x = 3; x <= 12; x++) P(x, y, x == 3 ? dk : (x == 12 || y == 2 || y == 13) ? lt : col); for (int y = 4; y <= 6; y++) for (int x = 6; x <= 10; x++) P(x, y, rgba(230, 210, 120)); break;
    case IC_DYE: for (int y = 0; y < 16; y++) for (int x = 0; x < 16; x++) if (std::hypot(x - 7.5f, y - 8.5f) < 4.4f) P(x, y, (x < 8 && y < 8) ? lt : col); break;
    case IC_ROUND: for (int y = 0; y < 16; y++) for (int x = 0; x < 16; x++) if (std::hypot(x - 7.5f, y - 7.5f) < 4.8f) P(x, y, (x < 7 && y < 7) ? lt : col); P(7, 7, dk); break;
    case IC_SLICE: for (int y = 4; y <= 11; y++) for (int x = 3; x <= 12; x++) if (y - 4 >= std::abs(x - 7.5f) * .7f - 1) P(x, y, y < 6 ? lt : col); break;
    case IC_SHARD: for (int i = 0; i < 8; i++) { P(4 + i, 11 - i, col); P(5 + i, 11 - i, lt); P(4 + i, 12 - i, dk); } break;
    case IC_COMPASS: for (int y = 0; y < 16; y++) for (int x = 0; x < 16; x++) if (std::hypot(x - 7.5f, y - 7.5f) < 5.4f) P(x, y, std::hypot(x - 7.5f, y - 7.5f) > 4.4f ? rgba(200, 200, 205) : rgba(230, 230, 225)); for (int i = 0; i < 4; i++) { P(7, 3 + i, col); P(8, 3 + i, col); } P(7, 9, rgba(60, 60, 70)); P(8, 10, rgba(60, 60, 70)); break;
    case IC_BOWL: for (int y = 8; y <= 12; y++) { int hw = 5 - (y == 12 ? 2 : 0); for (int x = 8 - hw; x < 8 + hw; x++) P(x, y, y == 8 ? col : (x < 8 ? shade(brown, 10) : darkb)); } break;
    case IC_PAPER: for (int y = 3; y <= 12; y++) for (int x = 4; x <= 11; x++) P(x, y, (x == 4 || y == 3) ? lt : col); for (int y = 5; y <= 10; y += 2) for (int x = 5; x <= 9; x++) P(x, y, rgba(150, 150, 140)); break;
    case IC_BRICK: for (int y = 6; y <= 10; y++) for (int x = 3; x <= 12; x++) P(x, y, y == 6 ? lt : y == 10 ? dk : col); break;
    default: for (int y = 5; y < 11; y++) for (int x = 5; x < 11; x++) P(x, y, rgba(255, 0, 255)); break;
  }
  return t;
}
}  // namespace vx
