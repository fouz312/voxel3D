// content.h - the expandable content registry.
// Legacy blocks (ids 0..47) and legacy items (100..190) keep their numbers forever so old saves stay valid.
// Everything new is registered by name; ids are assigned in registration order starting at NB0 (blocks) / NI0 (items).
// Saves store a name palette (see saveio.h), so appending content never breaks a world. ONLY APPEND to the lists in content_data.h.
#pragma once
#include <cstdint>
#include <cstring>
#include <deque>
#include <string>
#include <unordered_map>
#include <vector>
#include "px.h"

namespace vx {
constexpr int NB0 = 256, NI0 = 1024, NI_MAX = 4096;

enum Shape : uint8_t { SH_FULL, SH_SLAB, SH_STAIR, SH_FENCE, SH_WALL, SH_PANE, SH_CROSS, SH_CARPET, SH_PLATE, SH_TORCH, SH_DUST, SH_TRAPDOOR, SH_SMALL, SH_REPEATER, SH_BED, SH_ANVIL };
enum BFlag : uint16_t {
  F_SUPPORT = 1,    // breaks if the block below is not solid
  F_PLANT = 2,      // needs soil below
  F_FALL = 4,       // sand-like: falls when unsupported
  F_STATION = 8,    // right-click opens a workstation (BInfo.aux = station id)
  F_PARTIAL = 16,   // not a full cube, walk-through, but can be aimed at
  F_RS = 32,        // redstone component (BInfo.aux = role)
  F_CROP = 64,
  F_FROST = 128,    // ice-cave material
  F_SOIL = 256,
  F_WATERLOG = 512,
  F_FACING = 1024,  // stores orientation in World meta
  F_CONTAINER = 2048
};
enum Station : uint8_t { ST_NONE, ST_TABLE, ST_FURNACE, ST_ANVIL, ST_BREW, ST_ENCHANT, ST_GRIND, ST_STONECUT, ST_LOOM, ST_SMITH, ST_BLAST, ST_SMOKER, ST_BARREL, ST_HOPPER, ST_DISPENSER, ST_CARTO, ST_FLETCH, ST_COMPOSTER };
enum RsRole : uint8_t { RS_NONE, RS_DUST, RS_TORCH, RS_REPEATER, RS_COMPARATOR, RS_PISTON, RS_STICKY, RS_OBSERVER, RS_DISPENSER, RS_DROPPER, RS_HOPPER, RS_BLOCK, RS_LAMP, RS_PLATE, RS_BUTTON, RS_LEVER, RS_TRAPDOOR, RS_GATE, RS_DOOR, RS_NOTE, RS_TNT, RS_DAYLIGHT, RS_TARGET };

// BInfo: first ten fields are the legacy layout; new fields have defaults so the legacy table still compiles unchanged.
struct BInfo {
  const char* name;
  float hard;
  int tool;  // preferred tool: 0 pickaxe, 1 axe, 2 shovel, -1 none
  int req;   // harvest level required
  int drop;  // -1 = itself, -2 = nothing, else item id
  bool solid, trans;
  int top, side, bot;
  uint8_t light = 0, shape = SH_FULL, aux = 0, sound = 0;  // sound: 0 stone 1 wood 2 dirt 3 glass 4 metal 5 cloth 6 plant 7 snow/ice
  uint16_t flags = 0;
};

enum Pat : uint8_t {
  P_SPECKLE, P_STONE, P_COBBLE, P_BRICKS, P_PLANKS, P_LOGSIDE, P_LOGTOP, P_ORE, P_WOOL, P_GLASS, P_CONCRETE, P_TERRA, P_GLAZED, P_SMOOTH, P_CHISEL,
  P_PILLAR, P_LEAVES, P_ICE, P_PLANT, P_CROP, P_MFRONT, P_MSIDE, P_MTOP, P_LAMP, P_TILES, P_STRIPES, P_RUNES, P_MOSS, P_CRYSTAL, P_DOTS, P_WAVE, P_WART,
  P_BARREL, P_BOOKS, P_DOOR, P_TRAP, P_FLUTE, P_CRACKED, P_GRASSY, P_DRIPS, P_BASALT, P_POWDER, P_FLOWER, P_STEM, P_SNOWDRIFT, P_ANVIL, P_PISTONF, P_PISTONT,
  P_OBSERVER, P_HOPPER, P_COMPARE, P_REPEAT, P_DUST, P_TORCH, P_CAKE, P_NOTE, P_TNT, P_LANTERN, P_DIAMONDS, P_PRISM, P_HONEY, P_FROSTRUNE
};
struct TileSpec { uint8_t pat = P_SPECKLE; Px a = 0, b = 0, c = 0; uint32_t seed = 1; uint8_t arg = 0; };

enum ItemKind : uint8_t { IK_MISC, IK_TOOL, IK_ARMOR, IK_FOOD, IK_POTION, IK_SEED, IK_BOOK, IK_DYE, IK_BUCKET };
enum Icon : uint8_t {
  IC_INGOT, IC_GEM, IC_DUST, IC_LUMP, IC_STICK, IC_PICK, IC_AXE, IC_SHOVEL, IC_SWORD, IC_HOE, IC_HELM, IC_CHEST, IC_LEGS, IC_BOOTS, IC_FOOD, IC_BOTTLE, IC_SEED,
  IC_BOOK, IC_DYE, IC_ROUND, IC_SLICE, IC_SHARD, IC_SHEARS, IC_COMPASS, IC_BOWL, IC_PAPER, IC_BRICK, IC_ROD, IC_BONE, IC_CROP, IC_SPEAR, IC_SIGIL
};
struct ItemDef {
  std::string name, key;
  uint8_t kind = IK_MISC, icon = IC_INGOT;
  int stack = 64, dur = 0, food = 0;
  int ttype = -1, tier = 0, dmg = 1;   // tools: ttype 0 pick 1 axe 2 shovel 3 sword 4 hoe 5 shears 6 spear
  int apiece = 0, amat = 0;            // armor
  int place = 0;                       // block placed when used on a block (seeds, dust, ...)
  Px c1 = 0, c2 = 0, c3 = 0;
  float sat = 0;
};
// Tool tiers 0..4 are the legacy wood/stone/iron/gold/diamond. 5.. are new.
struct TierDef { const char* name; float speed; int dur, level; float dmgBonus; Px color; };
inline const TierDef& tierDef(int t) {
  static const TierDef T[8] = {
      {"Wooden", 2, 59, 1, 0, rgba(168, 128, 74)}, {"Stone", 4, 131, 2, 0, rgba(135, 135, 138)}, {"Iron", 6, 250, 3, 0, rgba(220, 220, 226)}, {"Golden", 12, 32, 1, 0, rgba(250, 215, 60)},
      {"Diamond", 8, 1561, 4, 0, rgba(80, 230, 230)}, {"Copper", 5, 190, 2, 0, rgba(214, 120, 80)}, {"Netherite", 9, 2031, 5, 1, rgba(70, 60, 70)}, {"Frostium", 8.5f, 1200, 4, 1, rgba(150, 225, 255)}};
  return T[t < 0 ? 0 : t > 7 ? 7 : t];
}
struct ArmorMat { const char* name; int def[4]; int durMult; Px color; };
inline const ArmorMat& armorMatDef(int m) {
  static const ArmorMat A[8] = {{"Leather", {1, 3, 2, 1}, 5, rgba(160, 100, 60)}, {"Iron", {2, 6, 5, 2}, 15, rgba(220, 220, 226)}, {"Golden", {2, 5, 3, 1}, 7, rgba(250, 215, 60)},
                                {"Diamond", {3, 8, 6, 3}, 33, rgba(80, 230, 230)}, {"Copper", {2, 5, 4, 2}, 11, rgba(214, 120, 80)}, {"Netherite", {3, 8, 6, 3}, 37, rgba(70, 60, 70)},
                                {"Frostium", {3, 7, 6, 3}, 30, rgba(150, 225, 255)}, {"Chain", {1, 4, 3, 1}, 10, rgba(170, 170, 180)}};
  return A[m < 0 ? 0 : m > 7 ? 7 : m];
}

struct CropDef { int stages = 1; int blocks[8] = {0}; int seed = 0, harvest = 0, harvestMin = 1, harvestMax = 1, seedMin = 0, seedMax = 0; float rate = 1; };

struct Reg {
  std::vector<BInfo> blocks;                  // index = id - NB0
  std::deque<std::string> bnames;             // stable storage for BInfo::name
  std::vector<std::string> bkeys;             // snake_case stable keys
  std::vector<TileSpec> tiles;                // index = tile - T_COUNT
  std::vector<ItemDef> items;                 // index = id - NI0
  std::unordered_map<std::string, int> byKey; // key -> id (blocks and items share this map)
  std::vector<CropDef> crops;
  std::unordered_map<int, int> twin;          // state twins: closed<->open, off<->on (both directions)
  std::unordered_map<int, bool> altState;     // true for the second state
  std::unordered_map<int, int> stairOf, slabOf, wallOf;  // base block -> variant (stonecutter, crafting)
  std::unordered_map<int, int> smelt;         // registry smelting results (input id -> output id)
  std::unordered_map<int, float> fuel;        // registry fuels (id -> burn seconds)
  int tileBase = 0;
};

inline std::string keyOf(const std::string& n) {
  std::string k;
  for (char c : n) k += c == ' ' ? '_' : (char)((c >= 'A' && c <= 'Z') ? c + 32 : c);
  return k;
}
Reg& reg();
inline int regBlockCount() { return (int)reg().blocks.size(); }
inline int regItemCount() { return (int)reg().items.size(); }
inline int idOf(const std::string& key) { auto& m = reg().byKey; auto it = m.find(key); return it == m.end() ? -1 : it->second; }
inline bool isRegBlock(int id) { return id >= NB0 && id < NB0 + regBlockCount(); }
inline bool isRegItem(int id) { return id >= NI0 && id < NI0 + regItemCount(); }
inline const ItemDef* itemDef(int id) { return isRegItem(id) ? &reg().items[id - NI0] : nullptr; }
inline const std::string& blockKey(int id) { return reg().bkeys[id - NB0]; }
inline const std::string& itemKey(int id) { return reg().items[id - NI0].key; }
inline int twinOf(int b) { auto& m = reg().twin; auto it = m.find(b); return it == m.end() ? 0 : it->second; }
inline bool isAlt(int b) { auto& m = reg().altState; auto it = m.find(b); return it != m.end() && it->second; }

struct Builder {
  Reg& R;
  int tile(uint8_t pat, Px a, Px b = 0, Px c = 0, uint32_t seed = 0, uint8_t arg = 0) {
    TileSpec t; t.pat = pat; t.a = a; t.b = b; t.c = c; t.arg = arg;
    t.seed = seed ? seed : (uint32_t)(R.tiles.size() * 2654435761u + 17);
    R.tiles.push_back(t);
    return R.tileBase + (int)R.tiles.size() - 1;
  }
  int block(const std::string& name, float hard, int tool, int req, int drop, bool solid, bool trans, int top, int side, int bot, uint16_t flags = 0, uint8_t shape = SH_FULL, uint8_t light = 0, uint8_t aux = 0, uint8_t sound = 0) {
    R.bnames.push_back(name);
    BInfo b{R.bnames.back().c_str(), hard, tool, req, drop, solid, trans, top, side, bot};
    b.light = light; b.shape = shape; b.aux = aux; b.sound = sound; b.flags = flags;
    R.blocks.push_back(b);
    R.bkeys.push_back(keyOf(name));
    int id = NB0 + (int)R.blocks.size() - 1;
    R.byKey[R.bkeys.back()] = id;
    return id;
  }
  ItemDef& item(const std::string& name, uint8_t kind, uint8_t icon, Px c1, Px c2 = 0, Px c3 = 0) {
    ItemDef d; d.name = name; d.key = keyOf(name); d.kind = kind; d.icon = icon; d.c1 = c1; d.c2 = c2 ? c2 : shade(c1, -40); d.c3 = c3 ? c3 : shade(c1, 40);
    R.items.push_back(d);
    R.byKey[d.key] = NI0 + (int)R.items.size() - 1;
    return R.items.back();
  }
  int itemId() const { return NI0 + (int)R.items.size() - 1; }
};

struct Dye { const char* name; Px c; };
inline const Dye* dyes() {
  static const Dye D[16] = {{"White", rgba(236, 236, 236)}, {"Orange", rgba(240, 130, 30)}, {"Magenta", rgba(190, 70, 180)}, {"Light Blue", rgba(60, 175, 215)},
                            {"Yellow", rgba(250, 210, 50)}, {"Lime", rgba(110, 190, 30)}, {"Pink", rgba(240, 140, 170)}, {"Gray", rgba(70, 76, 80)},
                            {"Light Gray", rgba(150, 150, 145)}, {"Cyan", rgba(20, 135, 145)}, {"Purple", rgba(115, 50, 170)}, {"Blue", rgba(50, 60, 160)},
                            {"Brown", rgba(110, 70, 40)}, {"Green", rgba(80, 105, 30)}, {"Red", rgba(160, 45, 40)}, {"Black", rgba(25, 25, 30)}};
  return D;
}
// Ids that engine code needs directly (filled by buildContent). New stages add fields at the end.
struct Known {
  int stairOak = 0, slabOak = 0, fenceOak = 0, gateOak = 0, trapOak = 0, plateOak = 0, buttonOak = 0, stairCobble = 0, slabCobble = 0, slabStone = 0, sapOak = 0,
      glassPane = 0, terracotta = 0, sandRed = 0, mud = 0, clay = 0, podzol = 0, moss = 0, lantern = 0, seaLantern = 0, hay = 0, pumpkin = 0, melon = 0, sugarcane = 0, cactus = 0,
      bookshelf = 0, snowLayer = 0, copperOre = 0, copperBlock = 0, lapisOre = 0, redstoneOre = 0, quartzOre = 0, ancientDebris = 0, deepslate = 0, rsblock = 0, soulSoil = 0, magma = 0,
      cryingObs = 0, endBrick = 0, purpur = 0, endRod = 0, torchSoul = 0, campfire = 0, vine = 0, lily = 0, spawner = 0, ladder = 0, ironDoor = 0, ironBars = 0;
  int iCopper = 0, iRawIron = 0, iRawGold = 0, iRawCopper = 0, iLapis = 0, iRedstone = 0, iQuartz = 0, iNetheriteScrap = 0, iNetherite = 0, iAmethyst = 0, iBlaze = 0, iBlazeRod = 0, iSlime = 0,
      iSugar = 0, iPaper = 0, iBook = 0, iClay = 0, iBrick = 0, iNetherBrick = 0, iBonemeal = 0, iBread = 0, iWheat = 0, iCarrot = 0, iPotato = 0, iBaked = 0, iMelonSlice = 0, iDye[16] = {0},
      iCookie = 0, iCod = 0, iSalmon = 0, iCookedCod = 0, iCookedSalmon = 0, iMutton = 0, iCookedMutton = 0, iGoldApple = 0, iGoldCarrot = 0, iPrism = 0, iGhastTear = 0, iMagmaCream = 0, iEgg = 0;
};
inline Known& K() { (void)reg(); static Known k; return k; }  // touching K() builds the registry first, so ids are never read before they exist

void buildContent(Reg& R);  // defined in content_data.h
inline Reg& reg() { static Reg* r = nullptr; if (!r) { r = new Reg(); buildContent(*r); } return *r; }
inline const BInfo& rbinfo(int id) { return reg().blocks[id - NB0]; }
}  // namespace vx
