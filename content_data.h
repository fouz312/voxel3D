// content_data.h - the block / item definitions that fill the registry (see content.h).
// To add content: append to the functions below (or add a new function and call it at the end of buildContent).
// Never reorder or delete entries: ids follow registration order. (Saves also carry a name palette, see saveio.h.)
#pragma once
#include "content.h"

namespace vx {
struct Ctx { Builder& B; Known& k; std::unordered_map<int, int> stairOf, slabOf, wallOf; };
inline Px C3(int r, int g, int b) { return rgba(r, g, b); }
inline int cube(Ctx& X, const std::string& n, float hard, int tool, int req, int tile, uint16_t flags = 0, uint8_t shape = SH_FULL, uint8_t light = 0, uint8_t snd = 0, int drop = -1, bool solid = true, bool trans = false, uint8_t aux = 0) {
  return X.B.block(n, hard, tool, req, drop, solid, trans, tile, tile, tile, flags, shape, light, aux, snd);
}
struct FamIds { int base = 0, stair = 0, slab = 0, wall = 0; };
// A building material with optional stairs / slab / wall variants that share its textures.
inline FamIds family(Ctx& X, const std::string& n, int tTop, int tSide, int tBot, float hard, int req, int tool, bool stair, bool slab, bool wall, int existing = 0, uint8_t snd = 0, uint16_t extra = 0) {
  Builder& B = X.B; FamIds f;
  f.base = existing ? existing : B.block(n, hard, tool, req, -1, true, false, tTop, tSide, tBot, extra, SH_FULL, 0, 0, snd);
  std::string nm = existing ? std::string(binfo(existing).name) : n;
  if (stair) f.stair = B.block(nm + " Stairs", hard, tool, req, -1, true, false, tTop, tSide, tBot, F_FACING, SH_STAIR, 0, 0, snd);
  if (slab) f.slab = B.block(nm + " Slab", hard, tool, req, -1, true, false, tTop, tSide, tBot, 0, SH_SLAB, 0, 0, snd);
  if (wall) f.wall = B.block(nm + " Wall", hard, tool, req, -1, true, false, tTop, tSide, tBot, 0, SH_WALL, 0, 0, snd);
  if (f.stair) X.stairOf[f.base] = f.stair; if (f.slab) X.slabOf[f.base] = f.slab; if (f.wall) X.wallOf[f.base] = f.wall;
  return f;
}
inline FamIds stoneFam(Ctx& X, const std::string& n, uint8_t pat, Px a, Px b, float hard, bool wall = true, int req = 1, uint8_t arg = 0) { int t = X.B.tile(pat, a, b, 0, 0, arg); return family(X, n, t, t, t, hard, req, 0, true, true, wall); }

// ------------------------------------------------------------------------------------------------ items
inline void cItems(Ctx& X) {
  Builder& B = X.B; Known& k = X.k;
  auto mat = [&](const char* n, uint8_t ic, Px c) -> int { B.item(n, IK_MISC, ic, c); return B.itemId(); };
  k.iCopper = mat("Copper Ingot", IC_INGOT, C3(214, 120, 80));
  k.iRawIron = mat("Raw Iron", IC_LUMP, C3(200, 160, 130)); k.iRawGold = mat("Raw Gold", IC_LUMP, C3(235, 200, 70)); k.iRawCopper = mat("Raw Copper", IC_LUMP, C3(190, 110, 80));
  k.iLapis = mat("Lapis Lazuli", IC_GEM, C3(40, 70, 190)); k.iRedstone = mat("Redstone", IC_DUST, C3(200, 20, 20)); k.iQuartz = mat("Nether Quartz", IC_GEM, C3(236, 230, 224));
  k.iNetheriteScrap = mat("Netherite Scrap", IC_SHARD, C3(110, 70, 60)); k.iNetherite = mat("Netherite Ingot", IC_INGOT, C3(70, 60, 70));
  k.iAmethyst = mat("Amethyst Shard", IC_SHARD, C3(170, 120, 230)); k.iBlaze = mat("Blaze Powder", IC_DUST, C3(250, 180, 40)); k.iBlazeRod = mat("Blaze Rod", IC_ROD, C3(250, 190, 40));
  k.iGhastTear = mat("Ghast Tear", IC_ROUND, C3(235, 240, 245)); k.iMagmaCream = mat("Magma Cream", IC_ROUND, C3(220, 130, 40)); k.iSlime = mat("Slimeball", IC_ROUND, C3(110, 200, 90));
  mat("Spider Eye", IC_ROUND, C3(150, 40, 60)); mat("Fermented Spider Eye", IC_ROUND, C3(120, 60, 70)); mat("Glistering Melon Slice", IC_SLICE, C3(230, 190, 50));
  k.iSugar = mat("Sugar", IC_DUST, C3(240, 240, 240)); k.iPaper = mat("Paper", IC_PAPER, C3(235, 235, 225)); k.iClay = mat("Clay Ball", IC_ROUND, C3(160, 165, 180));
  k.iBrick = mat("Brick", IC_BRICK, C3(170, 85, 70)); k.iNetherBrick = mat("Nether Brick", IC_BRICK, C3(60, 28, 34)); mat("Iron Nugget", IC_SHARD, C3(220, 220, 226)); mat("Gold Nugget", IC_SHARD, C3(250, 214, 60));
  mat("Ink Sac", IC_DUST, C3(25, 25, 40)); mat("Prismarine Shard", IC_SHARD, C3(100, 190, 170)); k.iPrism = mat("Prismarine Crystals", IC_GEM, C3(190, 240, 230));
  k.iBonemeal = mat("Bone Meal", IC_DUST, C3(235, 232, 220)); k.iEgg = mat("Egg", IC_ROUND, C3(230, 220, 190)); mat("Nether Star", IC_GEM, C3(240, 240, 250));
  mat("Compass", IC_COMPASS, C3(200, 60, 60)); k.iBook = mat("Book", IC_BOOK, C3(130, 80, 50));
  for (int i = 0; i < 16; i++) { B.item(std::string(dyes()[i].name) + " Dye", IK_DYE, IC_DYE, dyes()[i].c); k.iDye[i] = B.itemId(); }
  auto food = [&](const char* n, int f, float sat, Px c, uint8_t ic = IC_FOOD) -> int { ItemDef& d = B.item(n, IK_FOOD, ic, c); d.food = f; d.sat = sat; return B.itemId(); };
  k.iBread = food("Bread", 5, 6, C3(190, 140, 70)); k.iCarrot = food("Carrot", 3, 3.6f, C3(240, 140, 30), IC_CROP); k.iPotato = food("Potato", 1, .6f, C3(200, 170, 90), IC_CROP);
  k.iBaked = food("Baked Potato", 5, 6, C3(210, 160, 80), IC_CROP); food("Beetroot", 1, 1.2f, C3(150, 30, 50), IC_CROP); k.iMelonSlice = food("Melon Slice", 2, 1.2f, C3(210, 60, 60), IC_SLICE);
  k.iGoldApple = food("Golden Apple", 4, 9.6f, C3(250, 214, 60)); k.iGoldCarrot = food("Golden Carrot", 6, 14.4f, C3(250, 200, 40), IC_CROP);
  food("Mushroom Stew", 6, 7.2f, C3(190, 130, 100), IC_BOWL); k.iCookie = food("Cookie", 2, .4f, C3(190, 130, 70), IC_ROUND);
  food("Pumpkin Pie", 8, 4.8f, C3(220, 130, 40), IC_SLICE); food("Sweet Berries", 2, .4f, C3(200, 40, 60), IC_ROUND);
  k.iCod = food("Raw Cod", 2, .4f, C3(190, 170, 140)); k.iSalmon = food("Raw Salmon", 2, .4f, C3(230, 120, 100));
  k.iCookedCod = food("Cooked Cod", 5, 6, C3(190, 150, 100)); k.iCookedSalmon = food("Cooked Salmon", 6, 9.6f, C3(220, 130, 90));
  k.iMutton = food("Raw Mutton", 2, 1.2f, C3(200, 90, 80)); k.iCookedMutton = food("Cooked Mutton", 6, 9.6f, C3(150, 90, 60));
  mat("Wheat", IC_CROP, C3(220, 190, 80)); k.iWheat = B.itemId();
  // copper tools and armor (netherite / frostium gear arrives with the smithing table and Ice Caves stages)
  const char* ty[5] = {"Pickaxe", "Axe", "Shovel", "Sword", "Hoe"}; const uint8_t ti[5] = {IC_PICK, IC_AXE, IC_SHOVEL, IC_SWORD, IC_HOE}; const int dmgs[5] = {3, 4, 3, 5, 1};
  for (int t = 0; t < 5; t++) { ItemDef& d = B.item(std::string("Copper ") + ty[t], IK_TOOL, ti[t], tierDef(5).color); d.stack = 1; d.ttype = t; d.tier = 5; d.dur = tierDef(5).dur; d.dmg = dmgs[t]; }
  const char* pn[4] = {"Helmet", "Chestplate", "Leggings", "Boots"}; const uint8_t pi[4] = {IC_HELM, IC_CHEST, IC_LEGS, IC_BOOTS}; static const int base[4] = {11, 16, 15, 13};
  for (int p = 0; p < 4; p++) { ItemDef& d = B.item(std::string("Copper ") + pn[p], IK_ARMOR, pi[p], armorMatDef(4).color); d.stack = 1; d.apiece = p; d.amat = 4; d.dur = base[p] * armorMatDef(4).durMult; }
}

// ------------------------------------------------------------------------------------------------ wood
inline void cWood(Ctx& X) {
  Builder& B = X.B; Known& k = X.k;
  struct W { const char* n; Px plank, bark, ring, leaf; bool nether; };
  const W ws[] = {{"Spruce", C3(114, 84, 48), C3(60, 40, 22), C3(110, 82, 48), C3(50, 90, 55), false}, {"Birch", C3(196, 180, 120), C3(222, 220, 210), C3(196, 180, 120), C3(110, 150, 70), false},
                  {"Jungle", C3(160, 115, 80), C3(85, 70, 30), C3(170, 120, 80), C3(40, 140, 30), false}, {"Acacia", C3(170, 90, 50), C3(105, 98, 90), C3(176, 94, 54), C3(100, 130, 40), false},
                  {"Dark Oak", C3(66, 43, 20), C3(44, 30, 16), C3(66, 43, 20), C3(30, 90, 30), false}, {"Crimson", C3(110, 48, 70), C3(100, 40, 60), C3(130, 60, 80), C3(0, 0, 0), true},
                  {"Warped", C3(40, 110, 100), C3(30, 90, 90), C3(50, 130, 120), C3(0, 0, 0), true}};
  {  // oak keeps its legacy planks / log textures
    int pl = T_PLANKS; int st = B.tile(P_LOGSIDE, C3(166, 130, 80), C3(150, 112, 64)), stt = B.tile(P_LOGTOP, C3(176, 138, 82), C3(150, 112, 64), C3(166, 130, 80));
    B.block("Stripped Oak Log", 2, 1, 0, -1, true, false, stt, st, stt, 0, SH_FULL, 0, 0, 1);
    k.stairOak = B.block("Oak Stairs", 2, 1, 0, -1, true, false, pl, pl, pl, F_FACING, SH_STAIR, 0, 0, 1);
    k.slabOak = B.block("Oak Slab", 2, 1, 0, -1, true, false, pl, pl, pl, 0, SH_SLAB, 0, 0, 1);
    k.fenceOak = B.block("Oak Fence", 2, 1, 0, -1, true, false, pl, pl, pl, 0, SH_FENCE, 0, 0, 1);
    X.stairOf[PLANKS] = k.stairOak; X.slabOf[PLANKS] = k.slabOak;
  }
  for (const W& w : ws) {
    std::string n = w.n; int pl = B.tile(P_PLANKS, w.plank), sd = B.tile(P_LOGSIDE, w.bark, shade(w.bark, 30)), tp = B.tile(P_LOGTOP, w.ring, shade(w.ring, -30), w.bark);
    int ssd = B.tile(P_LOGSIDE, shade(w.ring, 10), shade(w.ring, -10)), stp = B.tile(P_LOGTOP, shade(w.ring, 20), shade(w.ring, -20), shade(w.ring, 5));
    B.block(n + (w.nether ? " Stem" : " Log"), 2, 1, 0, -1, true, false, tp, sd, tp, 0, SH_FULL, 0, 0, 1);
    B.block("Stripped " + n + (w.nether ? " Stem" : " Log"), 2, 1, 0, -1, true, false, stp, ssd, stp, 0, SH_FULL, 0, 0, 1);
    int planks = B.block(n + " Planks", 2, 1, 0, -1, true, false, pl, pl, pl, 0, SH_FULL, 0, 0, 1);
    X.stairOf[planks] = B.block(n + " Stairs", 2, 1, 0, -1, true, false, pl, pl, pl, F_FACING, SH_STAIR, 0, 0, 1);
    X.slabOf[planks] = B.block(n + " Slab", 2, 1, 0, -1, true, false, pl, pl, pl, 0, SH_SLAB, 0, 0, 1);
    B.block(n + " Fence", 2, 1, 0, -1, true, false, pl, pl, pl, 0, SH_FENCE, 0, 0, 1);
    if (!w.nether) { int lt = B.tile(P_LEAVES, w.leaf); B.block(n + " Leaves", .2f, -1, 0, -2, true, false, lt, lt, lt, 0, SH_FULL, 0, 0, 6); }
  }
}

// ------------------------------------------------------------------------------------------------ stone, bricks, glass and the 16-colour sets
inline void cStone(Ctx& X) {
  Builder& B = X.B; Known& k = X.k;
  family(X, "", binfo(COBBLE).top, binfo(COBBLE).side, binfo(COBBLE).bot, 2, 1, 0, true, true, true, COBBLE); k.stairCobble = X.stairOf[COBBLE]; k.slabCobble = X.slabOf[COBBLE];
  family(X, "", binfo(STONE).top, binfo(STONE).side, binfo(STONE).bot, 1.5f, 1, 0, true, true, false, STONE); k.slabStone = X.slabOf[STONE];
  family(X, "", binfo(BRICKS).top, binfo(BRICKS).side, binfo(BRICKS).bot, 2, 1, 0, true, true, true, BRICKS);
  family(X, "", binfo(SANDSTONE).top, binfo(SANDSTONE).side, binfo(SANDSTONE).bot, .8f, 1, 0, true, true, true, SANDSTONE);
  stoneFam(X, "Mossy Cobblestone", P_COBBLE, C3(104, 118, 100), C3(70, 110, 60), 2, true, 1, 1);
  stoneFam(X, "Stone Bricks", P_TILES, C3(122, 122, 124), C3(90, 90, 92), 1.5f);
  stoneFam(X, "Mossy Stone Bricks", P_TILES, C3(112, 124, 110), C3(70, 110, 60), 1.5f, true, 1, 1);
  cube(X, "Cracked Stone Bricks", 1.5f, 0, 1, B.tile(P_CRACKED, C3(120, 120, 122), C3(80, 80, 82)));
  cube(X, "Chiseled Stone Bricks", 1.5f, 0, 1, B.tile(P_CHISEL, C3(122, 122, 124), C3(70, 70, 74)));
  { int t = B.tile(P_SMOOTH, C3(150, 150, 152), C3(130, 130, 132)); int s = cube(X, "Smooth Stone", 2, 0, 1, t); X.slabOf[s] = cube(X, "Smooth Stone Slab", 2, 0, 1, t, 0, SH_SLAB); }
  stoneFam(X, "Granite", P_SPECKLE, C3(150, 100, 85), C3(180, 130, 110), 1.5f); stoneFam(X, "Polished Granite", P_SMOOTH, C3(160, 108, 92), C3(140, 92, 78), 1.5f, false);
  stoneFam(X, "Diorite", P_SPECKLE, C3(190, 190, 190), C3(230, 230, 230), 1.5f); stoneFam(X, "Polished Diorite", P_SMOOTH, C3(200, 200, 200), C3(180, 180, 182), 1.5f, false);
  stoneFam(X, "Andesite", P_SPECKLE, C3(136, 136, 136), C3(110, 112, 110), 1.5f); stoneFam(X, "Polished Andesite", P_SMOOTH, C3(142, 144, 142), C3(120, 122, 120), 1.5f, false);
  k.deepslate = stoneFam(X, "Deepslate", P_STONE, C3(80, 80, 86), C3(58, 58, 64), 3).base;
  stoneFam(X, "Cobbled Deepslate", P_COBBLE, C3(72, 72, 78), C3(40, 40, 46), 3.5f); stoneFam(X, "Polished Deepslate", P_SMOOTH, C3(76, 76, 82), C3(62, 62, 68), 3.5f);
  stoneFam(X, "Deepslate Bricks", P_TILES, C3(74, 74, 80), C3(44, 44, 50), 3.5f); stoneFam(X, "Deepslate Tiles", P_BRICKS, C3(66, 66, 72), C3(38, 38, 44), 3.5f, true, 1, 1);
  cube(X, "Chiseled Deepslate", 3.5f, 0, 1, B.tile(P_CHISEL, C3(74, 74, 80), C3(40, 40, 46)));
  stoneFam(X, "Smooth Sandstone", P_SMOOTH, C3(222, 208, 160), C3(205, 190, 140), .8f); stoneFam(X, "Cut Sandstone", P_TILES, C3(220, 205, 156), C3(190, 175, 128), .8f, false);
  cube(X, "Chiseled Sandstone", .8f, 0, 1, B.tile(P_CHISEL, C3(220, 205, 156), C3(160, 140, 100)));
  k.sandRed = cube(X, "Red Sand", .5f, 2, 0, B.tile(P_SPECKLE, C3(190, 100, 40), C3(210, 120, 56)), F_FALL, SH_FULL, 0, 2);
  stoneFam(X, "Red Sandstone", P_STRIPES, C3(186, 98, 36), C3(160, 80, 30), .8f); stoneFam(X, "Smooth Red Sandstone", P_SMOOTH, C3(190, 102, 40), C3(170, 90, 34), 2, false);
  stoneFam(X, "Nether Bricks", P_BRICKS, C3(50, 24, 28), C3(30, 12, 16), 2, true, 1, 2); stoneFam(X, "Red Nether Bricks", P_BRICKS, C3(110, 20, 24), C3(70, 10, 14), 2, true, 1, 2);
  cube(X, "Chiseled Nether Bricks", 2, 0, 1, B.tile(P_CHISEL, C3(50, 24, 28), C3(120, 40, 40)));
  cube(X, "Nether Brick Fence", 2, 0, 1, B.tile(P_BRICKS, C3(50, 24, 28), C3(30, 12, 16), 0, 0, 2), 0, SH_FENCE);
  { int t = B.tile(P_SMOOTH, C3(236, 230, 224), C3(220, 214, 206)); int q = cube(X, "Block of Quartz", .8f, 0, 1, t);
    X.stairOf[q] = B.block("Quartz Stairs", .8f, 0, 1, -1, true, false, t, t, t, F_FACING, SH_STAIR); X.slabOf[q] = cube(X, "Quartz Slab", .8f, 0, 1, t, 0, SH_SLAB);
    B.block("Quartz Pillar", .8f, 0, 1, -1, true, false, B.tile(P_PILLAR, C3(236, 230, 224), C3(210, 204, 196)), B.tile(P_FLUTE, C3(236, 230, 224), C3(212, 206, 198)), B.tile(P_PILLAR, C3(236, 230, 224), C3(210, 204, 196)));
    cube(X, "Chiseled Quartz Block", .8f, 0, 1, B.tile(P_CHISEL, C3(236, 230, 224), C3(200, 194, 186))); cube(X, "Quartz Bricks", .8f, 0, 1, B.tile(P_TILES, C3(234, 228, 222), C3(200, 194, 186))); }
  stoneFam(X, "Prismarine", P_PRISM, C3(90, 160, 150), C3(70, 130, 130), 1.5f); stoneFam(X, "Prismarine Bricks", P_TILES, C3(96, 170, 160), C3(66, 130, 124), 1.5f, false);
  cube(X, "Dark Prismarine", 1.5f, 0, 1, B.tile(P_PRISM, C3(40, 70, 70), C3(30, 56, 58)));
  k.seaLantern = cube(X, "Sea Lantern", .3f, -1, 0, B.tile(P_LAMP, C3(180, 215, 205), C3(120, 190, 190)), 0, SH_FULL, 15, 3);
  stoneFam(X, "Purpur Block", P_SMOOTH, C3(170, 120, 170), C3(150, 100, 150), 1.5f, false); k.purpur = B.R.byKey["purpur_block"];
  B.block("Purpur Pillar", 1.5f, 0, 1, -1, true, false, B.tile(P_PILLAR, C3(170, 120, 170), C3(140, 90, 140)), B.tile(P_FLUTE, C3(170, 120, 170), C3(146, 98, 146)), B.tile(P_PILLAR, C3(170, 120, 170), C3(140, 90, 140)));
  k.endBrick = stoneFam(X, "End Stone Bricks", P_TILES, C3(222, 224, 160), C3(186, 188, 130), 3).base;
  stoneFam(X, "Blackstone", P_SPECKLE, C3(44, 40, 48), C3(30, 28, 34), 1.5f); stoneFam(X, "Polished Blackstone", P_SMOOTH, C3(54, 50, 58), C3(38, 36, 42), 2);
  stoneFam(X, "Polished Blackstone Bricks", P_TILES, C3(52, 48, 56), C3(30, 28, 34), 1.5f); cube(X, "Gilded Blackstone", 1.5f, 0, 1, B.tile(P_CHISEL, C3(54, 50, 58), C3(200, 170, 60)));
  { int t = B.tile(P_BASALT, C3(70, 70, 76), C3(50, 50, 56)), ts = B.tile(P_BASALT, C3(64, 64, 70), C3(44, 44, 50), 0, 0, 1);
    B.block("Basalt", 1.25f, 0, 1, -1, true, false, t, ts, t); cube(X, "Polished Basalt", 1.25f, 0, 1, B.tile(P_SMOOTH, C3(80, 80, 86), C3(66, 66, 72))); cube(X, "Smooth Basalt", 1.25f, 0, 1, B.tile(P_SMOOTH, C3(48, 48, 52), C3(40, 40, 44))); }
  stoneFam(X, "Calcite", P_SPECKLE, C3(224, 224, 218), C3(200, 200, 196), .75f, false); stoneFam(X, "Tuff", P_STONE, C3(108, 109, 100), C3(88, 90, 82), 1.5f);
  cube(X, "Dripstone Block", 1.5f, 0, 1, B.tile(P_DRIPS, C3(130, 104, 90), C3(100, 80, 68))); cube(X, "Block of Amethyst", 1.5f, 0, 1, B.tile(P_CRYSTAL, C3(150, 100, 200), C3(190, 150, 240)), 0, SH_FULL, 0, 3);
  cube(X, "Sculk", .6f, -1, 0, B.tile(P_RUNES, C3(12, 40, 46), C3(60, 200, 190)), 0, SH_FULL, 0, 1, -2);
}
inline void cColors(Ctx& X) {
  Builder& B = X.B; Known& k = X.k; const Dye* D = dyes(); int glassT[16];
  for (int i = 0; i < 16; i++) cube(X, std::string(D[i].name) + " Wool", .8f, -1, 0, B.tile(P_WOOL, D[i].c), 0, SH_FULL, 0, 5);
  for (int i = 0; i < 16; i++) cube(X, std::string(D[i].name) + " Carpet", .1f, -1, 0, B.tile(P_WOOL, D[i].c), F_SUPPORT | F_PARTIAL, SH_CARPET, 0, 5, -1, false, true);
  for (int i = 0; i < 16; i++) cube(X, std::string(D[i].name) + " Concrete", 1.8f, 0, 1, B.tile(P_CONCRETE, D[i].c));
  for (int i = 0; i < 16; i++) cube(X, std::string(D[i].name) + " Concrete Powder", .5f, 2, 0, B.tile(P_POWDER, D[i].c), F_FALL, SH_FULL, 0, 2);
  for (int i = 0; i < 16; i++) cube(X, std::string(D[i].name) + " Terracotta", 1.25f, 0, 1, B.tile(P_TERRA, D[i].c));
  k.terracotta = cube(X, "Terracotta", 1.25f, 0, 1, B.tile(P_TERRA, C3(152, 94, 68)));
  for (int i = 0; i < 16; i++) cube(X, std::string(D[i].name) + " Glazed Terracotta", 1.4f, 0, 1, B.tile(P_GLAZED, D[i].c, shade(D[i].c, -60), rgba(240, 240, 240), 0, (uint8_t)i));
  for (int i = 0; i < 16; i++) { glassT[i] = B.tile(P_GLASS, D[i].c, 0, 0, 0, 1); cube(X, std::string(D[i].name) + " Stained Glass", .3f, -1, 0, glassT[i], 0, SH_FULL, 0, 3, -2, true, true); }
  { int t = B.tile(P_GLASS, rgba(200, 235, 245), 0, 0, 0, 0); k.glassPane = cube(X, "Glass Pane", .3f, -1, 0, t, F_PARTIAL, SH_PANE, 0, 3, -2, false, true); }
  for (int i = 0; i < 16; i++) cube(X, std::string(D[i].name) + " Stained Glass Pane", .3f, -1, 0, glassT[i], F_PARTIAL, SH_PANE, 0, 3, -2, false, true);
  cube(X, "Tinted Glass", .3f, -1, 0, B.tile(P_GLASS, rgba(90, 170, 215), 0, 0, 0, 2), 0, SH_FULL, 0, 3, -2, true, true);
}

// ------------------------------------------------------------------------------------------------ ores, storage, natural blocks, lights
inline void cOres(Ctx& X) {
  Builder& B = X.B; Known& k = X.k;
  auto ore = [&](const std::string& n, Px oc, int drop, int req, float hard, bool deep, bool nether = false) -> int {
    Px base = deep ? C3(78, 78, 84) : nether ? C3(110, 50, 54) : C3(125, 125, 125);
    return cube(X, n, hard, 0, req, B.tile(P_ORE, oc, base, 0, 0, nether ? 2 : deep ? 1 : 0), 0, SH_FULL, 0, 0, drop);
  };
  k.copperOre = ore("Copper Ore", C3(210, 130, 90), k.iRawCopper, 2, 3, false); k.lapisOre = ore("Lapis Ore", C3(40, 70, 190), k.iLapis, 2, 3, false); k.redstoneOre = ore("Redstone Ore", C3(210, 20, 20), k.iRedstone, 3, 3, false);
  ore("Deepslate Coal Ore", C3(30, 30, 32), I_COAL, 1, 4.5f, true); ore("Deepslate Iron Ore", C3(214, 175, 140), k.iRawIron, 2, 4.5f, true); ore("Deepslate Gold Ore", C3(250, 214, 60), k.iRawGold, 3, 4.5f, true);
  ore("Deepslate Copper Ore", C3(210, 130, 90), k.iRawCopper, 2, 4.5f, true); ore("Deepslate Lapis Ore", C3(40, 70, 190), k.iLapis, 2, 4.5f, true); ore("Deepslate Redstone Ore", C3(210, 20, 20), k.iRedstone, 3, 4.5f, true);
  ore("Deepslate Diamond Ore", C3(80, 230, 230), I_DIAMOND, 3, 4.5f, true); ore("Deepslate Emerald Ore", C3(40, 205, 105), I_EMERALD, 3, 4.5f, true);
  ore("Nether Gold Ore", C3(250, 214, 60), I_GOLD, 1, 3, false, true); k.quartzOre = ore("Nether Quartz Ore", C3(236, 230, 224), k.iQuartz, 1, 3, false, true);
  { int t = B.tile(P_SPECKLE, C3(100, 64, 56), C3(140, 100, 80), 0, 0, 3), ts = B.tile(P_ORE, C3(140, 100, 90), C3(90, 60, 54), 0, 0, 3); k.ancientDebris = B.block("Ancient Debris", 30, 0, 4, k.iNetheriteScrap, true, false, t, ts, t); }
  auto store = [&](const std::string& n, Px c, float hard, int req, uint8_t pat = P_SMOOTH) { return cube(X, n, hard, 0, req, B.tile(pat, c, shade(c, -30), shade(c, 40))); };
  store("Block of Iron", C3(216, 216, 220), 5, 3); store("Block of Gold", C3(250, 214, 60), 3, 3); store("Block of Diamond", C3(90, 230, 230), 5, 4, P_DIAMONDS); store("Block of Emerald", C3(40, 205, 105), 5, 4, P_DIAMONDS);
  store("Block of Coal", C3(24, 24, 28), 5, 1); store("Block of Lapis Lazuli", C3(36, 62, 170), 3, 2); k.rsblock = store("Block of Redstone", C3(190, 20, 20), 5, 1); k.copperBlock = store("Block of Copper", C3(200, 110, 76), 3, 2);
  store("Block of Netherite", C3(60, 52, 60), 50, 5); store("Block of Raw Iron", C3(190, 150, 120), 5, 3, P_SPECKLE); store("Block of Raw Gold", C3(225, 190, 60), 5, 3, P_SPECKLE); store("Block of Raw Copper", C3(180, 100, 70), 5, 2, P_SPECKLE);
  { int t = B.tile(P_STRIPES, C3(200, 170, 40), C3(160, 120, 30), C3(70, 50, 20)), ts = B.tile(P_STRIPES, C3(200, 170, 40), C3(160, 120, 30), C3(70, 50, 20), 0, 1); k.hay = B.block("Hay Bale", .5f, -1, 0, -1, true, false, t, ts, t, 0, SH_FULL, 0, 0, 5); }
  { int t = B.tile(P_PILLAR, C3(230, 226, 210), C3(200, 196, 180)), ts = B.tile(P_STRIPES, C3(230, 226, 210), C3(200, 196, 180), C3(150, 146, 130), 0, 2); B.block("Bone Block", 2, 0, 1, -1, true, false, t, ts, t); }
}
inline void cNatural(Ctx& X) {
  Builder& B = X.B; Known& k = X.k;
  k.mud = cube(X, "Mud", .5f, 2, 0, B.tile(P_SPECKLE, C3(60, 50, 54), C3(76, 64, 66)), 0, SH_FULL, 0, 2);
  k.clay = cube(X, "Clay", .6f, 2, 0, B.tile(P_SMOOTH, C3(160, 165, 178), C3(146, 152, 166)), 0, SH_FULL, 0, 2);
  { int top = B.tile(P_GRASSY, C3(90, 60, 30), C3(70, 100, 40)), side = B.tile(P_GRASSY, C3(121, 85, 58), C3(80, 52, 30), 0, 0, 1); k.podzol = B.block("Podzol", .5f, 2, 0, -1, true, false, top, side, binfo(DIRT).bot, F_SOIL, SH_FULL, 0, 0, 2); }
  cube(X, "Coarse Dirt", .5f, 2, 0, B.tile(P_SPECKLE, C3(112, 80, 56), C3(140, 106, 76)), F_SOIL, SH_FULL, 0, 2); cube(X, "Rooted Dirt", .5f, 2, 0, B.tile(P_SPECKLE, C3(130, 92, 62), C3(100, 130, 70)), F_SOIL, SH_FULL, 0, 2);
  { int top = B.tile(P_GRASSY, C3(110, 90, 110), C3(150, 120, 150)), side = B.tile(P_GRASSY, C3(121, 85, 58), C3(130, 100, 130), 0, 0, 1); B.block("Mycelium", .6f, 2, 0, DIRT, true, false, top, side, binfo(DIRT).bot, F_SOIL, SH_FULL, 0, 0, 2); }
  k.moss = cube(X, "Moss Block", .1f, -1, 0, B.tile(P_MOSS, C3(80, 120, 40), C3(50, 90, 30)), F_SOIL, SH_FULL, 0, 6);
  cube(X, "Moss Carpet", .1f, -1, 0, B.tile(P_MOSS, C3(80, 120, 40), C3(50, 90, 30)), F_SUPPORT | F_PARTIAL, SH_CARPET, 0, 6, -1, false, true);
  cube(X, "Glow Lichen", .2f, -1, 0, B.tile(P_PLANT, C3(120, 170, 80), C3(70, 120, 50), 0, 0, 4), F_PARTIAL | F_SUPPORT, SH_CROSS, 7, 6, -2, false, true);
  cube(X, "Amethyst Cluster", 1.5f, 0, 1, B.tile(P_CRYSTAL, C3(170, 120, 230), C3(210, 170, 255)), F_PARTIAL | F_SUPPORT, SH_SMALL, 5, 3, -1, false, true);
  cube(X, "Pointed Dripstone", 1.5f, 0, 1, B.tile(P_DRIPS, C3(150, 120, 100), C3(110, 86, 70), 0, 0, 1), F_PARTIAL | F_SUPPORT, SH_SMALL, 0, 0, -1, false, true);
  cube(X, "Cobweb", 4, -1, 0, B.tile(P_PLANT, C3(235, 235, 235), C3(190, 190, 190), 0, 0, 5), F_PARTIAL, SH_CROSS, 0, 5, -2, false, true);
  cube(X, "Sponge", .6f, -1, 0, B.tile(P_SPECKLE, C3(196, 196, 70), C3(220, 220, 100), 0, 0, 4), 0, SH_FULL, 0, 5);
  { int top = B.tile(P_MOSS, C3(60, 140, 50), C3(40, 110, 40)), side = B.tile(P_STRIPES, C3(60, 140, 50), C3(40, 100, 40), C3(20, 70, 20), 0, 3); k.cactus = B.block("Cactus", .4f, -1, 0, -1, true, false, top, side, top, 0, SH_SMALL, 0, 0, 6); }
  k.sugarcane = cube(X, "Sugar Cane", 0, -1, 0, B.tile(P_PLANT, C3(130, 190, 80), C3(90, 150, 50), 0, 0, 6), F_PARTIAL | F_PLANT, SH_CROSS, 0, 6, -1, false, true);
  k.lily = cube(X, "Lily Pad", 0, -1, 0, B.tile(P_PLANT, C3(60, 130, 50), C3(40, 100, 40), 0, 0, 7), F_PARTIAL, SH_CARPET, 0, 6, -1, false, true);
  k.vine = cube(X, "Vines", .2f, -1, 0, B.tile(P_PLANT, C3(60, 130, 50), C3(40, 100, 40), 0, 0, 8), F_PARTIAL, SH_CROSS, 0, 6, -2, false, true);
  auto plant = [&](const char* n, Px a, Px b, uint8_t arg) { cube(X, n, 0, -1, 0, B.tile(P_FLOWER, a, b, 0, 0, arg), F_PLANT | F_PARTIAL, SH_CROSS, 0, 6, -1, false, true); };
  plant("Dandelion", C3(250, 220, 40), C3(60, 130, 40), 0); plant("Poppy", C3(210, 30, 30), C3(60, 130, 40), 1); plant("Blue Orchid", C3(40, 170, 220), C3(60, 130, 40), 2); plant("Allium", C3(190, 110, 220), C3(60, 130, 40), 3);
  plant("Azure Bluet", C3(235, 240, 240), C3(60, 130, 40), 4); plant("Red Tulip", C3(220, 50, 40), C3(60, 130, 40), 5); plant("Orange Tulip", C3(240, 140, 40), C3(60, 130, 40), 5); plant("White Tulip", C3(240, 240, 240), C3(60, 130, 40), 5);
  plant("Pink Tulip", C3(240, 150, 190), C3(60, 130, 40), 5); plant("Oxeye Daisy", C3(240, 240, 235), C3(240, 200, 40), 6); plant("Cornflower", C3(70, 100, 230), C3(60, 130, 40), 4); plant("Lily of the Valley", C3(250, 250, 250), C3(60, 130, 40), 7);
  cube(X, "Tall Grass", 0, -1, 0, B.tile(P_PLANT, C3(90, 160, 60), C3(60, 120, 40), 0, 0, 2), F_PLANT | F_PARTIAL, SH_CROSS, 0, 6, -2, false, true);
  cube(X, "Fern", 0, -1, 0, B.tile(P_PLANT, C3(70, 130, 60), C3(40, 100, 40), 0, 0, 3), F_PLANT | F_PARTIAL, SH_CROSS, 0, 6, -2, false, true);
  cube(X, "Dead Bush", 0, -1, 0, B.tile(P_PLANT, C3(130, 90, 50), C3(100, 70, 40), 0, 0, 9), F_PLANT | F_PARTIAL, SH_CROSS, 0, 6, I_STICK, false, true);
  cube(X, "Brown Mushroom", 0, -1, 0, B.tile(P_FLOWER, C3(170, 130, 100), C3(120, 90, 70), 0, 0, 8), F_SUPPORT | F_PARTIAL, SH_CROSS, 1, 6, -1, false, true);
  cube(X, "Red Mushroom", 0, -1, 0, B.tile(P_FLOWER, C3(210, 40, 40), C3(235, 235, 220), 0, 0, 8), F_SUPPORT | F_PARTIAL, SH_CROSS, 0, 6, -1, false, true);
  cube(X, "Mushroom Stem", .2f, 1, 0, B.tile(P_SPECKLE, C3(200, 190, 170), C3(220, 210, 190), 0, 0, 6), 0, SH_FULL, 0, 6);
  cube(X, "Red Mushroom Block", .2f, 1, 0, B.tile(P_SPECKLE, C3(180, 50, 40), C3(210, 80, 60), 0, 0, 6), 0, SH_FULL, 0, 6); cube(X, "Brown Mushroom Block", .2f, 1, 0, B.tile(P_SPECKLE, C3(150, 110, 80), C3(180, 140, 100), 0, 0, 6), 0, SH_FULL, 0, 6);
  { int top = B.tile(P_STRIPES, C3(220, 130, 30), C3(190, 100, 20), C3(120, 70, 20), 0, 4), side = B.tile(P_STRIPES, C3(225, 135, 30), C3(190, 100, 20), C3(120, 70, 20), 0, 5);
    k.pumpkin = B.block("Pumpkin", 1, 1, 0, -1, true, false, top, side, top, 0, SH_FULL, 0, 0, 1);
    B.block("Carved Pumpkin", 1, 1, 0, -1, true, false, top, B.tile(P_STRIPES, C3(225, 135, 30), C3(190, 100, 20), C3(30, 20, 10), 0, 6), top, F_FACING, SH_FULL, 0, 0, 1);
    B.block("Jack o'Lantern", 1, 1, 0, -1, true, false, top, B.tile(P_STRIPES, C3(255, 190, 60), C3(230, 150, 30), C3(255, 240, 150), 0, 6), top, F_FACING, SH_FULL, 15, 0, 1);
    int mt = B.tile(P_STRIPES, C3(150, 190, 60), C3(80, 140, 40), C3(40, 90, 30), 0, 4), ms = B.tile(P_STRIPES, C3(150, 190, 60), C3(90, 150, 40), C3(40, 90, 30), 0, 5);
    k.melon = B.block("Melon", 1, 1, 0, k.iMelonSlice, true, false, mt, ms, mt, 0, SH_FULL, 0, 0, 1); }
  k.snowLayer = cube(X, "Snow Layer", .1f, 2, 0, B.tile(P_SNOWDRIFT, C3(244, 248, 255), C3(220, 232, 245)), F_SUPPORT | F_PARTIAL, SH_CARPET, 0, 7, -2, false, true);
}
inline void cLights(Ctx& X) {
  Builder& B = X.B; Known& k = X.k; const uint16_t FP = F_SUPPORT | F_PARTIAL;
  k.lantern = cube(X, "Lantern", 3.5f, 0, 0, B.tile(P_LANTERN, C3(250, 190, 90), C3(50, 50, 56)), F_PARTIAL, SH_SMALL, 15, 4, -1, false, true);
  cube(X, "Soul Lantern", 3.5f, 0, 0, B.tile(P_LANTERN, C3(100, 220, 230), C3(50, 50, 56)), F_PARTIAL, SH_SMALL, 10, 4, -1, false, true);
  k.torchSoul = cube(X, "Soul Torch", .05f, -1, 0, B.tile(P_TORCH, C3(90, 220, 230), C3(70, 40, 20), 0, 0, 2), FP, SH_TORCH, 10, 1, -1, false, true);
  cube(X, "Shroomlight", 1, -1, 0, B.tile(P_LAMP, C3(250, 160, 80), C3(220, 100, 60)), 0, SH_FULL, 15, 6);
  k.campfire = cube(X, "Campfire", 2, 1, 0, B.tile(P_NOTE, C3(240, 220, 150), C3(80, 60, 40), 0, 0, 4), F_PARTIAL, SH_CARPET, 15, 1, -1, false, true);
  cube(X, "Froglight", .3f, -1, 0, B.tile(P_LAMP, C3(240, 235, 200), C3(210, 200, 150)), 0, SH_FULL, 15, 3);
  k.soulSoil = cube(X, "Soul Soil", .5f, 2, 0, B.tile(P_SPECKLE, C3(80, 62, 52), C3(100, 80, 66), 0, 0, 2), F_SOIL, SH_FULL, 0, 2);
  k.magma = cube(X, "Magma Block", .5f, 0, 1, B.tile(P_CRACKED, C3(120, 30, 10), C3(255, 140, 30), 0, 0, 1), 0, SH_FULL, 3, 3);
  cube(X, "Nether Wart Block", 1, -1, 0, B.tile(P_WART, C3(150, 20, 30), C3(110, 10, 20)), 0, SH_FULL, 0, 5); cube(X, "Warped Wart Block", 1, -1, 0, B.tile(P_WART, C3(20, 130, 130), C3(10, 100, 110)), 0, SH_FULL, 0, 5);
  { int top = B.tile(P_GRASSY, C3(150, 40, 50), C3(110, 20, 30)), side = B.tile(P_GRASSY, C3(110, 50, 54), C3(150, 40, 50), 0, 0, 1); B.block("Crimson Nylium", .4f, 0, 1, NETHERRACK, true, false, top, side, binfo(NETHERRACK).bot, F_SOIL); }
  { int top = B.tile(P_GRASSY, C3(20, 130, 120), C3(10, 90, 90)), side = B.tile(P_GRASSY, C3(110, 50, 54), C3(20, 130, 120), 0, 0, 1); B.block("Warped Nylium", .4f, 0, 1, NETHERRACK, true, false, top, side, binfo(NETHERRACK).bot, F_SOIL); }
  k.cryingObs = cube(X, "Crying Obsidian", 50, 0, 4, B.tile(P_CRACKED, C3(40, 10, 70), C3(170, 60, 230), 0, 0, 2), 0, SH_FULL, 10);
  cube(X, "Crimson Roots", 0, -1, 0, B.tile(P_PLANT, C3(160, 30, 40), C3(120, 20, 30), 0, 0, 11), F_PLANT | F_PARTIAL, SH_CROSS, 0, 6, -2, false, true);
  cube(X, "Warped Roots", 0, -1, 0, B.tile(P_PLANT, C3(30, 160, 150), C3(20, 120, 110), 0, 0, 11), F_PLANT | F_PARTIAL, SH_CROSS, 0, 6, -2, false, true);
  k.endRod = cube(X, "End Rod", .1f, -1, 0, B.tile(P_LAMP, C3(240, 230, 240), C3(200, 150, 220), 0, 0, 1), F_PARTIAL, SH_TORCH, 14, 4, -1, false, true);
  cube(X, "Chorus Plant", .4f, 1, 0, B.tile(P_STRIPES, C3(150, 100, 150), C3(110, 70, 120), C3(70, 40, 80), 0, 7), 0, SH_FULL, 0, 6);
  cube(X, "Chorus Flower", .4f, 1, 0, B.tile(P_STRIPES, C3(210, 170, 230), C3(150, 100, 170), C3(100, 60, 120), 0, 7), F_PARTIAL, SH_SMALL, 0, 6, -1, false, true);
  k.ironBars = cube(X, "Iron Bars", 5, 0, 1, B.tile(P_GLASS, C3(190, 190, 196), 0, 0, 0, 3), F_PARTIAL, SH_PANE, 0, 4, -1, false, true);
}
inline void buildContent(Reg& R) {
  R.tileBase = T_COUNT; Builder B{R}; Known& k = K(); k = Known();
  Ctx* X = new Ctx{B, k};
  cItems(*X); cWood(*X); cStone(*X); cColors(*X); cOres(*X); cNatural(*X); cLights(*X);
  for (auto& kv : X->stairOf) R.stairOf[kv.first] = kv.second; for (auto& kv : X->slabOf) R.slabOf[kv.first] = kv.second; for (auto& kv : X->wallOf) R.wallOf[kv.first] = kv.second;
  { BInfo& b = R.blocks[k.rsblock - NB0]; b.flags |= F_RS; b.aux = RS_BLOCK; }
  auto id = [&](const std::string& key) { auto it = R.byKey.find(key); return it == R.byKey.end() ? 0 : it->second; };
  for (size_t i = 0; i < R.blocks.size(); i++) {  // fuels: every wooden block
    const std::string& n = R.bkeys[i]; int bid = NB0 + (int)i;
    bool wood = (n.find("planks") != std::string::npos || n.find("_log") != std::string::npos || n.find("_stem") != std::string::npos) && n.find("wart") == std::string::npos;
    if (wood) R.fuel[bid] = n.find("planks") != std::string::npos ? 7.5f : 15; else if (n.find("_wool") != std::string::npos) R.fuel[bid] = 5;
  }
  R.fuel[k.iBlazeRod] = 120; R.fuel[id("block_of_coal")] = 800;
  auto sm = [&](int in, int out) { if (in > 0 && out > 0) R.smelt[in] = out; };
  sm(k.copperOre, k.iCopper); sm(id("deepslate_iron_ore"), I_IRON); sm(id("deepslate_gold_ore"), I_GOLD); sm(id("deepslate_copper_ore"), k.iCopper); sm(k.iRawIron, I_IRON); sm(k.iRawGold, I_GOLD); sm(k.iRawCopper, k.iCopper);
  sm(id("nether_gold_ore"), I_GOLD); sm(k.quartzOre, k.iQuartz); sm(k.ancientDebris, k.iNetheriteScrap); sm(k.lapisOre, k.iLapis); sm(k.redstoneOre, k.iRedstone); sm(id("deepslate_coal_ore"), I_COAL);
  sm(id("deepslate_diamond_ore"), I_DIAMOND); sm(id("deepslate_emerald_ore"), I_EMERALD); sm(k.iClay, k.iBrick); sm(k.clay, k.terracotta); sm(NETHERRACK, k.iNetherBrick); sm(id("cobbled_deepslate"), k.deepslate);
  sm(STONE, id("smooth_stone")); sm(SANDSTONE, id("smooth_sandstone")); sm(id("red_sandstone"), id("smooth_red_sandstone")); sm(k.iPotato, k.iBaked); sm(k.iCod, k.iCookedCod); sm(k.iSalmon, k.iCookedSalmon); sm(k.iMutton, k.iCookedMutton);
  sm(id("stone_bricks"), id("cracked_stone_bricks"));
  for (int i = 0; i < 16; i++) { std::string c = keyOf(dyes()[i].name); sm(id(c + "_terracotta"), id(c + "_glazed_terracotta")); }
  delete X;
}
}  // namespace vx
