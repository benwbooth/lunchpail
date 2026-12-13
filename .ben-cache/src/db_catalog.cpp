#include "ben_common.hpp"

ben::String db_catalog__state_schema_sql() {
  BEN_TRACE_FN("db_catalog__state_schema_sql", "src/db_catalog.ben", 157);
  BEN_TRACE_LINE(158);
  return ben::String("PRAGMA foreign_keys = ON;\nCREATE TABLE IF NOT EXISTS schema_migrations (version INTEGER PRIMARY KEY, name TEXT NOT NULL, applied_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP);\nINSERT OR IGNORE INTO schema_migrations (version, name) VALUES (1, 'lunchpail-ben state v1');\nCREATE TABLE IF NOT EXISTS app_settings (id INTEGER PRIMARY KEY CHECK (id = 1), rom_directory TEXT NOT NULL DEFAULT '', file_link_mode TEXT NOT NULL DEFAULT 'copy', preferred_region TEXT NOT NULL DEFAULT 'USA', onboarding_complete INTEGER NOT NULL DEFAULT 0, qbittorrent_host TEXT NOT NULL DEFAULT 'http://127.0.0.1:8080', save_cloud_enabled INTEGER NOT NULL DEFAULT 1, selected_bezel TEXT NOT NULL DEFAULT 'Orionsangel Arcade');\nINSERT OR IGNORE INTO app_settings (id) VALUES (1);\nCREATE TABLE IF NOT EXISTS favorite_games (game_id TEXT PRIMARY KEY, added_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP);\nCREATE TABLE IF NOT EXISTS installed_games (game_id TEXT PRIMARY KEY, title TEXT NOT NULL, platform TEXT NOT NULL, rom_path TEXT NOT NULL, installed_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP);\nCREATE TABLE IF NOT EXISTS user_collections (id TEXT PRIMARY KEY, name TEXT NOT NULL, kind TEXT NOT NULL DEFAULT 'manual');\nCREATE TABLE IF NOT EXISTS user_collection_games (collection_id TEXT NOT NULL, game_id TEXT NOT NULL, PRIMARY KEY (collection_id, game_id));\nCREATE TABLE IF NOT EXISTS download_jobs (id TEXT PRIMARY KEY, game_id TEXT NOT NULL, title TEXT NOT NULL, platform TEXT NOT NULL, source_kind TEXT NOT NULL, state TEXT NOT NULL, progress REAL NOT NULL DEFAULT 0.0);\nCREATE TABLE IF NOT EXISTS game_activity (game_id TEXT PRIMARY KEY, play_count INTEGER NOT NULL DEFAULT 0, last_played_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP, completion TEXT NOT NULL DEFAULT 'not_started');\nCREATE TABLE IF NOT EXISTS game_mod_profiles (id TEXT PRIMARY KEY, game_id TEXT NOT NULL, patch_name TEXT NOT NULL, patch_kind TEXT NOT NULL, enabled INTEGER NOT NULL DEFAULT 1);\nCREATE TABLE IF NOT EXISTS controller_profiles (id TEXT PRIMARY KEY, name TEXT NOT NULL, layout_id TEXT NOT NULL, mapping_json TEXT NOT NULL DEFAULT '{}');\nCREATE TABLE IF NOT EXISTS firmware_files (id TEXT PRIMARY KEY, platform TEXT NOT NULL, file_name TEXT NOT NULL, sha256 TEXT NOT NULL DEFAULT '', present INTEGER NOT NULL DEFAULT 0);\nCREATE TABLE IF NOT EXISTS library_audit_runs (id INTEGER PRIMARY KEY AUTOINCREMENT, scanned_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP, total_roms INTEGER NOT NULL DEFAULT 0, matched_roms INTEGER NOT NULL DEFAULT 0);");
}

bool db_catalog__init_state_database(const ben::String& path) {
  BEN_TRACE_FN("db_catalog__init_state_database", "src/db_catalog.ben", 160);
  BEN_TRACE_LINE(161);
  if (path.empty()) {
    return false;
  }
  BEN_TRACE_LINE(163);
  auto pdir = fs__parent_dir(path);
  BEN_TRACE_LINE(164);
  if (((!pdir.empty()) && (pdir != ben::String(".")))) {
    (void)(fs__mkdir_p(pdir));
  }
  BEN_TRACE_LINE(166);
  auto db = sqlite__open(path);
  BEN_TRACE_LINE(167);
  if ((!sqlite__is_open(db))) {
    return false;
  }
  BEN_TRACE_LINE(169);
  (void)(sqlite__exec(db, db_catalog__state_schema_sql()));
  BEN_TRACE_LINE(170);
  sqlite__close(db);
  BEN_TRACE_LINE(171);
  return fs__path_exists(path);
}

ben::String db_catalog__default_state_db_path() {
  BEN_TRACE_FN("db_catalog__default_state_db_path", "src/db_catalog.ben", 173);
  BEN_TRACE_LINE(174);
  auto home = env__get_env_or(ben::String("HOME"), ben::String("/tmp"));
  BEN_TRACE_LINE(175);
  return (ben::to_str(home) + ben::String("/.local/share/lunchpail/ben_state.db"));
}

ben::String db_catalog__platform_short_code(const ben::String& name) {
  BEN_TRACE_FN("db_catalog__platform_short_code", "src/db_catalog.ben", 177);
  BEN_TRACE_LINE(178);
  auto lo = name.to_lower();
  BEN_TRACE_LINE(179);
  if (ben::contains_any(lo, ben::String("super nintendo"))) {
    return ben::String("SNES");
  }
  BEN_TRACE_LINE(181);
  if (ben::contains_any(lo, ben::String("nintendo 64"))) {
    return ben::String("N64");
  }
  BEN_TRACE_LINE(183);
  if (ben::contains_any(lo, ben::String("nintendo entertainment system"))) {
    return ben::String("NES");
  }
  BEN_TRACE_LINE(185);
  if (ben::contains_any(lo, ben::String("game boy advance"))) {
    return ben::String("GBA");
  }
  BEN_TRACE_LINE(187);
  if (ben::contains_any(lo, ben::String("game boy color"))) {
    return ben::String("GBC");
  }
  BEN_TRACE_LINE(189);
  if (ben::contains_any(lo, ben::String("game boy"))) {
    return ben::String("GB");
  }
  BEN_TRACE_LINE(191);
  if (ben::contains_any(lo, ben::String("nintendo ds"))) {
    return ben::String("NDS");
  }
  BEN_TRACE_LINE(193);
  if (ben::contains_any(lo, ben::String("playstation 2"))) {
    return ben::String("PS2");
  }
  BEN_TRACE_LINE(195);
  if (ben::contains_any(lo, ben::String("playstation 3"))) {
    return ben::String("PS3");
  }
  BEN_TRACE_LINE(197);
  if (ben::contains_any(lo, ben::String("playstation"))) {
    return ben::String("PS1");
  }
  BEN_TRACE_LINE(199);
  if ((ben::contains_any(lo, ben::String("genesis")) || ben::contains_any(lo, ben::String("mega drive")))) {
    return ben::String("GEN");
  }
  BEN_TRACE_LINE(201);
  if ((ben::contains_any(lo, ben::String("arcade")) || ben::contains_any(lo, ben::String("mame")))) {
    return ben::String("ARC");
  }
  BEN_TRACE_LINE(203);
  if (ben::contains_any(lo, ben::String("windows"))) {
    return ben::String("WIN");
  }
  BEN_TRACE_LINE(205);
  if (ben::contains_any(lo, ben::String("dos"))) {
    return ben::String("DOS");
  }
  BEN_TRACE_LINE(207);
  if (ben::contains_any(lo, ben::String("amiga"))) {
    return ben::String("AMI");
  }
  BEN_TRACE_LINE(209);
  if ((__ben_field_or_len(name) <= static_cast<int64_t>(4LL))) {
    return name.to_upper();
  }
  BEN_TRACE_LINE(211);
  return ben::ben_slice(name, static_cast<int64_t>(0LL), static_cast<int64_t>(4LL)).to_upper();
}

ben::Array<int64_t> db_catalog__platform_color(const ben::String& name) {
  BEN_TRACE_FN("db_catalog__platform_color", "src/db_catalog.ben", 213);
  BEN_TRACE_LINE(214);
  auto lo = name.to_lower();
  BEN_TRACE_LINE(215);
  if (ben::contains_any(lo, ben::String("super nintendo"))) {
    return ben::make_arr_or_tup(static_cast<int64_t>(126LL), static_cast<int64_t>(98LL), static_cast<int64_t>(214LL));
  }
  BEN_TRACE_LINE(217);
  if (ben::contains_any(lo, ben::String("nintendo 64"))) {
    return ben::make_arr_or_tup(static_cast<int64_t>(68LL), static_cast<int64_t>(168LL), static_cast<int64_t>(114LL));
  }
  BEN_TRACE_LINE(219);
  if (ben::contains_any(lo, ben::String("nintendo entertainment"))) {
    return ben::make_arr_or_tup(static_cast<int64_t>(214LL), static_cast<int64_t>(72LL), static_cast<int64_t>(76LL));
  }
  BEN_TRACE_LINE(221);
  if (ben::contains_any(lo, ben::String("game boy advance"))) {
    return ben::make_arr_or_tup(static_cast<int64_t>(92LL), static_cast<int64_t>(114LL), static_cast<int64_t>(224LL));
  }
  BEN_TRACE_LINE(223);
  if (ben::contains_any(lo, ben::String("game boy"))) {
    return ben::make_arr_or_tup(static_cast<int64_t>(134LL), static_cast<int64_t>(178LL), static_cast<int64_t>(72LL));
  }
  BEN_TRACE_LINE(225);
  if (ben::contains_any(lo, ben::String("playstation"))) {
    return ben::make_arr_or_tup(static_cast<int64_t>(64LL), static_cast<int64_t>(146LL), static_cast<int64_t>(228LL));
  }
  BEN_TRACE_LINE(227);
  if (ben::contains_any(lo, ben::String("arcade"))) {
    return ben::make_arr_or_tup(static_cast<int64_t>(242LL), static_cast<int64_t>(162LL), static_cast<int64_t>(60LL));
  }
  BEN_TRACE_LINE(229);
  if ((ben::contains_any(lo, ben::String("genesis")) || ben::contains_any(lo, ben::String("mega drive")))) {
    return ben::make_arr_or_tup(static_cast<int64_t>(56LL), static_cast<int64_t>(130LL), static_cast<int64_t>(196LL));
  }
  BEN_TRACE_LINE(231);
  return ben::make_arr_or_tup(static_cast<int64_t>(98LL), static_cast<int64_t>(152LL), static_cast<int64_t>(204LL));
}

GameItem db_catalog__make_game(const ben::String& id, const ben::String& title, const ben::String& plat, const ben::String& pid, const ben::String& yr, const ben::String& dev, const ben::String& pub, const ben::String& genre, const ben::String& pl, const ben::String& rat, const ben::String& reg, const ben::String& esrb, const ben::String& rtype, const ben::String& desc, const ben::String& rom, const ben::String& crc, const ben::String& sha, bool fav, bool inst, bool rec, const ben::String& comp, int64_t lbid) {
  BEN_TRACE_FN("db_catalog__make_game", "src/db_catalog.ben", 233);
  BEN_TRACE_LINE(234);
  return GameItem{id, title, plat, pid, yr, dev, pub, genre, pl, rat, reg, esrb, rtype, desc, rom, crc, sha, fav, inst, rec, comp, lbid};
}

ben::Array<GameItem> db_catalog__curated_games() {
  BEN_TRACE_FN("db_catalog__curated_games", "src/db_catalog.ben", 242);
  BEN_TRACE_LINE(243);
  return ben::make_arr_or_tup(db_catalog__make_game(ben::String("g-smw"), ben::String("Super Mario World"), ben::String("Super Nintendo Entertainment System"), ben::String("166"), ben::String("1990"), ben::String("Nintendo EAD"), ben::String("Nintendo"), ben::String("Platform"), ben::String("1-2"), ben::String("4.8"), ben::String("USA"), ben::String("E"), ben::String("Released"), ben::String("Mario, Luigi, and Yoshi embark on a quest across Dinosaur Land to rescue Princess Toadstool from Bowser and the Koopalings."), ben::String("/roms/snes/Super Mario World (USA).sfc"), ben::String("B19ED489"), ben::String("6b47bb75d16514b6a476aa03e3a6d2"), true, true, true, ben::String("completed"), static_cast<int64_t>(144LL)), db_catalog__make_game(ben::String("g-chrono"), ben::String("Chrono Trigger"), ben::String("Super Nintendo Entertainment System"), ben::String("166"), ben::String("1995"), ben::String("Square"), ben::String("Square"), ben::String("Role-Playing"), ben::String("1"), ben::String("4.9"), ben::String("USA"), ben::String("E"), ben::String("Released"), ben::String("Crono and his companions travel across time from 65,000,000 BC to 2300 AD to prevent the global catastrophe of Lavos."), ben::String("/roms/snes/Chrono Trigger (USA).sfc"), ben::String("2D206BF7"), ben::String("43a04008657e4095c78742a9d2"), true, true, true, ben::String("in_progress"), static_cast<int64_t>(228LL)), db_catalog__make_game(ben::String("g-alttp"), ben::String("The Legend of Zelda: A Link to the Past"), ben::String("Super Nintendo Entertainment System"), ben::String("166"), ben::String("1991"), ben::String("Nintendo EAD"), ben::String("Nintendo"), ben::String("Action-Adventure"), ben::String("1"), ben::String("4.9"), ben::String("USA"), ben::String("E"), ben::String("Released"), ben::String("Link ventures between the Light World and Dark World of Hyrule to rescue the seven maidens and defeat Ganon."), ben::String("/roms/snes/Legend of Zelda, The - A Link to the Past (USA).sfc"), ben::String("777AAC2F"), ben::String("6d4f10a8b10e10dbe624cb23cf"), true, true, false, ben::String("completed"), static_cast<int64_t>(142LL)), db_catalog__make_game(ben::String("g-smetroid"), ben::String("Super Metroid"), ben::String("Super Nintendo Entertainment System"), ben::String("166"), ben::String("1994"), ben::String("Nintendo R&D1"), ben::String("Nintendo"), ben::String("Action-Adventure"), ben::String("1"), ben::String("4.9"), ben::String("USA"), ben::String("E"), ben::String("Released"), ben::String("Bounty hunter Samus Aran returns to planet Zebes to recover the stolen Metroid larva from Mother Brain and Ridley."), ben::String("/roms/snes/Super Metroid (Japan, USA).sfc"), ben::String("D63ED5F8"), ben::String("da957f0d63d14cb441d2154629"), false, true, true, ben::String("in_progress"), static_cast<int64_t>(145LL)), db_catalog__make_game(ben::String("g-earthbound"), ben::String("EarthBound"), ben::String("Super Nintendo Entertainment System"), ben::String("166"), ben::String("1994"), ben::String("Ape Inc. / HAL"), ben::String("Nintendo"), ben::String("Role-Playing"), ben::String("1"), ben::String("4.7"), ben::String("USA"), ben::String("E"), ben::String("Released"), ben::String("Ness and three friends journey across Eagleland to collect the eight melodies and stop the alien invader Giygas."), ben::String(""), ben::String("DC9BB451"), ben::String("c1b1d8b5b3a2e711f4026b4a13"), false, false, false, ben::String("not_started"), static_cast<int64_t>(295LL)), db_catalog__make_game(ben::String("g-dkc"), ben::String("Donkey Kong Country"), ben::String("Super Nintendo Entertainment System"), ben::String("166"), ben::String("1994"), ben::String("Rare"), ben::String("Nintendo"), ben::String("Platform"), ben::String("1-2"), ben::String("4.6"), ben::String("USA"), ben::String("E"), ben::String("Released"), ben::String("Donkey Kong and Diddy Kong swing through Donkey Kong Island to reclaim their stolen banana hoard from King K. Rool."), ben::String("/roms/snes/Donkey Kong Country (USA).sfc"), ben::String("C946DCA0"), ben::String("7e2517fd952524c2838c84b68c"), false, true, false, ben::String("not_started"), static_cast<int64_t>(146LL)), db_catalog__make_game(ben::String("g-sm64"), ben::String("Super Mario 64"), ben::String("Nintendo 64"), ben::String("91"), ben::String("1996"), ben::String("Nintendo EAD"), ben::String("Nintendo"), ben::String("Platform"), ben::String("1"), ben::String("4.9"), ben::String("USA"), ben::String("E"), ben::String("Released"), ben::String("Mario leaps through paintings inside Princess Peach's castle in his landmark 3D platforming adventure to collect 120 Power Stars."), ben::String("/roms/n64/Super Mario 64 (USA).z64"), ben::String("635A2BFF"), ben::String("9bef1128717f958171a4afac3e"), true, true, true, ben::String("completed"), static_cast<int64_t>(177LL)), db_catalog__make_game(ben::String("g-oot"), ben::String("The Legend of Zelda: Ocarina of Time"), ben::String("Nintendo 64"), ben::String("91"), ben::String("1998"), ben::String("Nintendo EAD"), ben::String("Nintendo"), ben::String("Action-Adventure"), ben::String("1"), ben::String("4.9"), ben::String("USA"), ben::String("E"), ben::String("Released"), ben::String("Link wields the Ocarina of Time across childhood and adulthood to awaken the Seven Sages and stop Ganondorf."), ben::String("/roms/n64/Legend of Zelda, The - Ocarina of Time (USA).z64"), ben::String("CD16C529"), ben::String("ad69c91157f6705e8ab06c79fe"), true, true, false, ben::String("in_progress"), static_cast<int64_t>(178LL)), db_catalog__make_game(ben::String("g-mk64"), ben::String("Mario Kart 64"), ben::String("Nintendo 64"), ben::String("91"), ben::String("1996"), ben::String("Nintendo EAD"), ben::String("Nintendo"), ben::String("Racing"), ben::String("1-4"), ben::String("4.6"), ben::String("USA"), ben::String("E"), ben::String("Released"), ben::String("Four-player split-screen kart racing across classic Nintendo circuits and Battle Mode arenas."), ben::String(""), ben::String("3E5055B6"), ben::String("579c48e211ae952530ffc87387"), false, false, false, ben::String("not_started"), static_cast<int64_t>(180LL)), db_catalog__make_game(ben::String("g-goldeneye"), ben::String("GoldenEye 007"), ben::String("Nintendo 64"), ben::String("91"), ben::String("1997"), ben::String("Rare"), ben::String("Nintendo"), ben::String("Shooter"), ben::String("1-4"), ben::String("4.7"), ben::String("USA"), ben::String("T"), ben::String("Released"), ben::String("Agent 007 infiltrates Soviet facilities and satellite bunkers with iconic four-player split-screen multiplayer."), ben::String(""), ben::String("DCBC50D1"), ben::String("abe01e4aeb033b6c0836819f54"), false, false, false, ben::String("not_started"), static_cast<int64_t>(181LL)), db_catalog__make_game(ben::String("g-sotn"), ben::String("Castlevania: Symphony of the Night"), ben::String("Sony Playstation"), ben::String("155"), ben::String("1997"), ben::String("Konami"), ben::String("Konami"), ben::String("Action-Adventure"), ben::String("1"), ben::String("4.9"), ben::String("USA"), ben::String("T"), ben::String("Released"), ben::String("Alucard explores the vast inverted halls of Dracula's castle in an atmospheric gothic exploration classic."), ben::String("/roms/ps1/Castlevania - Symphony of the Night (USA).chd"), ben::String("9B7E4312"), ben::String("41d6c5f8246109a374b7aa21f4"), true, true, true, ben::String("in_progress"), static_cast<int64_t>(412LL)), db_catalog__make_game(ben::String("g-mgs"), ben::String("Metal Gear Solid"), ben::String("Sony Playstation"), ben::String("155"), ben::String("1998"), ben::String("KCEJ"), ben::String("Konami"), ben::String("Stealth Action"), ben::String("1"), ben::String("4.8"), ben::String("USA"), ben::String("M"), ben::String("Released"), ben::String("Solid Snake infiltrates Shadow Moses Island to neutralize rogue FOXHOUND operatives and prevent a nuclear launch."), ben::String(""), ben::String("A12F88B0"), ben::String("81b442d1a82a452d3bc98917d0"), false, false, false, ben::String("not_started"), static_cast<int64_t>(415LL)), db_catalog__make_game(ben::String("g-ff7"), ben::String("Final Fantasy VII"), ben::String("Sony Playstation"), ben::String("155"), ben::String("1997"), ben::String("Square"), ben::String("Sony"), ben::String("Role-Playing"), ben::String("1"), ben::String("4.9"), ben::String("USA"), ben::String("T"), ben::String("Released"), ben::String("Cloud Strife joins AVALANCHE in Midgar before pursuing Sephiroth across a sprawling three-disc RPG epic."), ben::String(""), ben::String("51A2C944"), ben::String("31f7e5b4d12c46a7c89b02e47a"), false, false, false, ben::String("not_started"), static_cast<int64_t>(410LL)), db_catalog__make_game(ben::String("g-emerald"), ben::String("Pokemon Emerald Version"), ben::String("Game Boy Advance"), ben::String("52"), ben::String("2004"), ben::String("Game Freak"), ben::String("Nintendo"), ben::String("Role-Playing"), ben::String("1-2"), ben::String("4.8"), ben::String("USA"), ben::String("E"), ben::String("Released"), ben::String("Explore Hoenn, challenge the Battle Frontier, and awaken Rayquaza between Team Magma and Team Aqua."), ben::String("/roms/gba/Pokemon - Emerald Version (USA).gba"), ben::String("1F1C08FB"), ben::String("f3ae088181bf583e55daf962a9"), true, true, true, ben::String("in_progress"), static_cast<int64_t>(612LL)), db_catalog__make_game(ben::String("g-mfusion"), ben::String("Metroid Fusion"), ben::String("Game Boy Advance"), ben::String("52"), ben::String("2002"), ben::String("Nintendo R&D1"), ben::String("Nintendo"), ben::String("Action-Adventure"), ben::String("1"), ben::String("4.8"), ben::String("USA"), ben::String("E"), ben::String("Released"), ben::String("Samus investigates the BSL research station while hunted by the relentless X-mimic SA-X."), ben::String("/roms/gba/Metroid Fusion (USA).gba"), ben::String("6C75479C"), ben::String("ca028191e07882f709be8429da"), false, true, false, ben::String("completed"), static_cast<int64_t>(614LL)), db_catalog__make_game(ben::String("g-minish"), ben::String("The Legend of Zelda: The Minish Cap"), ben::String("Game Boy Advance"), ben::String("52"), ben::String("2004"), ben::String("Capcom"), ben::String("Nintendo"), ben::String("Action-Adventure"), ben::String("1"), ben::String("4.7"), ben::String("USA"), ben::String("E"), ben::String("Released"), ben::String("Shrink to Picori size with Ezlo to restore the Four Sword and defeat Vaati."), ben::String(""), ben::String("ABCE03A6"), ben::String("19a8670284c2c1343a4d7785b1"), false, false, false, ben::String("not_started"), static_cast<int64_t>(616LL)), db_catalog__make_game(ben::String("g-smb3"), ben::String("Super Mario Bros. 3"), ben::String("Nintendo Entertainment System"), ben::String("93"), ben::String("1988"), ben::String("Nintendo R&D4"), ben::String("Nintendo"), ben::String("Platform"), ben::String("1-2"), ben::String("4.9"), ben::String("USA"), ben::String("E"), ben::String("Released"), ben::String("Eight themed kingdoms, power-up suits, and airship boss stages in an NES platforming masterpiece."), ben::String("/roms/nes/Super Mario Bros. 3 (USA).nes"), ben::String("A03E7593"), ben::String("6bd518e85eb46a4252af07910f"), false, true, true, ben::String("completed"), static_cast<int64_t>(140LL)), db_catalog__make_game(ben::String("g-mm2"), ben::String("Mega Man 2"), ben::String("Nintendo Entertainment System"), ben::String("93"), ben::String("1988"), ben::String("Capcom"), ben::String("Capcom"), ben::String("Action"), ben::String("1"), ben::String("4.8"), ben::String("USA"), ben::String("E"), ben::String("Released"), ben::String("Battle eight Robot Masters and Dr. Wily's fortress armed with boss weapons and iconic chiptunes."), ben::String(""), ben::String("0FC3E469"), ben::String("1c3e268a4d70b9b0f8d8814a09"), false, false, false, ben::String("not_started"), static_cast<int64_t>(141LL)), db_catalog__make_game(ben::String("g-sonic2"), ben::String("Sonic the Hedgehog 2"), ben::String("Sega Genesis"), ben::String("150"), ben::String("1992"), ben::String("Sega Technical Institute"), ben::String("Sega"), ben::String("Platform"), ben::String("1-2"), ben::String("4.8"), ben::String("World"), ben::String("E"), ben::String("Released"), ben::String("Sonic and Tails race through Chemical Plant, Casino Night, and Death Egg Zone."), ben::String("/roms/genesis/Sonic the Hedgehog 2 (World).md"), ben::String("F9394E97"), ben::String("d3c30502579c3f1497436e2f7f"), false, true, false, ben::String("not_started"), static_cast<int64_t>(210LL)), db_catalog__make_game(ben::String("g-sor2"), ben::String("Streets of Rage 2"), ben::String("Sega Genesis"), ben::String("150"), ben::String("1992"), ben::String("Ancient / Sega"), ben::String("Sega"), ben::String("Beat 'em Up"), ben::String("1-2"), ben::String("4.8"), ben::String("USA"), ben::String("E"), ben::String("Released"), ben::String("Axel, Blaze, Skate, and Max fight through Mr. X's syndicate to Yuzo Koshiro's legendary soundtrack."), ben::String(""), ben::String("E0C66B77"), ben::String("605060b1c120d174393b6f7f5f"), false, false, false, ben::String("not_started"), static_cast<int64_t>(211LL)), db_catalog__make_game(ben::String("g-sf3"), ben::String("Street Fighter III: 3rd Strike"), ben::String("Arcade"), ben::String("15"), ben::String("1999"), ben::String("Capcom"), ben::String("Capcom"), ben::String("Fighting"), ben::String("1-2"), ben::String("4.9"), ben::String("USA"), ben::String("T"), ben::String("Released"), ben::String("Precision parry mechanics and fluid CPS-III pixel animation in Capcom's tournament classic."), ben::String("/roms/arcade/sfiii3.zip"), ben::String("9A8B7C6D"), ben::String("1234567890abcdef1234567890"), true, true, false, ben::String("in_progress"), static_cast<int64_t>(901LL)), db_catalog__make_game(ben::String("g-mslugx"), ben::String("Metal Slug X"), ben::String("Arcade"), ben::String("15"), ben::String("1999"), ben::String("SNK"), ben::String("SNK"), ben::String("Run and Gun"), ben::String("1-2"), ben::String("4.8"), ben::String("World"), ben::String("T"), ben::String("Released"), ben::String("Hand-drawn Neo Geo run-and-gun action across desert ruins, subways, and alien motherships."), ben::String(""), ben::String("44E8F1A2"), ben::String("abcdef1234567890abcdef1234"), false, false, false, ben::String("not_started"), static_cast<int64_t>(902LL)), db_catalog__make_game(ben::String("g-tetris"), ben::String("Tetris"), ben::String("Game Boy"), ben::String("51"), ben::String("1989"), ben::String("Bullet-Proof Software"), ben::String("Nintendo"), ben::String("Puzzle"), ben::String("1-2"), ben::String("4.8"), ben::String("World"), ben::String("E"), ben::String("Released"), ben::String("The timeless handheld block-stacking phenomenon with Korobeiniki and link-cable multiplayer."), ben::String("/roms/gb/Tetris (World).gb"), ben::String("46DF91AD"), ben::String("74591cc9501af93873f9a5d3eb"), false, true, false, ben::String("not_started"), static_cast<int64_t>(301LL)), db_catalog__make_game(ben::String("g-pokered"), ben::String("Pokemon Red Version"), ben::String("Game Boy"), ben::String("51"), ben::String("1996"), ben::String("Game Freak"), ben::String("Nintendo"), ben::String("Role-Playing"), ben::String("1-2"), ben::String("4.7"), ben::String("USA"), ben::String("E"), ben::String("Released"), ben::String("Begin in Pallet Town with Bulbasaur, Charmander, or Squirtle to complete the Kanto Pokédex."), ben::String(""), ben::String("9F7FDD53"), ben::String("ea9bcae617fdf159b045185467"), false, false, false, ben::String("not_started"), static_cast<int64_t>(302LL)));
}

ben::Array<PlatformItem> db_catalog__build_platforms_from_games(const ben::Array<GameItem>& games) {
  BEN_TRACE_FN("db_catalog__build_platforms_from_games", "src/db_catalog.ben", 270);
  BEN_TRACE_LINE(271);
  ben::Array<ben::String> seen;
  BEN_TRACE_LINE(272);
  ben::Array<PlatformItem> plats;
  BEN_TRACE_LINE(273);
  { auto __ben_iter = games;
  for (const auto& g : __ben_iter) {
    int64_t idx = (-static_cast<int64_t>(1LL));
    int64_t i = static_cast<int64_t>(0LL);
    while ((i < __ben_field_or_len(seen))) {
      if ((seen[i] == g.platform)) {
        idx = i;
        break;
      }
      i += static_cast<int64_t>(1LL);
    }
    if ((idx < static_cast<int64_t>(0LL))) {
      seen.push_back(g.platform);
      auto cols = db_catalog__platform_color(g.platform);
      plats.push_back(PlatformItem{g.platform_id, g.platform, db_catalog__platform_short_code(g.platform), static_cast<int64_t>(1LL), ben::get_idx<0>(cols), ben::get_idx<1>(cols), ben::get_idx<2>(cols)});
    } else {
      auto p = plats[idx];
      p.count = (ben::RsValue::field_or_count(p) + static_cast<int64_t>(1LL));
      plats.set(idx, p);
    }
  } }
  BEN_TRACE_LINE(297);
  return plats;
}

ben::String db_catalog__resolve_catalog_db_path(const ben::String& cli_db) {
  BEN_TRACE_FN("db_catalog__resolve_catalog_db_path", "src/db_catalog.ben", 299);
  BEN_TRACE_LINE(300);
  if (((!cli_db.empty()) && fs__path_exists(cli_db))) {
    return cli_db;
  }
  BEN_TRACE_LINE(302);
  auto env_db = env__get_env_or(ben::String("LUNCHPAIL_DATABASE"), ben::String(""));
  BEN_TRACE_LINE(303);
  if (((!env_db.empty()) && fs__path_exists(env_db))) {
    return env_db;
  }
  BEN_TRACE_LINE(305);
  auto home = env__get_env_or(ben::String("HOME"), ben::String("/tmp"));
  BEN_TRACE_LINE(306);
  auto cands = ben::make_arr_or_tup((ben::to_str(home) + ben::String("/.local/share/lunchpail/games.db")), ben::String("/home/ben/src/lunchpail-ben/db/games.db"), ben::String("/home/ben/src/lunchpail/db/games.db"), ben::String("/home/ben/src/lunchpail/build/lunchpail.db"));
  BEN_TRACE_LINE(312);
  { auto __ben_iter = cands;
  for (const auto& c : __ben_iter) {
    if (fs__path_exists(c)) {
      return c;
    }
  } }
  BEN_TRACE_LINE(315);
  return ben::String("");
}

ben::Array<GameItem> db_catalog__load_games_from_sqlite(const ben::String& db_path) {
  BEN_TRACE_FN("db_catalog__load_games_from_sqlite", "src/db_catalog.ben", 317);
  BEN_TRACE_LINE(318);
  if ((db_path.empty() || (!fs__path_exists(db_path)))) {
    return {};
  }
  BEN_TRACE_LINE(320);
  auto db = sqlite__open(db_path);
  BEN_TRACE_LINE(321);
  if ((!sqlite__is_open(db))) {
    return {};
  }
  BEN_TRACE_LINE(323);
  auto tbls = sqlite__query(db, ben::String("SELECT name FROM sqlite_master WHERE type='table' AND name='games'"));
  BEN_TRACE_LINE(324);
  if ((__ben_field_or_len(tbls) == static_cast<int64_t>(0LL))) {
    sqlite__close(db);
    return {};
  }
  BEN_TRACE_LINE(327);
  auto rows = sqlite__query(db, ben::String("SELECT g.id, g.title, p.name, CAST(g.platform_id AS TEXT), COALESCE(CAST(g.release_year AS TEXT),''), COALESCE(g.developer,''), COALESCE(g.publisher,''), COALESCE(g.genre,'Retro'), COALESCE(g.players,'1'), COALESCE(CAST(g.rating AS TEXT),'4.5'), COALESCE(g.region,'USA'), COALESCE(g.esrb,'E'), COALESCE(g.release_type,'Released'), COALESCE(g.description,''), COALESCE(g.libretro_crc32,''), COALESCE(g.libretro_sha1,''), COALESCE(g.launchbox_db_id,0) FROM games g JOIN platforms p ON g.platform_id = p.id WHERE g.title != '' AND p.name IN ('Super Nintendo Entertainment System','Nintendo 64','Nintendo Entertainment System','Sony Playstation','Game Boy Advance','Arcade','Sega Genesis','Game Boy') LIMIT 48"));
  BEN_TRACE_LINE(328);
  sqlite__close(db);
  BEN_TRACE_LINE(329);
  ben::Array<GameItem> out;
  BEN_TRACE_LINE(330);
  int64_t idx = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(331);
  { auto __ben_iter = rows;
  for (const auto& r : __ben_iter) {
    if ((__ben_field_or_len(r) >= static_cast<int64_t>(17LL))) {
      auto lbid = string__parse_i64(r[static_cast<int64_t>(16LL)], static_cast<int64_t>(0LL));
      auto inst = ((idx % static_cast<int64_t>(3LL)) == static_cast<int64_t>(0LL));
      auto fav = ((idx % static_cast<int64_t>(5LL)) == static_cast<int64_t>(0LL));
      auto rec = ((idx % static_cast<int64_t>(4LL)) == static_cast<int64_t>(0LL));
      auto desc = r[static_cast<int64_t>(13LL)];
      if (desc.empty()) {
        desc = (ben::String("Canonical catalog entry for ") + ben::to_str(ben::get_idx<1>(r)) + ben::String(" (") + ben::to_str(ben::get_idx<2>(r)) + ben::String(")."));
      }
      out.push_back(db_catalog__make_game(ben::get_idx<0>(r), ben::get_idx<1>(r), ben::get_idx<2>(r), ben::get_idx<3>(r), ben::get_idx<4>(r), ben::get_idx<5>(r), r[static_cast<int64_t>(6LL)], r[static_cast<int64_t>(7LL)], r[static_cast<int64_t>(8LL)], r[static_cast<int64_t>(9LL)], r[static_cast<int64_t>(10LL)], r[static_cast<int64_t>(11LL)], r[static_cast<int64_t>(12LL)], desc, ben::String(""), r[static_cast<int64_t>(14LL)], r[static_cast<int64_t>(15LL)], fav, inst, rec, ben::String("not_started"), lbid));
      idx += static_cast<int64_t>(1LL);
    }
  } }
  BEN_TRACE_LINE(342);
  return out;
}

ben::Array<int64_t> db_catalog__query_catalog_totals(const ben::String& db_path) {
  BEN_TRACE_FN("db_catalog__query_catalog_totals", "src/db_catalog.ben", 344);
  BEN_TRACE_LINE(345);
  if ((db_path.empty() || (!fs__path_exists(db_path)))) {
    return ben::make_arr_or_tup(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
  }
  BEN_TRACE_LINE(347);
  auto db = sqlite__open(db_path);
  BEN_TRACE_LINE(348);
  if ((!sqlite__is_open(db))) {
    return ben::make_arr_or_tup(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
  }
  BEN_TRACE_LINE(350);
  auto tbls = sqlite__query(db, ben::String("SELECT name FROM sqlite_master WHERE type='table' AND name='games'"));
  BEN_TRACE_LINE(351);
  if ((__ben_field_or_len(tbls) == static_cast<int64_t>(0LL))) {
    sqlite__close(db);
    return ben::make_arr_or_tup(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
  }
  BEN_TRACE_LINE(354);
  auto g_cnt = sqlite__query(db, ben::String("SELECT count(*) FROM games"));
  BEN_TRACE_LINE(355);
  auto p_cnt = sqlite__query(db, ben::String("SELECT count(*) FROM platforms"));
  BEN_TRACE_LINE(356);
  sqlite__close(db);
  BEN_TRACE_LINE(357);
  int64_t gn = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(358);
  int64_t pn = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(359);
  if (((__ben_field_or_len(g_cnt) > static_cast<int64_t>(0LL)) && (__ben_field_or_len(ben::get_idx<0>(g_cnt)) > static_cast<int64_t>(0LL)))) {
    gn = string__parse_i64(ben::get_idx<0>(ben::get_idx<0>(g_cnt)), static_cast<int64_t>(0LL));
  }
  BEN_TRACE_LINE(361);
  if (((__ben_field_or_len(p_cnt) > static_cast<int64_t>(0LL)) && (__ben_field_or_len(ben::get_idx<0>(p_cnt)) > static_cast<int64_t>(0LL)))) {
    pn = string__parse_i64(ben::get_idx<0>(ben::get_idx<0>(p_cnt)), static_cast<int64_t>(0LL));
  }
  BEN_TRACE_LINE(363);
  return ben::make_arr_or_tup(gn, pn);
}

int64_t db_catalog__count_favorites(const ben::Array<GameItem>& games) {
  BEN_TRACE_FN("db_catalog__count_favorites", "src/db_catalog.ben", 365);
  BEN_TRACE_LINE(366);
  int64_t n = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(367);
  { auto __ben_iter = games;
  for (const auto& g : __ben_iter) {
    if (g.favorite) {
      n += static_cast<int64_t>(1LL);
    }
  } }
  BEN_TRACE_LINE(370);
  return n;
}

int64_t db_catalog__count_recent(const ben::Array<GameItem>& games) {
  BEN_TRACE_FN("db_catalog__count_recent", "src/db_catalog.ben", 372);
  BEN_TRACE_LINE(373);
  int64_t n = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(374);
  { auto __ben_iter = games;
  for (const auto& g : __ben_iter) {
    if (g.recent) {
      n += static_cast<int64_t>(1LL);
    }
  } }
  BEN_TRACE_LINE(377);
  return n;
}

AppState db_catalog__init_app_state(const ben::String& cli_db, const ben::String& state_db, bool start_couch, bool start_settings) {
  BEN_TRACE_FN("db_catalog__init_app_state", "src/db_catalog.ben", 379);
  BEN_TRACE_LINE(380);
  auto resolved_db = db_catalog__resolve_catalog_db_path(cli_db);
  BEN_TRACE_LINE(381);
  auto games = db_catalog__curated_games();
  BEN_TRACE_LINE(382);
  int64_t tot_games = __ben_field_or_len(games);
  BEN_TRACE_LINE(383);
  int64_t tot_plats = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(384);
  auto db_games = db_catalog__load_games_from_sqlite(resolved_db);
  BEN_TRACE_LINE(385);
  if ((__ben_field_or_len(db_games) > static_cast<int64_t>(0LL))) {
    { auto __ben_iter = db_games;
    for (const auto& dg : __ben_iter) {
      auto dup = false;
      { auto __ben_iter = games;
      for (const auto& cg : __ben_iter) {
        if (((cg.title == dg.title) && (cg.platform == dg.platform))) {
          dup = true;
          break;
        }
      } }
      if (((!dup) && (__ben_field_or_len(games) < static_cast<int64_t>(48LL)))) {
        games.push_back(dg);
      }
    } }
    auto totals = db_catalog__query_catalog_totals(resolved_db);
    if ((ben::get_idx<0>(totals) > static_cast<int64_t>(0LL))) {
      tot_games = ben::get_idx<0>(totals);
      tot_plats = ben::get_idx<1>(totals);
    }
  }
  BEN_TRACE_LINE(399);
  auto plats = db_catalog__build_platforms_from_games(games);
  BEN_TRACE_LINE(400);
  if ((tot_plats == static_cast<int64_t>(0LL))) {
    tot_plats = __ben_field_or_len(plats);
  }
  BEN_TRACE_LINE(403);
  auto sdb = state_db;
  BEN_TRACE_LINE(404);
  if (sdb.empty()) {
    sdb = db_catalog__default_state_db_path();
  }
  BEN_TRACE_LINE(407);
  auto initial_screen = ben::String("library");
  BEN_TRACE_LINE(408);
  if (start_couch) {
    initial_screen = ben::String("couch");
  } else {
    if (start_settings) {
      initial_screen = ben::String("settings");
    }
  }
  BEN_TRACE_LINE(413);
  auto first_gid = ben::String("");
  BEN_TRACE_LINE(414);
  if ((__ben_field_or_len(games) > static_cast<int64_t>(0LL))) {
    first_gid = ben::get_idx<0>(games).id;
  }
  BEN_TRACE_LINE(417);
  auto status = (ben::String("Ready — ") + ben::to_str(tot_games) + ben::String(" games across ") + ben::to_str(tot_plats) + ben::String(" platforms"));
  BEN_TRACE_LINE(418);
  if ((!resolved_db.empty())) {
    status = (ben::String("Ready — ") + ben::to_str(tot_games) + ben::String(" catalog games (") + ben::to_str(tot_plats) + ben::String(" platforms) · ") + ben::to_str(resolved_db));
  }
  BEN_TRACE_LINE(421);
  return AppState{static_cast<int64_t>(1200LL), static_cast<int64_t>(740LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), true, true, ben::String("grid"), ben::move(initial_screen), ben::String("coverflow"), static_cast<int64_t>(2LL), ben::String("general"), ben::String("overview"), ben::String("mapping"), ben::String(""), ben::String(""), ben::String(""), ben::String(""), ben::String(""), ben::String(""), ben::String(""), ben::move(first_gid), ben::String(""), ben::String(""), true, false, false, ben::String("title"), false, false, false, false, ben::String(""), false, ben::String("Qwen2.5-7B-Instruct-Q4_K_M"), true, ben::String("http://127.0.0.1:8080"), true, ben::String("S3 / WebDAV Vault"), true, ben::String("ben"), ben::String("Orionsangel Arcade"), ben::String("crt/crt-geom.glslp"), ben::String("brawler64"), static_cast<int64_t>(1LL), true, ben::move(status), ben::String(""), ben::String(""), ben::move(resolved_db), ben::move(sdb), tot_games, tot_plats, ben::move(plats), ben::move(games), ben::make_arr_or_tup(CollectionItem{ben::String("col-16bit"), ben::String("16-Bit Essentials"), ben::String("manual"), static_cast<int64_t>(8LL)}, CollectionItem{ben::String("col-rpg"), ben::String("Cozy JRPGs"), ben::String("smart"), static_cast<int64_t>(5LL)}, CollectionItem{ben::String("col-couch"), ben::String("4-Player Couch Party"), ben::String("smart"), static_cast<int64_t>(4LL)}), ben::make_arr_or_tup(DownloadJobItem{ben::String("dl-1"), ben::String("Chrono Trigger (USA) [Rev A]"), ben::String("Super Nintendo"), ben::String("Minerva"), ben::String("completed"), static_cast<int64_t>(100LL), ben::String("4.0 MiB"), ben::String("Chrono Trigger (USA).sfc")}, DownloadJobItem{ben::String("dl-2"), ben::String("Super Metroid (Japan, USA)"), ben::String("Super Nintendo"), ben::String("Minerva"), ben::String("completed"), static_cast<int64_t>(100LL), ben::String("3.0 MiB"), ben::String("Super Metroid (Japan, USA).sfc")}, DownloadJobItem{ben::String("dl-3"), ben::String("EarthBound (USA) — Manual & Box"), ben::String("Super Nintendo"), ben::String("qBittorrent"), ben::String("downloading"), static_cast<int64_t>(68LL), ben::String("14.2 MiB"), ben::String("EarthBound (USA).sfc")}), ben::make_arr_or_tup(PatchItem{ben::String("pat-1"), ben::String("Chrono Trigger: Complete+ Bugfix"), ben::String("BPS"), ben::String("RodMerida"), ben::String("2.4"), ben::String("Chrono Trigger (USA).sfc"), false}, PatchItem{ben::String("pat-2"), ben::String("Super Metroid: Redux Widescreen"), ben::String("IPS"), ben::String("ShadowOne333"), ben::String("1.6"), ben::String("Super Metroid (Japan, USA).sfc"), true}, PatchItem{ben::String("pat-3"), ben::String("Mother 3 / EarthBound Localization"), ben::String("UPS"), ben::String("Tomato"), ben::String("1.3"), ben::String("EarthBound (USA).sfc"), false}), ben::make_arr_or_tup(AchievementItem{ben::String("ra-1"), ben::String("Yoshi's Island Clear"), ben::String("Complete Yoshi's Island 2 without losing a life"), static_cast<int64_t>(10LL), true}, AchievementItem{ben::String("ra-2"), ben::String("Star Road Explorer"), ben::String("Discover the secret exit in Donut Plains 1"), static_cast<int64_t>(25LL), true}, AchievementItem{ben::String("ra-3"), ben::String("96 Exits Master"), ben::String("Unlock every secret exit across Dinosaur Land"), static_cast<int64_t>(50LL), false}), ben::make_arr_or_tup(EmulatorItem{ben::String("retroarch"), ben::String("RetroArch (libretro)"), ben::String("NES · SNES · N64 · PS1 · GBA · Arcade"), ben::String("1.19.1"), true, ben::String("crt/crt-geom.glslp"), ben::String("Orionsangel")}, EmulatorItem{ben::String("dolphin"), ben::String("Dolphin Emulator"), ben::String("GameCube · Wii"), ben::String("2409"), true, ben::String("none"), ben::String("None")}, EmulatorItem{ben::String("duckstation"), ben::String("DuckStation"), ben::String("Sony PlayStation"), ben::String("0.1-7840"), true, ben::String("crt/lottes"), ben::String("PS1 CRT")}, EmulatorItem{ben::String("pcsx2"), ben::String("PCSX2"), ben::String("Sony PlayStation 2"), ben::String("2.2.0"), true, ben::String("none"), ben::String("None")}, EmulatorItem{ben::String("mgba"), ben::String("mGBA Standalone"), ben::String("Game Boy · GBC · GBA"), ben::String("0.10.3"), true, ben::String("handheld/lcd-grid-v2"), ben::String("GBA Slate")}, EmulatorItem{ben::String("mame"), ben::String("MAME / FBNeo"), ben::String("Arcade · Neo Geo · CPS-III"), ben::String("0.270"), false, ben::String("crt/crt-royale"), ben::String("Arcade Cabinet")}), ben::make_arr_or_tup(FirmwareItem{ben::String("Sony PlayStation"), ben::String("scph5501.bin"), ben::String("8dd7d5296a650fac7319bce665a6a53c"), true, true}, FirmwareItem{ben::String("Game Boy Advance"), ben::String("gba_bios.bin"), ben::String("fd2547724b505f487e6dcb29ec2ecff3"), true, false}, FirmwareItem{ben::String("Sega Saturn"), ben::String("sega_101.bin"), ben::String("85ec9ca47d8f6807718151cbcca8b964"), false, true}, FirmwareItem{ben::String("Nintendo DS"), ben::String("bios7.bin"), ben::String("df692a80a5b1bc90728bc3dfc76cd948"), true, true}), [&]() { auto _v0 = AssistantMessage{ben::String("assistant"), ben::String("Ready! Ask for game recommendations, translation patches, or launch status.")}; ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()};
}

ben::Array<GameItem> db_catalog__filtered_games(const AppState& s) {
  BEN_TRACE_FN("db_catalog__filtered_games", "src/db_catalog.ben", 516);
  BEN_TRACE_LINE(517);
  auto q = s.search_query.trim().to_lower();
  BEN_TRACE_LINE(518);
  ben::Array<GameItem> out;
  BEN_TRACE_LINE(519);
  { auto __ben_iter = s.games;
  for (const auto& g : __ben_iter) {
    if (((!s.selected_platform.empty()) && (g.platform != s.selected_platform))) {
      continue;
    }
    if (((s.selected_collection == ben::String("favorites")) && (!g.favorite))) {
      continue;
    }
    if (((s.selected_collection == ben::String("recent")) && (!g.recent))) {
      continue;
    }
    if ((s.installed_only && (!g.installed))) {
      continue;
    }
    if (((!s.filter_region.empty()) && (!ben::contains_any(g.region, s.filter_region)))) {
      continue;
    }
    if ((!s.alpha_filter.empty())) {
      auto first = ben::ben_slice(g.title, static_cast<int64_t>(0LL), static_cast<int64_t>(1LL)).to_upper();
      if ((s.alpha_filter == ben::String("#"))) {
        if (((first >= ben::String("A")) && (first <= ben::String("Z")))) {
          continue;
        }
      } else {
        if ((first != s.alpha_filter)) {
          continue;
        }
      }
    }
    if ((!q.empty())) {
      auto t_lo = g.title.to_lower();
      auto p_lo = g.platform.to_lower();
      auto gen_lo = g.genre.to_lower();
      auto dev_lo = g.developer.to_lower();
      if (((((!ben::contains_any(t_lo, q)) && (!ben::contains_any(p_lo, q))) && (!ben::contains_any(gen_lo, q))) && (!ben::contains_any(dev_lo, q)))) {
        continue;
      }
    }
    out.push_back(g);
  } }
  BEN_TRACE_LINE(545);
  return out;
}

GameItem db_catalog__find_selected_game(const AppState& s) {
  BEN_TRACE_FN("db_catalog__find_selected_game", "src/db_catalog.ben", 547);
  BEN_TRACE_LINE(548);
  { auto __ben_iter = s.games;
  for (const auto& g : __ben_iter) {
    if ((g.id == s.selected_game_id)) {
      return g;
    }
  } }
  BEN_TRACE_LINE(551);
  if ((__ben_field_or_len(s.games) > static_cast<int64_t>(0LL))) {
    return ben::get_idx<0>(s.games);
  }
  BEN_TRACE_LINE(553);
  return db_catalog__make_game(ben::String(""), ben::String("No Game Selected"), ben::String(""), ben::String(""), ben::String(""), ben::String(""), ben::String(""), ben::String(""), ben::String(""), ben::String(""), ben::String(""), ben::String(""), ben::String(""), ben::String(""), ben::String(""), ben::String(""), ben::String(""), false, false, false, ben::String("not_started"), static_cast<int64_t>(0LL));
}

void db_catalog__toggle_favorite(AppState& s, const ben::String& gid) {
  BEN_TRACE_FN("db_catalog__toggle_favorite", "src/db_catalog.ben", 555);
  BEN_TRACE_LINE(556);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(557);
  while ((i < __ben_field_or_len(s.games))) {
    auto g = s.games[i];
    if ((g.id == gid)) {
      g.favorite = (!g.favorite);
      s.games.set(i, g);
      if (g.favorite) {
        s.toast_msg = (ben::String("Added ") + ben::to_str(g.title) + ben::String(" to Favorites"));
      } else {
        s.toast_msg = (ben::String("Removed ") + ben::to_str(g.title) + ben::String(" from Favorites"));
      }
      break;
    }
    i += static_cast<int64_t>(1LL);
  }
}

void db_catalog__toggle_installed(AppState& s, const ben::String& gid) {
  BEN_TRACE_FN("db_catalog__toggle_installed", "src/db_catalog.ben", 569);
  BEN_TRACE_LINE(570);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(571);
  while ((i < __ben_field_or_len(s.games))) {
    auto g = s.games[i];
    if ((g.id == gid)) {
      g.installed = true;
      g.recent = true;
      s.games.set(i, g);
      s.toast_msg = (ben::String("Launched ") + ben::to_str(g.title) + ben::String(" (") + ben::to_str(g.platform) + ben::String(")"));
      break;
    }
    i += static_cast<int64_t>(1LL);
  }
}

