# Changelog

## 5.0.0 - Stage 1: content foundation (this ZIP)
Everything below was written and checked with automated tests on a desktop compiler. The Android APK build itself has NOT been run by me - please build it with GitHub Actions (see HOW_TO_BUILD_APK.md).

### Added
- **Expandable content registry** (`content.h`, `content_data.h`): new blocks and items are registered by name, textures and recipes come from small tables. Old block ids (0-47) and item ids (100-189) never change.
- **415 new blocks**: 7 more wood types with logs, stripped logs, planks, stairs, slabs, fences and leaves; many stone, brick, deepslate, sandstone, nether, end, quartz, prismarine and blackstone families with stairs/slabs/walls; 16-colour wool, carpet, concrete, concrete powder, terracotta, glazed terracotta, stained glass and glass panes; copper/lapis/redstone/deepslate/nether ores and storage blocks; flowers, plants, mushrooms, moss, mud, clay, pumpkins, melons, lanterns, soul torches, end rods, magma, soul soil, crying obsidian and more.
- **77 new items**: copper ingot and raw ores, redstone, lapis, quartz, netherite scrap/ingot, dyes, food, **copper tools and armor**.
- **396 crafting recipes** (all verified to craft through the real crafting code) plus smelting and fuel entries. Slab + slab = full block.
- Procedural pixel-art textures and icons for everything (no placeholders). Blocks have their own shapes: stairs, slabs, fences, walls, panes, carpets and cross-shaped plants.
- Texture atlas now holds up to 1024 tiles; inventory icon atlas holds up to 1024 icons.
- **New save format (VOX2)** with a name palette: content can be added or renumbered later without breaking worlds; unknown blocks become air instead of corrupting a world. **Old worlds are migrated automatically**; the untouched original is kept as `<world>.sav.v1.bak`, and old worlds keep their original terrain generation forever. Saves are written atomically with a `.bak` copy and recover from interrupted or damaged files.
- **Mobs are never saved** (tested): they respawn from the normal spawning rules after loading.
- **New worlds** also generate copper, lapis and redstone ore, granite / diorite / andesite / tuff patches and a deepslate layer with deepslate ores. **Old worlds keep exactly the original terrain** (checked by comparing a hash of generated terrain against the original v4 code).
- Build: Android build script now copies every game file; minimum Android raised to 8.0 (needed for file handling); tests run in the Android workflow (3 test programs). A fixed signing key (`scripts/voxel3d.keystore`) lets later APKs install over earlier ones.
- Removed files not needed to build the Android app: desktop (Windows/Linux) workflows, the desktop `CMakeLists.txt`, Codespaces setup, old prototype, test stubs and extra documents. The Android build generates its own CMake file.

### Not built yet (planned stages)
Lighting engine, farming, redstone machinery, workstations (anvil, enchanting, brewing...), more mobs, structures, Ice Caves, portal upgrades, music, profiles and skins, ZIP update manager. Sift mod content needs a reference from you. Doors, trapdoors, buttons and plates are planned with the redstone stage; chests/furnaces/tables behave as before.
