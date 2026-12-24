// Save-system tests: VOX2 round trip, corruption recovery, palette remapping, VOX1 migration, "mobs are never saved".
#include "../game.h"
#include <cstdio>
using namespace vx;
static int fails = 0;
#define CHECK(c) do { if (!(c)) { std::printf("FAIL line %d: %s\n", __LINE__, #c); fails++; } } while (0)
static std::string slurp(const std::string& p) { std::string s; readAll(p, s); return s; }
static void spit(const std::string& p, const std::string& s) { std::ofstream f(p, std::ios::binary | std::ios::trunc); f << s; }
static void arena(Game& g, int cx, int cz, int r) { for (int x = cx - r; x <= cx + r; x++) for (int z = cz - r; z <= cz + r; z++) for (int y = 30; y < 60; y++) g.w.set(x, y, z, y < 40 ? (uint16_t)STONE : (uint16_t)AIR, false); g.x = cx + .5f; g.y = 40; g.z = cz - r + .5f; g.spawnT = 1e9f; }

int main() {
  saveRoot() = "/tmp/vox_test_saves"; std::filesystem::remove_all(saveRoot()); Known& k = K();
  { Game g; g.newWorld("RT", 4242, SURVIVAL, 2); g.id = "rt"; arena(g, 3000, 3000, 8);
    g.w.set(3000, 40, 3000, k.stairOak); g.w.setMeta(3000, 40, 3000, 2); g.w.set(3001, 40, 3000, idOf("blue_wool")); g.w.set(3002, 40, 3000, k.lantern); g.w.set(3003, 40, 3000, STONE); g.w.set(3004, 40, 3000, CHEST);
    g.inv.s[0] = mk(idOf("copper_pickaxe"), 1); g.inv.s[0].dur = 77; g.inv.s[1] = mk(idOf("blue_wool"), 17); g.inv.s[2] = mk(k.iBread, 5); g.armor[1] = mk(idOf("copper_chestplate"), 1);
    g.chestAt(3004, 40, 3000, true, false)->s[3] = mk(k.iCookie, 5);
    CHECK(saveGame(g));
    Game l; LoadReport r = loadGameEx("rt", l); CHECK(r.ok && r.formatVersion == 2 && !r.migrated && !r.recovered && r.unknownBlocks == 0 && r.unknownItems == 0);
    CHECK(l.w.seed == 4242 && l.mode == SURVIVAL && l.w.genver == 2);
    CHECK(l.w.at(3000, 40, 3000) == k.stairOak && l.w.getMeta(3000, 40, 3000) == 2); CHECK(l.w.at(3001, 40, 3000) == idOf("blue_wool")); CHECK(l.w.at(3002, 40, 3000) == k.lantern);
    CHECK(l.inv.s[0].id == idOf("copper_pickaxe") && l.inv.s[0].dur == 77); CHECK(l.inv.s[1].id == idOf("blue_wool") && l.inv.s[1].n == 17); CHECK(l.armor[1].id == idOf("copper_chestplate"));
    ChestData* lc = l.chestAt(3004, 40, 3000, false, false); CHECK(lc && lc->s[3].id == k.iCookie && lc->s[3].n == 5);
    CHECK(!std::filesystem::exists(savePathOf("rt") + ".tmp"));
    CHECK(saveGame(g)); CHECK(std::filesystem::exists(savePathOf("rt") + ".bak"));
    std::string good = slurp(savePathOf("rt")); spit(savePathOf("rt"), good.substr(0, good.size() / 2));
    Game r2; LoadReport rr = loadGameEx("rt", r2); CHECK(rr.ok && rr.recovered && r2.w.seed == 4242);
    spit(savePathOf("rt"), "garbage"); spit(savePathOf("rt") + ".bak", "broken"); spit(savePathOf("rt") + ".tmp", good);
    Game r3; LoadReport r3r = loadGameEx("rt", r3); CHECK(r3r.ok && r3r.recovered && r3.w.seed == 4242);
    spit(savePathOf("rt") + ".tmp", "nope"); Game r4; LoadReport r4r = loadGameEx("rt", r4); CHECK(!r4r.ok && !r4r.message.empty()); CHECK(slurp(savePathOf("rt")) == "garbage");
    Game r5; CHECK(!loadGameEx("nothing_here", r5).ok);
    std::string fut = good; size_t pos = fut.find("furn "); fut.insert(pos, "futuresection 3\n"); spit(savePathOf("rt"), fut); Game r6; CHECK(loadGameEx("rt", r6).ok && r6.w.at(3002, 40, 3000) == k.lantern);
    deleteWorld("rt"); CHECK(!std::filesystem::exists(savePathOf("rt")) && !std::filesystem::exists(savePathOf("rt") + ".bak")); }
  { Game g; g.newWorld("PM", 7, SURVIVAL, 2); g.id = "pm"; arena(g, 3100, 3100, 6); int a = k.lantern, st = k.stairOak; g.w.set(3100, 40, 3100, a); g.w.set(3101, 40, 3100, st); g.inv.s[0] = mk(k.iBread, 3); g.inv.s[1] = mk(k.iCopper, 2);
    std::string txt = g.serialize(); std::string oldL = std::to_string(a), oldS = std::to_string(st), oldC = std::to_string(k.iCopper);
    auto swapPal = [&](const std::string& id, const std::string& key, const std::string& nid, const std::string& nkey) { std::string pa = id + " " + key + "\n"; size_t p = txt.find(pa); CHECK(p != std::string::npos); txt.replace(p, pa.size(), nid + " " + nkey + "\n"); };
    swapPal(oldL, "lantern", "9998", "lantern");                 // "lantern" was renumbered
    swapPal(oldS, "oak_stairs", "9996", "oak_stairs_REMOVED");   // "oak stairs" no longer exists
    swapPal(oldC, "copper_ingot", "9997", "copper_ingot_GONE"); // an item that no longer exists
    auto replaceIds = [&](const std::string& from, const std::string& to, bool edits) { std::string needle = " " + from + "\n"; size_t p = 0; while ((p = txt.find(needle, p)) != std::string::npos) { size_t ls = txt.rfind('\n', p) + 1; char c0 = txt[ls]; if (edits ? (c0 == '0' || c0 == '1' || c0 == '2') : true) { txt.replace(p, needle.size(), " " + to + "\n"); p += to.size(); } else p += needle.size(); } };
    replaceIds(oldL, "9998", true); replaceIds(oldS, "9996", true);
    { size_t p = txt.find("inv 36\n"); size_t e = txt.find('\n', txt.find('\n', p) + 1); size_t e2 = txt.find('\n', e + 1); std::string line2 = txt.substr(e + 1, e2 - e - 1); std::istringstream ls(line2); int id, n, d; ls >> id >> n >> d; std::string rest; std::getline(ls, rest); txt.replace(e + 1, e2 - e - 1, "9997 " + std::to_string(n) + " " + std::to_string(d) + rest); }
    spit(savePathOf("pm"), txt); Game l; LoadReport r = loadGameEx("pm", l);
    CHECK(r.ok); CHECK(l.w.at(3100, 40, 3100) == k.lantern); CHECK(l.w.at(3101, 40, 3100) != st && r.unknownBlocks >= 1); CHECK(l.inv.s[0].id == k.iBread && l.inv.s[0].n == 3); CHECK(l.inv.s[1].empty() && r.unknownItems >= 1);
    deleteWorld("pm"); }
  { Game g; g.newWorld("OLD", 31337, SURVIVAL, 2); g.id = "old"; arena(g, 3200, 3200, 6); g.w.set(3200, 40, 3200, FURNACE); g.w.set(3201, 40, 3200, WIRE_ON); g.w.set(3202, 40, 3200, LAMP_ON); g.inv.s[0] = mk(I_TOOL0 + 4, 1); g.inv.s[1] = mk(COBBLE, 40); g.armor[0] = mk(I_ARMOR0 + 12, 1);
    Furn f; f.x = 3200; f.y = 40; f.z = 3200; f.in = mk(IRON_ORE, 3); g.furn.push_back(f);
    std::string v1 = g.serializeV1(); CHECK(v1.rfind("VOX1\n", 0) == 0); spit(savePathOf("old"), v1);
    bool listed = false; for (auto& m : listWorlds()) if (m.id == "old" && m.name == "OLD" && m.seed == 31337) listed = true; CHECK(listed);
    Game l; LoadReport r = loadGameEx("old", l);
    CHECK(r.ok && r.migrated && r.formatVersion == 1 && l.w.genver == 1 && l.w.seed == 31337); CHECK(l.w.at(3201, 40, 3200) == WIRE_ON && l.w.at(3202, 40, 3200) == LAMP_ON); CHECK(l.inv.s[0].id == I_TOOL0 + 4 && l.inv.s[1].n == 40 && l.armor[0].id == I_ARMOR0 + 12); CHECK(l.furn.size() == 1 && l.furn[0].in.id == IRON_ORE);
    CHECK(slurp(savePathOf("old") + ".v1.bak") == v1);
    CHECK(saveGame(l)); CHECK(slurp(savePathOf("old")).rfind("VOX2\n", 0) == 0); Game l2; LoadReport r2 = loadGameEx("old", l2); CHECK(r2.ok && !r2.migrated && l2.w.genver == 1); CHECK(slurp(savePathOf("old") + ".v1.bak") == v1);
    World a, b; a.seed = b.seed = 31337; a.genver = 1; b.genver = 1; int same = 0, tot = 0; for (int x = -30; x < 30; x += 3) for (int z = -30; z < 30; z += 3) for (int y = 0; y < WH; y += 4) { tot++; if (a.at(x, y, z) == b.at(x, y, z)) same++; } CHECK(same == tot);
    deleteWorld("old"); }
  { Game g; g.newWorld("MB", 99, SURVIVAL, 2); g.id = "mb"; g.time = 0; Mob z; z.type = M_ZOMBIE; z.x = g.x + 3; z.y = g.y; z.z = g.z; z.hp = 20; g.mobs.push_back(z); Mob c; c.type = M_COW; c.x = g.x - 3; c.y = g.y; c.z = g.z; c.hp = 10; g.mobs.push_back(c);
    std::string txt = g.serialize(); CHECK(txt.find("mob") == std::string::npos && txt.find("zombie") == std::string::npos);
    CHECK(saveGame(g)); Game l; CHECK(loadGame("mb", l)); CHECK(l.mobs.empty() && l.arrows.empty());
    l.time = 20; l.spawnT = 0; Input idle; for (int i = 0; i < 60 * 25; i++) l.update(1 / 60.f, idle);
    std::printf("mobs after loading and 25 s: %d (none were saved)\n", (int)l.mobs.size()); CHECK(!l.mobs.empty()); deleteWorld("mb"); }
  std::filesystem::remove_all(saveRoot());
  std::printf("%s\n", fails ? "SOME SAVE TESTS FAILED" : "ALL SAVE TESTS PASSED");
  return fails ? 1 : 0;
}
