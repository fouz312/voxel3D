// content_recipes.h - crafting recipes for the registry content (called from recipes() in game.h).
#pragma once
#include <algorithm>
#include <map>

namespace vx {
struct RB {
  std::vector<Rec>& R;
  void shaped(std::initializer_list<const char*> rows, const std::map<char, int>& keys, int out, int n = 1) {
    if (out <= 0) return;
    Rec r; r.out = out; r.n = n;
    for (auto row : rows) { r.w = std::max<int>(r.w, (int)std::strlen(row)); r.h++; }
    int y = 0;
    for (auto row : rows) { for (int x = 0; row[x]; x++) { char c = row[x]; if (c == ' ') continue; auto it = keys.find(c); if (it == keys.end() || it->second <= 0) return; r.cell[y * r.w + x] = it->second; } y++; }
    R.push_back(r);
  }
  void less(std::initializer_list<int> in, int out, int n = 1) {
    if (out <= 0) return;
    Rec r; r.shapeless = true; r.out = out; r.n = n; int i = 0;
    for (int v : in) { if (v <= 0) return; r.cell[i++] = v; }
    if (i <= 2) { r.w = i; r.h = 1; } else if (i <= 4) { r.w = 2; r.h = 2; } else { r.w = 3; r.h = (i + 2) / 3; }
    R.push_back(r);
  }
};
inline int K_(const std::string& key) { return idOf(key); }

inline void contentRecipes(std::vector<Rec>& R) {
  RB b{R}; Known& k = K();
  // ---- wood: planks, fences (stairs / slabs come from the family tables below)
  { int pl = PLANKS; b.shaped({"PSP", "PSP"}, {{'P', pl}, {'S', I_STICK}}, k.fenceOak, 3); b.less({K_("stripped_oak_log")}, pl, 4); }
  for (const char* w : {"spruce", "birch", "jungle", "acacia", "dark_oak", "crimson", "warped"}) {
    std::string n = w; bool nether = n == "crimson" || n == "warped";
    int log = K_(n + (nether ? "_stem" : "_log")), slog = K_("stripped_" + n + (nether ? "_stem" : "_log")), pl = K_(n + "_planks");
    b.less({log}, pl, 4); b.less({slog}, pl, 4); b.shaped({"PSP", "PSP"}, {{'P', pl}, {'S', I_STICK}}, K_(n + "_fence"), 3);
  }
  // ---- stairs / slabs / walls for every family (sorted so the recipe book order is stable)
  { std::vector<int> bases; for (auto& kv : reg().stairOf) bases.push_back(kv.first); for (auto& kv : reg().slabOf) bases.push_back(kv.first); for (auto& kv : reg().wallOf) bases.push_back(kv.first);
    std::sort(bases.begin(), bases.end()); bases.erase(std::unique(bases.begin(), bases.end()), bases.end());
    for (int base : bases) {
      auto s = reg().stairOf.find(base); auto sl = reg().slabOf.find(base); auto w = reg().wallOf.find(base);
      if (s != reg().stairOf.end()) b.shaped({"B  ", "BB ", "BBB"}, {{'B', base}}, s->second, 4);
      if (sl != reg().slabOf.end()) b.shaped({"BBB"}, {{'B', base}}, sl->second, 6);
      if (w != reg().wallOf.end()) b.shaped({"BBB", "BBB"}, {{'B', base}}, w->second, 6);
    } }
  // ---- stone variants
  auto four = [&](int f, const std::string& to) { int t = K_(to); if (f > 0 && t > 0) b.shaped({"FF", "FF"}, {{'F', f}}, t, 4); };
  four(STONE, "stone_bricks"); four(SANDSTONE, "cut_sandstone"); four(SNOW, "snow_bricks");
  for (auto pr : std::vector<std::pair<const char*, const char*>>{{"granite", "polished_granite"}, {"diorite", "polished_diorite"}, {"andesite", "polished_andesite"}, {"cobbled_deepslate", "polished_deepslate"}, {"polished_deepslate", "deepslate_bricks"},
       {"deepslate_bricks", "deepslate_tiles"}, {"blackstone", "polished_blackstone"}, {"polished_blackstone", "polished_blackstone_bricks"}, {"basalt", "polished_basalt"}}) four(K_(pr.first), pr.second);
  b.less({K_("stone_bricks"), K_("vines")}, K_("mossy_stone_bricks")); b.less({COBBLE, K_("vines")}, K_("mossy_cobblestone"));
  b.shaped({"S", "S"}, {{'S', K_("stone_brick_slab")}}, K_("chiseled_stone_bricks"));
  b.shaped({"QQ", "QQ"}, {{'Q', k.iQuartz}}, K_("block_of_quartz")); b.shaped({"Q", "Q"}, {{'Q', K_("block_of_quartz")}}, K_("quartz_pillar"), 2); b.shaped({"QQ", "QQ"}, {{'Q', K_("block_of_quartz")}}, K_("quartz_bricks"), 4);
  b.shaped({"PP", "PP"}, {{'P', K_("prismarine_shard")}}, K_("prismarine")); b.shaped({"PPP", "PPP", "PPP"}, {{'P', K_("prismarine_shard")}}, K_("prismarine_bricks"));
  b.shaped({"PCP", "CCC", "PCP"}, {{'P', K_("prismarine_shard")}, {'C', k.iPrism}}, k.seaLantern);
  b.shaped({"BB", "BB"}, {{'B', k.iNetherBrick}}, K_("nether_bricks")); b.shaped({"BW", "WB"}, {{'B', k.iNetherBrick}, {'W', K_("nether_wart_block")}}, K_("red_nether_bricks"));
  b.shaped({"BWB", "BWB"}, {{'B', K_("nether_bricks")}, {'W', k.iNetherBrick}}, K_("nether_brick_fence"), 6);
  b.shaped({"CC", "CC"}, {{'C', k.iClay}}, k.clay); b.shaped({"BB", "BB"}, {{'B', k.iBrick}}, BRICKS); b.shaped({"BB", "BB"}, {{'B', k.iAmethyst}}, K_("block_of_amethyst"));
  // ---- colours
  for (int i = 0; i < 16; i++) {
    std::string cn = keyOf(dyes()[i].name); int dye = k.iDye[i];
    b.less({dye, K_("white_wool")}, K_(cn + "_wool")); b.shaped({"WW"}, {{'W', K_(cn + "_wool")}}, K_(cn + "_carpet"), 3);
    b.less({dye, SAND, SAND, SAND, SAND, GRAVEL, GRAVEL, GRAVEL, GRAVEL}, K_(cn + "_concrete_powder"), 8);
    b.shaped({"TTT", "TDT", "TTT"}, {{'T', k.terracotta}, {'D', dye}}, K_(cn + "_terracotta"), 8);
    b.shaped({"GGG", "GDG", "GGG"}, {{'G', GLASS}, {'D', dye}}, K_(cn + "_stained_glass"), 8);
    b.shaped({"GGG", "GGG"}, {{'G', K_(cn + "_stained_glass")}}, K_(cn + "_stained_glass_pane"), 16);
  }
  b.shaped({"WW", "WW"}, {{'W', I_STRING}}, K_("white_wool")); b.shaped({"GGG", "GGG"}, {{'G', GLASS}}, k.glassPane, 16);
  { std::map<std::string, std::string> flower = {{"dandelion", "yellow"}, {"poppy", "red"}, {"blue_orchid", "light_blue"}, {"allium", "magenta"}, {"azure_bluet", "light_gray"}, {"red_tulip", "red"}, {"orange_tulip", "orange"},
                                                   {"white_tulip", "light_gray"}, {"pink_tulip", "pink"}, {"oxeye_daisy", "light_gray"}, {"cornflower", "blue"}, {"lily_of_the_valley", "white"}};
    for (auto& f : flower) { int d = K_(f.second + "_dye"); if (d > 0) b.less({K_(f.first)}, d); }
    auto mixd = [&](const char* a2, const char* c2, const char* out) { b.less({K_(std::string(a2) + "_dye"), K_(std::string(c2) + "_dye")}, K_(std::string(out) + "_dye"), 2); };
    mixd("red", "yellow", "orange"); mixd("red", "white", "pink"); mixd("blue", "white", "light_blue"); mixd("green", "white", "lime"); mixd("black", "white", "gray"); mixd("gray", "white", "light_gray");
    mixd("blue", "green", "cyan"); mixd("blue", "red", "purple"); mixd("purple", "pink", "magenta");
    b.less({K_("ink_sac")}, K_("black_dye")); b.less({k.iLapis}, K_("blue_dye")); b.less({I_BONE}, k.iBonemeal, 3); b.less({k.iBonemeal}, K_("white_dye")); }
  // ---- storage blocks
  auto store = [&](int ingot, const char* block) { int bl = K_(block); if (ingot > 0 && bl > 0) { b.shaped({"III", "III", "III"}, {{'I', ingot}}, bl); b.less({bl}, ingot, 9); } };
  store(I_IRON, "block_of_iron"); store(I_GOLD, "block_of_gold"); store(I_DIAMOND, "block_of_diamond"); store(I_EMERALD, "block_of_emerald"); store(I_COAL, "block_of_coal"); store(k.iLapis, "block_of_lapis_lazuli");
  store(k.iRedstone, "block_of_redstone"); store(k.iCopper, "block_of_copper"); store(k.iNetherite, "block_of_netherite"); store(k.iRawIron, "block_of_raw_iron"); store(k.iRawGold, "block_of_raw_gold"); store(k.iRawCopper, "block_of_raw_copper");
  b.less({k.iWheat, k.iWheat, k.iWheat, k.iWheat, k.iWheat, k.iWheat, k.iWheat, k.iWheat, k.iWheat}, k.hay); b.less({k.hay}, k.iWheat, 9);
  b.shaped({"BBB", "BBB", "BBB"}, {{'B', I_BONE}}, K_("bone_block")); b.less({K_("bone_block")}, I_BONE, 9);
  b.less({k.iBlazeRod}, k.iBlaze, 2);
  b.less({k.iNetheriteScrap, k.iNetheriteScrap, k.iNetheriteScrap, k.iNetheriteScrap, I_GOLD, I_GOLD, I_GOLD, I_GOLD}, k.iNetherite);
  // ---- copper tools and armor
  { std::map<char, int> km = {{'M', k.iCopper}, {'S', I_STICK}};
    b.shaped({"MMM", " S ", " S "}, km, K_("copper_pickaxe")); b.shaped({"MM", "MS", " S"}, km, K_("copper_axe")); b.shaped({"M", "S", "S"}, km, K_("copper_shovel")); b.shaped({"M", "M", "S"}, km, K_("copper_sword")); b.shaped({"MM", " S", " S"}, km, K_("copper_hoe"));
    b.shaped({"MMM", "M M"}, km, K_("copper_helmet")); b.shaped({"M M", "MMM", "MMM"}, km, K_("copper_chestplate")); b.shaped({"MMM", "M M", "M M"}, km, K_("copper_leggings")); b.shaped({"M M", "M M"}, km, K_("copper_boots")); }
  // ---- misc
  b.less({TORCH, k.soulSoil}, K_("soul_torch"));
  b.shaped({"III", "ITI", "III"}, {{'I', K_("iron_nugget")}, {'T', TORCH}}, k.lantern); b.shaped({"III", "ITI", "III"}, {{'I', K_("iron_nugget")}, {'T', k.torchSoul}}, K_("soul_lantern"));
  b.less({I_IRON}, K_("iron_nugget"), 9); b.less({I_GOLD}, K_("gold_nugget"), 9); b.shaped({"III", "III", "III"}, {{'I', K_("iron_nugget")}}, I_IRON); b.shaped({"III", "III", "III"}, {{'I', K_("gold_nugget")}}, I_GOLD);
  b.shaped({"III", "III"}, {{'I', I_IRON}}, k.ironBars, 16);
  b.shaped({"WWW"}, {{'W', k.iWheat}}, k.iBread); b.less({k.iWheat, k.iSugar, k.iWheat}, k.iCookie, 2); b.less({k.pumpkin, k.iSugar, k.iEgg}, K_("pumpkin_pie"));
  b.shaped({"GGG", "GAG", "GGG"}, {{'G', I_GOLD}, {'A', I_APPLE}}, k.iGoldApple); b.shaped({"GGG", "GCG", "GGG"}, {{'G', K_("gold_nugget")}, {'C', k.iCarrot}}, k.iGoldCarrot);
  b.shaped({"S", "S", "S"}, {{'S', k.sugarcane}}, k.iPaper, 3); b.less({k.sugarcane}, k.iSugar); b.less({k.iPaper, k.iPaper, k.iPaper, I_LEATHER}, k.iBook);
  b.shaped({"MMM", "MMM", "MMM"}, {{'M', k.iMelonSlice}}, k.melon);
}
}  // namespace vx
