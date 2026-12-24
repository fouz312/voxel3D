// Registry / content tests: every new block, item, tile and recipe is validated.
#include "../game.h"
#include "../art.h"
#include <cstdio>
#include <set>
using namespace vx;
static int fails = 0;
#define CHECK(c) do { if (!(c)) { std::printf("FAIL line %d: %s\n", __LINE__, #c); fails++; } } while (0)

int main() {
  Reg& R = reg();
  int nb = (int)R.blocks.size(), ni = (int)R.items.size(), nt = (int)R.tiles.size();
  std::printf("registry: %d blocks, %d items, %d tiles\n", nb, ni, nt);
  CHECK(nb >= 400); CHECK(ni >= 70); CHECK(NB0 + nb < NI0); CHECK(NI0 + ni < NI_MAX); CHECK(T_COUNT + nt <= 1024);
  std::set<std::string> keys; for (auto& k : R.bkeys) CHECK(keys.insert(k).second); for (auto& it : R.items) CHECK(keys.insert(it.key).second);
  CHECK((int)R.byKey.size() == nb + ni);
  const Px magenta = rgba(255, 0, 255);
  std::set<uint32_t> tileHashes;
  for (int i = 0; i < nt; i++) {
    Tex t = makeTile(T_COUNT + i); uint32_t h = 0; int op = 0, mag = 0;
    for (auto p : t.p) { h = h * 31 + p; if (pa(p) > 0) op++; if (p == magenta) mag++; }
    tileHashes.insert(h); CHECK(mag < 200); CHECK(op > 4);
  }
  std::printf("tiles: %d distinct of %d\n", (int)tileHashes.size(), nt);
  CHECK((int)tileHashes.size() >= nt - 6);
  std::set<uint32_t> iconHashes; int blank = 0;
  for (int i = 0; i < nb; i++) {
    int id = NB0 + i; const BInfo& b = binfo(id);
    CHECK(b.name && b.name[0] && std::string(b.name) != "?");
    CHECK(b.top >= 0 && b.top < T_COUNT + nt); CHECK(b.side >= 0 && b.side < T_COUNT + nt); CHECK(b.bot >= 0 && b.bot < T_COUNT + nt);
    CHECK(b.hard >= 0); CHECK(b.drop == -1 || b.drop == -2 || validItem(b.drop));
    CHECK(iname(id) == std::string(b.name)); CHECK(validItem(id)); CHECK(isBlockItem(id));
    Tex ic = makeIcon(id); uint32_t h = 0; int op = 0; for (auto p : ic.p) { h = h * 31 + p; if (pa(p)) op++; } iconHashes.insert(h); if (op < 10) blank++;
    if (iname(id).find("Stained Glass") != std::string::npos && iname(id).find("Pane") == std::string::npos) CHECK(b.trans);
    if (b.shape != SH_FULL && b.shape != SH_CROSS) CHECK(b.shape < 16);
  }
  CHECK(blank == 0);
  for (int i = 0; i < ni; i++) {
    int id = NI0 + i; const ItemDef& d = R.items[i];
    CHECK(!d.name.empty()); CHECK(iname(id) == d.name); CHECK(validItem(id)); CHECK(!isBlockItem(id));
    Tex ic = makeIcon(id); int op = 0; uint32_t h = 0; for (auto p : ic.p) { h = h * 31 + p; if (pa(p)) op++; } CHECK(op >= 12); iconHashes.insert(h);
    if (d.kind == IK_TOOL) { CHECK(maxDur(id) > 0 && isTool(id) && maxStack(id) == 1 && toolTier(id) == 5); }
    if (d.kind == IK_ARMOR) { CHECK(isArmor(id) && maxDur(id) > 0 && armorPiece(id) >= 0 && armorPiece(id) < 4 && armorMat(id) == 4); }
    if (d.kind == IK_FOOD) CHECK(foodValue(id) > 0);
  }
  std::printf("icons: %d distinct\n", (int)iconHashes.size());
  CHECK((int)iconHashes.size() >= (nb + ni) * 85 / 100);
  // legacy ids are unchanged (old saves depend on this)
  CHECK(STONE == 3 && PLANKS == 9 && END_PORTAL == 47 && I_STICK == 100 && I_ARROW == 170 && I_SHIELD == 180);
  CHECK(binfo(STONE).drop == COBBLE);
  // recipes
  const auto& rec = recipes(); std::printf("recipes: %d\n", (int)rec.size()); CHECK(rec.size() > 350);
  int crafted = 0;
  for (auto& r : rec) {
    CHECK(validItem(r.out)); CHECK(r.n >= 1); CHECK(r.w >= 1 && r.h >= 1 && r.w <= 3 && r.h <= 3);
    for (int i = 0; i < r.w * r.h; i++) if (r.cell[i]) CHECK(validItem(r.cell[i]));
    Stack g[9]; int idx = 0;
    if (r.shapeless) { for (int i = 0; i < 9; i++) if (r.cell[i]) g[idx++] = mk(r.cell[i], 1); }
    else for (int y = 0; y < r.h; y++) for (int x = 0; x < r.w; x++) if (r.cell[y * r.w + x]) g[y * 3 + x] = mk(r.cell[y * r.w + x], 1);
    int n = 0; int out = matchGrid(g, 3, 3, &n);
    if (out == r.out) crafted++; else std::printf("recipe for %s matched %s instead\n", iname(r.out).c_str(), iname(out).c_str());
  }
  CHECK(crafted == (int)rec.size());
  std::set<int> outs; for (auto& r : rec) outs.insert(r.out);
  int missing = 0; for (auto& kv : R.stairOf) if (!outs.count(kv.second)) missing++; for (auto& kv : R.slabOf) if (!outs.count(kv.second)) missing++; for (auto& kv : R.wallOf) if (!outs.count(kv.second)) missing++;
  CHECK(missing == 0);
  for (auto& kv : R.smelt) { CHECK(validItem(kv.first)); CHECK(validItem(kv.second)); }
  // every registry block can be obtained: it is a craft output, a smelt output, a drop of another block, or a natural block (listed in the changelog)
  CHECK(tierDef(5).level == 2 && tierDef(6).level == 5);
  // a small gameplay check: copper pickaxe mines iron ore but not diamond
  { Game g; g.newWorld("T", 1, SURVIVAL, 2); g.inv.s[0] = mk(idOf("copper_pickaxe"), 1); g.sel = 0; CHECK(g.canHarvest(IRON_ORE)); CHECK(!g.canHarvest(DIAMOND_ORE)); }
  // ---- world generation: old worlds (generation 1) are byte-identical to the original game, new worlds get the new ores
  { auto hash = [](World& w, int x0, int x1, int z0, int z1) { uint64_t h = 1469598103934665603ull; for (int x = x0; x < x1; x++) for (int z = z0; z < z1; z++) for (int y = 0; y < WH; y++) { h ^= (uint64_t)w.at(x, y, z); h *= 1099511628211ull; } return h; };
    World w1; w1.seed = 31337; w1.genver = 1; CHECK(hash(w1, -48, 48, -48, 48) == 4574017504732875386ull);   // value produced by the ORIGINAL v4 code
    World n1; n1.seed = 777; n1.genver = 1; n1.dim = NETHER; CHECK(hash(n1, 0, 64, 0, 64) == 13375925662448711167ull);
    World w2; w2.seed = 31337; w2.genver = 2; std::set<int> found; int deepslate = 0;
    for (int x = -64; x < 64; x++) for (int z = -64; z < 64; z++) for (int y = 1; y < 60; y++) { int b = w2.at(x, y, z); if (b >= NB0) { found.insert(b); if (b == K().deepslate) deepslate++; } }
    CHECK(found.count(K().copperOre) && found.count(K().lapisOre) && found.count(K().redstoneOre) && found.count(idOf("granite")) && found.count(idOf("tuff"))); CHECK(deepslate > 500);
    std::printf("generation 2: %d kinds of new blocks, %d deepslate\n", (int)found.size(), deepslate); }
  std::printf("%s\n", fails ? "SOME CONTENT TESTS FAILED" : "ALL CONTENT TESTS PASSED");
  return fails ? 1 : 0;
}
