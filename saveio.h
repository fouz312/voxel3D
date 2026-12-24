// saveio.h - versioned world saves (VOX2), migration from VOX1, palette remapping, validation, atomic writes, recovery.
// Mobs are deliberately NOT part of any save: they are respawned from biome / time / light rules after loading.
#pragma once
#include <filesystem>
#include <fstream>
#include <set>
#include <sstream>

namespace vx {
struct LoadReport {
  bool ok = false;
  int formatVersion = 0;       // 1 or 2
  bool migrated = false;       // loaded from an older format
  bool recovered = false;      // main file was damaged, an older copy was used
  std::string source;          // which file was actually read
  int unknownBlocks = 0, unknownItems = 0;  // ids that no longer exist (replaced by air / dropped)
  std::string message;
};
inline std::string oneLine(std::string s) { for (auto& c : s) if (c == '\n' || c == '\r') c = ' '; return s; }
inline std::vector<std::string>& namePool() { static std::vector<std::string> p(1); return p; }  // custom item names (anvil rename); index 0 = none
inline uint16_t internName(const std::string& n) { if (n.empty()) return 0; auto& p = namePool(); for (size_t i = 1; i < p.size(); i++) if (p[i] == n) return (uint16_t)i; if (p.size() >= 60000) return 0; p.push_back(n); return (uint16_t)(p.size() - 1); }

inline std::string serializeV2(Game& g) {
  std::ostringstream o; o.precision(9);
  o << "VOX2\nformat 2\nname " << oneLine(g.name) << "\nid " << oneLine(g.id) << "\nseed " << g.w.seed << "\ngenver " << g.w.genver << "\nmode " << g.mode << "\ndiff " << g.diff << "\ndim " << g.w.dim
    << "\ndead " << (g.dead ? 1 : 0) << "\nlocked " << (g.locked ? 1 : 0) << "\nplayed " << g.played << "\n";
  o << "pos " << g.x << ' ' << g.y << ' ' << g.z << ' ' << g.yaw << ' ' << g.pitch << "\ntime " << g.time << "\nvit " << g.v.hp << ' ' << g.v.food << ' ' << g.v.sat << ' ' << g.v.exh << ' ' << g.v.air << "\nsel " << g.sel << "\n";
  auto st = [&](const Stack& s) { o << s.id << ' ' << s.n << ' ' << s.dur << ' ' << s.ench << ' ' << s.nm << "\n"; };
  o << "inv " << 36 << "\n"; for (auto& s : g.inv.s) st(s);
  o << "armor 4\n"; for (auto& s : g.armor) st(s);
  o << "furn " << g.furn.size() << "\n";
  for (auto& f : g.furn) { o << f.x << ' ' << f.y << ' ' << f.z << ' ' << f.dim << ' ' << f.burn << ' ' << f.burnMax << ' ' << f.prog << "\n"; st(f.in); st(f.fuel); st(f.out); }
  o << "piles " << g.piles.size() << "\n";
  for (auto& p : g.piles) { o << p.x << ' ' << p.y << ' ' << p.z << ' ' << p.dim << ' ' << p.items.size() << "\n"; for (auto& s : p.items) st(s); }
  size_t ftotal = 0; for (int d = 0; d < 3; d++) ftotal += g.w.fl[d].size();
  o << "fluids " << ftotal << "\n";
  for (int d = 0; d < 3; d++) for (auto& e : g.w.fl[d]) { int fx, fy, fz; World::unpk(e.first, fx, fy, fz); o << d << ' ' << fx << ' ' << fy << ' ' << fz << ' ' << (int)e.second << "\n"; }
  o << "chests " << g.chests.size() << "\n";
  for (auto& c : g.chests) { o << c.x << ' ' << c.y << ' ' << c.z << ' ' << c.dim << "\n"; for (auto& s : c.s) st(s); }
  o << "endstate " << (g.dragonDead ? 1 : 0) << ' ' << (g.victory ? 1 : 0) << "\n";
  size_t total = 0; for (int d = 0; d < 3; d++) for (auto& c : g.w.edits[d]) total += c.second.size();
  o << "edits " << total << "\n";
  for (int d = 0; d < 3; d++) for (auto& c : g.w.edits[d]) for (auto& e : c.second) o << d << ' ' << ckx(c.first) << ' ' << ckz(c.first) << ' ' << e.first << ' ' << (int)e.second << "\n";
  size_t mt = 0; for (int d = 0; d < 3; d++) mt += g.w.meta[d].size();
  o << "meta " << mt << "\n";
  for (int d = 0; d < 3; d++) for (auto& e : g.w.meta[d]) { int mx, my, mz; World::unpk(e.first, mx, my, mz); o << d << ' ' << mx << ' ' << my << ' ' << mz << ' ' << (int)e.second << "\n"; }
  auto& names = namePool(); o << "names " << (names.size() > 0 ? names.size() - 1 : 0) << "\n"; for (size_t i = 1; i < names.size(); i++) o << oneLine(names[i]) << "\n";
  o << "palblocks " << regBlockCount() << "\n"; for (int i = 0; i < regBlockCount(); i++) o << (NB0 + i) << ' ' << blockKey(NB0 + i) << "\n";
  o << "palitems " << regItemCount() << "\n"; for (int i = 0; i < regItemCount(); i++) o << (NI0 + i) << ' ' << itemKey(NI0 + i) << "\n";
  o << "end\n";
  return o.str();
}

inline bool deserializeV2(Game& g, const std::string& txt, LoadReport& rep) {
  std::istringstream in(txt); std::string l;
  if (!std::getline(in, l) || l != "VOX2") { rep.message = "not a VOX2 file"; return false; }
  if (txt.size() < 8 || txt.compare(txt.size() - 4, 4, "end\n") != 0) { rep.message = "file is truncated (no end marker)"; return false; }
  g = Game();
  std::unordered_map<int, int> bmap, imap; std::vector<std::pair<int, std::string>> palB, palI;
  auto rdStack = [&](Stack& s) { int id, n, dur, nm; uint32_t en; in >> id >> n >> dur >> en >> nm; s.id = id; s.n = n; s.dur = dur; s.ench = en; s.nm = (uint16_t)nm; };
  std::vector<std::array<int, 5>> edits; std::string key; size_t n = 0;
  try {
    while (in >> key) {
      if (key == "end") break;
      auto rest = [&]() { std::string s; std::getline(in, s); if (!s.empty() && s[0] == ' ') s.erase(0, 1); return s; };
      if (key == "format") { int f; in >> f; if (f != 2) { rep.message = "unsupported format"; return false; } }
      else if (key == "name") g.name = rest(); else if (key == "id") g.id = rest();
      else if (key == "seed") { long long s; in >> s; g.w.seed = (uint32_t)s; } else if (key == "genver") in >> g.w.genver;
      else if (key == "mode") in >> g.mode; else if (key == "diff") in >> g.diff; else if (key == "dim") in >> g.w.dim;
      else if (key == "dead") { int a; in >> a; g.dead = a; } else if (key == "locked") { int a; in >> a; g.locked = a; }
      else if (key == "played") in >> g.played;
      else if (key == "pos") in >> g.x >> g.y >> g.z >> g.yaw >> g.pitch; else if (key == "time") in >> g.time;
      else if (key == "vit") in >> g.v.hp >> g.v.food >> g.v.sat >> g.v.exh >> g.v.air; else if (key == "sel") in >> g.sel;
      else if (key == "inv") { in >> n; for (size_t i = 0; i < n; i++) { Stack s; rdStack(s); if (i < 36) g.inv.s[i] = s; } }
      else if (key == "armor") { in >> n; for (size_t i = 0; i < n; i++) { Stack s; rdStack(s); if (i < 4) g.armor[i] = s; } }
      else if (key == "furn") { in >> n; for (size_t i = 0; i < n && in; i++) { Furn f; in >> f.x >> f.y >> f.z >> f.dim >> f.burn >> f.burnMax >> f.prog; rdStack(f.in); rdStack(f.fuel); rdStack(f.out); g.furn.push_back(f); } }
      else if (key == "piles") { in >> n; for (size_t i = 0; i < n && in; i++) { Pile p; size_t k = 0; in >> p.x >> p.y >> p.z >> p.dim >> k; for (size_t j = 0; j < k && j < 4096; j++) { Stack s; rdStack(s); p.items.push_back(s); } g.piles.push_back(p); } }
      else if (key == "fluids") { in >> n; for (size_t i = 0; i < n && in; i++) { int d, fx, fy, fz, lv; in >> d >> fx >> fy >> fz >> lv; if (d >= 0 && d < 3) g.w.fl[d][World::pk(fx, fy, fz)] = (uint16_t)lv; } }
      else if (key == "chests") { in >> n; for (size_t i = 0; i < n && in; i++) { ChestData c; in >> c.x >> c.y >> c.z >> c.dim; for (auto& s : c.s) rdStack(s); g.chests.push_back(c); } }
      else if (key == "endstate") { int a = 0, b = 0; in >> a >> b; g.dragonDead = a; g.victory = b; }
      else if (key == "edits") { in >> n; edits.reserve(n); for (size_t i = 0; i < n && in; i++) { int d, cx, cz, ix_, b; in >> d >> cx >> cz >> ix_ >> b; edits.push_back({d, cx, cz, ix_, b}); } }
      else if (key == "meta") { in >> n; for (size_t i = 0; i < n && in; i++) { int d, mx, my, mz, v; in >> d >> mx >> my >> mz >> v; if (d >= 0 && d < 3) g.w.meta[d][World::pk(mx, my, mz)] = (uint8_t)v; } }
      else if (key == "names") { in >> n; std::string dummy; std::getline(in, dummy); for (size_t i = 0; i < n && in; i++) { std::string s; std::getline(in, s); internName(s); } }
      else if (key == "palblocks") { in >> n; for (size_t i = 0; i < n && in; i++) { int id; std::string k; in >> id >> k; palB.push_back({id, k}); } }
      else if (key == "palitems") { in >> n; for (size_t i = 0; i < n && in; i++) { int id; std::string k; in >> id >> k; palI.push_back({id, k}); } }
      else { rep.message = "unknown section '" + key + "' ignored"; std::string skip; std::getline(in, skip); }  // forward compatibility
      if (in.fail() && !in.eof()) { rep.message = "malformed data in section '" + key + "'"; return false; }
    }
  } catch (...) { rep.message = "exception while reading"; return false; }
  for (auto& p : palB) { int cur = idOf(p.second); bmap[p.first] = (cur >= NB0 && cur < NI0) ? cur : 0; }
  for (auto& p : palI) { int cur = idOf(p.second); imap[p.first] = (cur >= NI0) ? cur : 0; }
  auto fixStack = [&](Stack& s) {
    if (s.id == 0 || s.id < NB0) return;  // 0 and all legacy ids are stable forever
    auto& m = s.id < NI0 ? bmap : imap; auto it = m.find(s.id);
    int ni = it == m.end() ? (s.id < NI0 && isRegBlock(s.id) ? s.id : (s.id >= NI0 && isRegItem(s.id) ? s.id : 0)) : it->second;
    if (ni == 0) { rep.unknownItems++; s = Stack(); } else s.id = ni;
  };
  for (auto& s : g.inv.s) fixStack(s); for (auto& s : g.armor) fixStack(s);
  for (auto& f : g.furn) { fixStack(f.in); fixStack(f.fuel); fixStack(f.out); }
  for (auto& p : g.piles) { for (auto& s : p.items) fixStack(s); p.items.erase(std::remove_if(p.items.begin(), p.items.end(), [](const Stack& s) { return s.empty(); }), p.items.end()); }
  for (auto& c : g.chests) for (auto& s : c.s) fixStack(s);
  for (auto& e : edits) {
    if (e[0] < 0 || e[0] > 2 || e[3] < 0 || e[3] >= CS * CS * WH) continue;
    int b = e[4];
    if (b >= NB0) { auto it = bmap.find(b); int nb = it != bmap.end() ? it->second : (isRegBlock(b) ? b : 0); if (nb == 0) rep.unknownBlocks++; b = nb; }
    else if (b < 0 || b >= BLK_COUNT) { rep.unknownBlocks++; b = 0; }
    g.w.edits[e[0]][ckey(e[1], e[2])][e[3]] = (uint16_t)b;
  }
  g.sel = std::max(0, std::min(8, g.sel)); g.fallPeak = g.y;
  if (g.w.dim < 0 || g.w.dim > 2) g.w.dim = 0;
  if (!(g.v.hp == g.v.hp) || g.v.hp < 0 || g.v.hp > 40) g.v.hp = 20;
  rep.formatVersion = 2; rep.ok = true; return true;
}

inline std::string savePathOf(const std::string& id) { return saveDir() + "/" + id + ".sav"; }
inline bool readAll(const std::string& path, std::string& out) { std::ifstream f(path, std::ios::binary); if (!f) return false; std::stringstream ss; ss << f.rdbuf(); out = ss.str(); return true; }
inline bool writeAtomic(const std::string& path, const std::string& data) {
  std::error_code ec; std::filesystem::path p(path);
  if (p.has_parent_path()) std::filesystem::create_directories(p.parent_path(), ec);
  std::string tmp = path + ".tmp";
  { std::ofstream f(tmp, std::ios::binary | std::ios::trunc); if (!f) return false; f << data; f.flush(); if (!f) { f.close(); std::filesystem::remove(tmp, ec); return false; } }
  if (std::filesystem::exists(path, ec)) std::filesystem::copy_file(path, path + ".bak", std::filesystem::copy_options::overwrite_existing, ec);  // keep the previous good copy
  std::filesystem::rename(tmp, path, ec);
  if (ec) { std::filesystem::copy_file(tmp, path, std::filesystem::copy_options::overwrite_existing, ec); std::error_code e2; std::filesystem::remove(tmp, e2); return !ec; }
  return true;
}
inline LoadReport loadGameEx(const std::string& id, Game& g) {
  LoadReport rep; std::string path = savePathOf(id), txt;
  struct Cand { std::string p; bool recovered; }; std::vector<Cand> cands = {{path, false}, {path + ".tmp", true}, {path + ".bak", true}};
  bool any = false; std::string firstErr;
  for (auto& c : cands) {
    if (!readAll(c.p, txt)) continue; any = true; LoadReport r;
    if (txt.rfind("VOX2\n", 0) == 0) { if (deserializeV2(g, txt, r)) { r.source = c.p; r.recovered = c.recovered; rep = r; if (c.recovered) rep.message = "recovered from " + c.p; return rep; } }
    else if (txt.rfind("VOX1\n", 0) == 0) {
      if (g.deserializeV1(txt)) {
        r.ok = true; r.formatVersion = 1; r.migrated = true; r.source = c.p; r.recovered = c.recovered; g.w.genver = 1;  // worlds from older versions keep their original terrain generation forever
        std::error_code ec; std::string bk = path + ".v1.bak"; if (!std::filesystem::exists(bk, ec)) std::filesystem::copy_file(c.p, bk, ec);  // untouched copy of the original save
        r.message = "migrated from VOX1 (original kept as " + bk + ")"; rep = r; return rep;
      }
    }
    if (firstErr.empty()) firstErr = r.message.empty() ? "unreadable" : r.message;
  }
  rep.message = any ? "save is damaged: " + firstErr : "no such world"; return rep;
}
inline std::string Game::serialize() { return serializeV2(*this); }
inline bool Game::deserialize(const std::string& txt) {
  LoadReport r;
  if (txt.rfind("VOX2\n", 0) == 0) return deserializeV2(*this, txt, r);
  if (txt.rfind("VOX1\n", 0) == 0) { bool ok = deserializeV1(txt); if (ok) w.genver = 1; return ok; }
  return false;
}
inline bool saveGame(Game& g) { return writeAtomic(savePathOf(g.id), g.serialize()); }
inline bool loadGame(const std::string& id, Game& g) { return loadGameEx(id, g).ok; }
inline void deleteWorld(const std::string& id) { std::error_code ec; std::string p = savePathOf(id); for (const char* ext : {"", ".tmp", ".bak", ".v1.bak"}) std::filesystem::remove(p + ext, ec); }
inline bool peekMeta(const std::string& path, Meta& m) {
  std::ifstream f(path, std::ios::binary); std::string l, ver; if (!std::getline(f, ver)) return false;
  auto rd = [&]() { std::getline(f, l); size_t sp = l.find(' '); return sp == std::string::npos ? std::string() : l.substr(sp + 1); };
  try {
    if (ver == "VOX1") { m.name = rd(); m.id = rd(); m.seed = std::stoll(rd()); m.mode = std::stoi(rd()); rd(); m.dim = std::stoi(rd()); m.dead = rd() == "1"; rd(); m.played = std::stoll(rd()); return true; }
    if (ver == "VOX2") { rd(); m.name = rd(); m.id = rd(); m.seed = std::stoll(rd()); rd(); m.mode = std::stoi(rd()); rd(); m.dim = std::stoi(rd()); m.dead = rd() == "1"; rd(); m.played = std::stoll(rd()); return true; }
  } catch (...) {}
  return false;
}
inline std::vector<Meta> listWorlds() {
  std::vector<Meta> out; std::error_code ec; if (!std::filesystem::exists(saveDir(), ec)) return out; std::set<std::string> seen;
  for (auto& e : std::filesystem::directory_iterator(saveDir(), ec)) {
    std::string ext = e.path().extension().string(), fn = e.path().filename().string();
    if (!(ext == ".sav" || (fn.size() > 8 && fn.compare(fn.size() - 8, 8, ".sav.bak") == 0))) continue;
    Meta m; if (!peekMeta(e.path().string(), m)) continue; if (!seen.insert(m.id).second) continue; out.push_back(m);
  }
  std::sort(out.begin(), out.end(), [](const Meta& a, const Meta& b) { return a.played > b.played; });
  return out;
}
}  // namespace vx
