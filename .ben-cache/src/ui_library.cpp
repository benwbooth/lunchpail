#include "ben_common.hpp"

El ui_library__build_top_bar(const AppState& s) {
  BEN_TRACE_FN("ui_library__build_top_bar", "src/ui_library.ben", 7);
  BEN_TRACE_LINE(8);
  auto sb_btn = ui_theme__lp_btn(ben::String("☰"), ben::String("toggle:sidebar"), static_cast<int64_t>(32LL), static_cast<int64_t>(30LL), s.sidebar_visible, false, static_cast<int64_t>(4LL), static_cast<int64_t>(13LL), true);
  BEN_TRACE_LINE(9);
  auto det_btn = ui_theme__lp_btn(ben::String("Info"), ben::String("toggle:details"), static_cast<int64_t>(44LL), static_cast<int64_t>(30LL), s.details_visible, false, static_cast<int64_t>(6LL), static_cast<int64_t>(11LL), true);
  BEN_TRACE_LINE(11);
  auto brand_badge = ui__Card(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(32LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL), static_cast<int64_t>(8LL), ui_theme__c_amber(), ui_theme__c_amber(), ben::String("nav:library"), [&]() { auto _v0 = ui__Label(ben::String(""), static_cast<int64_t>(14LL), true, false, static_cast<int64_t>(32LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), ui__rgb(static_cast<int64_t>(16LL), static_cast<int64_t>(20LL), static_cast<int64_t>(28LL)), ben::String("brand:badge")); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }());
  BEN_TRACE_LINE(14);
  auto brand_txt = ui__Column(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(140LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::make_arr_or_tup(ui__Label(ben::String("LUNCHPAIL"), static_cast<int64_t>(13LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), ui_theme__c_ink(), ben::String("")), ui__Label(ben::String("PLAY WITHOUT FRICTION"), static_cast<int64_t>(8LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(12LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), ui_theme__c_muted(), ben::String(""))));
  BEN_TRACE_LINE(19);
  auto search_box = ui__TextField(s.search_query, ben::String("Search games, platforms, genres..."), (s.focus_field == ben::String("search")), static_cast<int64_t>(240LL), ben::String("focus:search"), ben::String(""), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(21);
  auto asst_lbl = ui_theme__sel_str(s.assistant_open, ben::String("Assistant · On"), ben::String("Assistant · Off"));
  BEN_TRACE_LINE(22);
  auto asst_btn = ui_theme__lp_btn(asst_lbl, ben::String("toggle:assistant"), static_cast<int64_t>(0LL), static_cast<int64_t>(30LL), s.assistant_open, false, static_cast<int64_t>(10LL), static_cast<int64_t>(11LL), true);
  BEN_TRACE_LINE(23);
  auto couch_btn = ui_theme__lp_btn(ben::String("Couch"), ben::String("nav:couch"), static_cast<int64_t>(0LL), static_cast<int64_t>(30LL), (s.active_screen == ben::String("couch")), false, static_cast<int64_t>(10LL), static_cast<int64_t>(11LL), true);
  BEN_TRACE_LINE(24);
  auto ctrl_btn = ui_theme__lp_btn(ben::String("Pad"), ben::String("nav:controllers"), static_cast<int64_t>(42LL), static_cast<int64_t>(30LL), (s.active_screen == ben::String("controllers")), false, static_cast<int64_t>(6LL), static_cast<int64_t>(11LL), true);
  BEN_TRACE_LINE(25);
  auto dl_btn = ui_theme__lp_btn((ben::String("↓ ") + ben::to_str(__ben_field_or_len(s.downloads))), ben::String("nav:downloads"), static_cast<int64_t>(46LL), static_cast<int64_t>(30LL), (s.active_screen == ben::String("downloads")), false, static_cast<int64_t>(8LL), static_cast<int64_t>(11LL), true);
  BEN_TRACE_LINE(26);
  auto bell_btn = ui_theme__lp_btn(ben::String("Inbox 2"), ben::String("popup:notifications"), static_cast<int64_t>(62LL), static_cast<int64_t>(30LL), (s.active_popup == ben::String("notifications")), false, static_cast<int64_t>(8LL), static_cast<int64_t>(11LL), true);
  BEN_TRACE_LINE(27);
  auto set_btn = ui_theme__lp_btn(ben::String("Prefs"), ben::String("nav:settings"), static_cast<int64_t>(48LL), static_cast<int64_t>(30LL), (s.active_screen == ben::String("settings")), false, static_cast<int64_t>(6LL), static_cast<int64_t>(11LL), true);
  BEN_TRACE_LINE(28);
  auto ref_btn = ui_theme__lp_btn(ben::String("↻"), ben::String("action:refresh"), static_cast<int64_t>(32LL), static_cast<int64_t>(30LL), false, false, static_cast<int64_t>(4LL), static_cast<int64_t>(14LL), true);
  BEN_TRACE_LINE(30);
  return ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(10LL), static_cast<int64_t>(48LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), true, ui_theme__c_bg(), ben::String(""), ben::make_arr_or_tup(ben::move(sb_btn), ben::move(brand_badge), ben::move(brand_txt), ui__Spacer(static_cast<int64_t>(1LL)), ben::move(search_box), ui__Spacer(static_cast<int64_t>(1LL)), ben::move(det_btn), ben::move(asst_btn), ben::move(couch_btn), ben::move(ctrl_btn), ben::move(dl_btn), ben::move(bell_btn), ben::move(set_btn), ben::move(ref_btn), ui__ChromeButtons()));
}

El ui_library__build_sidebar(const AppState& s) {
  BEN_TRACE_FN("ui_library__build_sidebar", "src/ui_library.ben", 48);
  BEN_TRACE_LINE(49);
  auto fav_cnt = db_catalog__count_favorites(s.games);
  BEN_TRACE_LINE(50);
  auto rec_cnt = db_catalog__count_recent(s.games);
  BEN_TRACE_LINE(52);
  auto lib_active = (((s.active_screen == ben::String("library")) && s.selected_platform.empty()) && s.selected_collection.empty());
  BEN_TRACE_LINE(53);
  auto fav_active = ((s.active_screen == ben::String("library")) && (s.selected_collection == ben::String("favorites")));
  BEN_TRACE_LINE(54);
  auto rec_active = ((s.active_screen == ben::String("library")) && (s.selected_collection == ben::String("recent")));
  BEN_TRACE_LINE(56);
  ben::Array<El> plat_rows;
  BEN_TRACE_LINE(57);
  plat_rows.push_back(ui_theme__lp_sidebar_row(ben::String("▪"), ben::String("All Games"), ben::to_str(s.total_catalog_games), ben::String("plat:"), lib_active, ui__rgb(static_cast<int64_t>(255LL), static_cast<int64_t>(180LL), static_cast<int64_t>(84LL)), false));
  BEN_TRACE_LINE(59);
  auto pq = s.platform_search.trim().to_lower();
  BEN_TRACE_LINE(60);
  { auto __ben_iter = s.platforms;
  for (const auto& p : __ben_iter) {
    if ((((!pq.empty()) && (!ben::contains_any(p.name.to_lower(), pq))) && (!ben::contains_any(p.short_name.to_lower(), pq)))) {
      continue;
    }
    auto is_sel = ((s.active_screen == ben::String("library")) && (s.selected_platform == p.name));
    auto pcol = ui__rgb(p.color_r, p.color_g, p.color_b);
    plat_rows.push_back(ui_theme__lp_sidebar_row(ben::String(""), p.name, ben::to_str(ben::RsValue::field_or_count(p)), (ben::String("plat:") + ben::to_str(p.name)), is_sel, pcol, true));
  } }
  BEN_TRACE_LINE(67);
  auto media_card = ui__Card(static_cast<int64_t>(10LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(10LL), ui_theme__c_bg(), ui_theme__c_line(), ben::String("nav:downloads"), ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("MEDIA DOWNLOADS"), static_cast<int64_t>(9LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), ui_theme__c_ink(), ben::String("")), ui__Label(ben::String("idle"), static_cast<int64_t>(9LL), false, true, static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), ui_theme__c_muted(), ben::String("")))), ui__Label(ben::String("Automatic media ready"), static_cast<int64_t>(11LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(15LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), ui_theme__c_muted(), ben::String("")), ui__Label((ben::to_str(__ben_field_or_len(s.downloads)) + ben::String(" queued · 0 errors")), static_cast<int64_t>(10LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), ui_theme__c_muted(), ben::String(""))));
  BEN_TRACE_LINE(76);
  return ui__Card(static_cast<int64_t>(10LL), static_cast<int64_t>(8LL), static_cast<int64_t>(242LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), ui_theme__c_panel(), ui_theme__c_line(), ben::String(""), ben::make_arr_or_tup(ui_theme__lp_sidebar_row(ben::String("☰"), ben::String("Library"), ben::String(""), ben::String("nav:library"), lib_active, ui__rgb(static_cast<int64_t>(255LL), static_cast<int64_t>(180LL), static_cast<int64_t>(84LL)), false), ui__Row(static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("COLLECTIONS"), static_cast<int64_t>(10LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), ui_theme__c_muted(), ben::String("")), ui_theme__lp_pill(ben::String("+"), ben::String("nav:settings"), static_cast<int64_t>(24LL), static_cast<int64_t>(18LL), false, ui__rgb(static_cast<int64_t>(255LL), static_cast<int64_t>(180LL), static_cast<int64_t>(84LL)), static_cast<int64_t>(0LL)), ui_theme__lp_pill(ben::String("…"), ben::String("popup:view"), static_cast<int64_t>(24LL), static_cast<int64_t>(18LL), false, ui__rgb(static_cast<int64_t>(255LL), static_cast<int64_t>(180LL), static_cast<int64_t>(84LL)), static_cast<int64_t>(0LL)))), ui_theme__lp_sidebar_row(ben::String("☆"), ben::String("Favorites"), ben::to_str(fav_cnt), ben::String("col:favorites"), fav_active, ui__rgb(static_cast<int64_t>(255LL), static_cast<int64_t>(180LL), static_cast<int64_t>(84LL)), false), ui_theme__lp_sidebar_row(ben::String("↻"), ben::String("Recently Played"), ben::to_str(rec_cnt), ben::String("col:recent"), rec_active, ui__rgb(static_cast<int64_t>(255LL), static_cast<int64_t>(180LL), static_cast<int64_t>(84LL)), false), ui__Row(static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("PLATFORMS"), static_cast<int64_t>(10LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), ui_theme__c_muted(), ben::String("")), ui__Label(ben::to_str(s.total_catalog_platforms), static_cast<int64_t>(10LL), false, true, static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), ui_theme__c_muted(), ben::String("")))), ui__TextField(s.platform_search, ben::String("Find a platform"), (s.focus_field == ben::String("platform_search")), static_cast<int64_t>(218LL), ben::String("focus:platform_search"), ben::String(""), static_cast<int64_t>(0LL)), ui__Scroll(s.sidebar_scroll_y, static_cast<int64_t>(0LL), static_cast<int64_t>(4LL), static_cast<int64_t>(1LL), plat_rows), ben::move(media_card)));
}

El ui_library__build_game_card(const GameItem& g, bool selected) {
  BEN_TRACE_FN("ui_library__build_game_card", "src/ui_library.ben", 94);
  BEN_TRACE_LINE(95);
  auto cols = db_catalog__platform_color(g.platform);
  BEN_TRACE_LINE(96);
  auto p_col = ui__rgb(ben::get_idx<0>(cols), ben::get_idx<1>(cols), ben::get_idx<2>(cols));
  BEN_TRACE_LINE(97);
  auto short_code = db_catalog__platform_short_code(g.platform);
  BEN_TRACE_LINE(99);
  auto bd = ui_theme__sel_col(selected, ui_theme__c_amber(), ui_theme__c_line());
  BEN_TRACE_LINE(100);
  auto bg = ui_theme__sel_col(selected, ui__rgb(static_cast<int64_t>(24LL), static_cast<int64_t>(34LL), static_cast<int64_t>(52LL)), ui_theme__c_card());
  BEN_TRACE_LINE(101);
  auto fav_badge = ui_theme__sel_str(g.favorite, ben::String("★"), ben::String("☆"));
  BEN_TRACE_LINE(102);
  auto fav_col = ui_theme__sel_col(g.favorite, ui_theme__c_amber(), ui_theme__c_muted());
  BEN_TRACE_LINE(103);
  auto inst_txt = ui_theme__sel_str(g.installed, ben::String("Ready"), ben::String("Get"));
  BEN_TRACE_LINE(104);
  auto inst_col = ui_theme__sel_col(g.installed, ui_theme__c_green(), ui_theme__c_muted());
  BEN_TRACE_LINE(106);
  auto cover_art = ui__Card(static_cast<int64_t>(10LL), static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(152LL), static_cast<int64_t>(0LL), static_cast<int64_t>(10LL), ui__rgb(static_cast<int64_t>(16LL), static_cast<int64_t>(23LL), static_cast<int64_t>(36LL)), p_col, (ben::String("game:select:") + ben::to_str(g.id)), ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui_theme__lp_pill(short_code, ben::String(""), static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), true, p_col, static_cast<int64_t>(10LL)), ui__Spacer(static_cast<int64_t>(1LL)), ui__Label(fav_badge, static_cast<int64_t>(13LL), true, false, static_cast<int64_t>(18LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), fav_col, (ben::String("game:fav:") + ben::to_str(g.id))))), ui__Spacer(static_cast<int64_t>(1LL)), ui__Label(g.title, static_cast<int64_t>(13LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), ui_theme__c_ink(), ben::String("")), ui__Label(g.developer, static_cast<int64_t>(10LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), ui_theme__c_muted(), ben::String("")), ui__Row(static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), true, p_col, ben::String(""), {})));
  BEN_TRACE_LINE(118);
  return ui__Card(static_cast<int64_t>(8LL), static_cast<int64_t>(6LL), static_cast<int64_t>(192LL), static_cast<int64_t>(232LL), static_cast<int64_t>(0LL), static_cast<int64_t>(12LL), bg, bd, (ben::String("game:select:") + ben::to_str(g.id)), ben::make_arr_or_tup(ben::move(cover_art), ui__Label(g.title, static_cast<int64_t>(12LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), ui_theme__c_ink(), ben::String("")), ui__Row(static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label((ben::to_str(g.year) + ben::String(" · ") + ben::to_str(g.genre)), static_cast<int64_t>(10LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(15LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), ui_theme__c_muted(), ben::String("")), ui__Label(inst_txt, static_cast<int64_t>(10LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(15LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), inst_col, ben::String(""))))));
}

El ui_library__build_game_list_row(const GameItem& g, bool selected) {
  BEN_TRACE_FN("ui_library__build_game_list_row", "src/ui_library.ben", 127);
  BEN_TRACE_LINE(128);
  auto bd = ui_theme__sel_col(selected, ui_theme__c_amber(), ui_theme__c_line());
  BEN_TRACE_LINE(129);
  auto bg = ui_theme__sel_col(selected, ui__rgb(static_cast<int64_t>(24LL), static_cast<int64_t>(34LL), static_cast<int64_t>(52LL)), ui_theme__c_panel());
  BEN_TRACE_LINE(130);
  auto inst_txt = ui_theme__sel_str(g.installed, ben::String("Installed"), ben::String("Catalog"));
  BEN_TRACE_LINE(131);
  auto inst_col = ui_theme__sel_col(g.installed, ui_theme__c_green(), ui_theme__c_muted());
  BEN_TRACE_LINE(132);
  auto fav_txt = ui_theme__sel_str(g.favorite, ben::String("★"), ben::String("☆"));
  BEN_TRACE_LINE(133);
  auto fav_col = ui_theme__sel_col(g.favorite, ui_theme__c_amber(), ui_theme__c_muted());
  BEN_TRACE_LINE(135);
  return ui__Card(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(40LL), static_cast<int64_t>(0LL), static_cast<int64_t>(8LL), bg, bd, (ben::String("game:select:") + ben::to_str(g.id)), [&]() { auto _v0 = ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(fav_txt, static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(18LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), fav_col, (ben::String("game:fav:") + ben::to_str(g.id))), ui__Label(g.title, static_cast<int64_t>(12LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), ui_theme__c_ink(), ben::String("")), ui__Label(db_catalog__platform_short_code(g.platform), static_cast<int64_t>(11LL), false, true, static_cast<int64_t>(64LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), ui_theme__c_teal(), ben::String("")), ui__Label(g.genre, static_cast<int64_t>(11LL), false, false, static_cast<int64_t>(110LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), ui_theme__c_muted(), ben::String("")), ui__Label(g.year, static_cast<int64_t>(11LL), false, true, static_cast<int64_t>(46LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), ui_theme__c_muted(), ben::String("")), ui__Label(inst_txt, static_cast<int64_t>(11LL), true, false, static_cast<int64_t>(72LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), inst_col, ben::String("")))); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }());
}

El ui_library__build_alphabet_rail(const AppState& s) {
  BEN_TRACE_FN("ui_library__build_alphabet_rail", "src/ui_library.ben", 146);
  BEN_TRACE_LINE(147);
  auto letters = ben::make_arr_or_tup(ben::String("#"), ben::String("A"), ben::String("B"), ben::String("C"), ben::String("D"), ben::String("E"), ben::String("F"), ben::String("G"), ben::String("H"), ben::String("L"), ben::String("M"), ben::String("P"), ben::String("S"), ben::String("T"), ben::String("Z"));
  BEN_TRACE_LINE(148);
  ben::Array<El> pills;
  BEN_TRACE_LINE(149);
  { auto __ben_iter = letters;
  for (const auto& ch : __ben_iter) {
    auto is_a = (s.alpha_filter == ch);
    auto fg = ui_theme__sel_col(is_a, ui_theme__c_amber(), ui_theme__c_muted());
    auto bg = ui_theme__sel_col(is_a, ui_theme__c_amber_tint(), ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)));
    pills.push_back(ui__Button(ch, static_cast<int64_t>(22LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(6LL), static_cast<int64_t>(10LL), true, false, true, true, bg, true, fg, (ben::String("alpha:") + ben::to_str(ch))));
  } }
  BEN_TRACE_LINE(154);
  return ui__Column(static_cast<int64_t>(3LL), static_cast<int64_t>(4LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, pills);
}

El ui_library__build_library_center(const AppState& s) {
  BEN_TRACE_FN("ui_library__build_library_center", "src/ui_library.ben", 156);
  BEN_TRACE_LINE(157);
  auto games = db_catalog__filtered_games(s);
  BEN_TRACE_LINE(158);
  auto heading = ben::String("All Games");
  BEN_TRACE_LINE(159);
  if ((s.selected_collection == ben::String("favorites"))) {
    heading = ben::String("Favorites");
  } else {
    if ((s.selected_collection == ben::String("recent"))) {
      heading = ben::String("Recently Played");
    } else {
      if ((!s.selected_platform.empty())) {
        heading = s.selected_platform;
      }
    }
  }
  BEN_TRACE_LINE(166);
  int64_t filter_cnt = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(167);
  if (s.hide_adult) {
    filter_cnt += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(169);
  if (s.hide_non_retail) {
    filter_cnt += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(171);
  if (s.installed_only) {
    filter_cnt += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(173);
  if ((!s.filter_region.empty())) {
    filter_cnt += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(175);
  if ((!s.alpha_filter.empty())) {
    filter_cnt += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(178);
  auto hdr_row = ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(42LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Column(static_cast<int64_t>(2LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::make_arr_or_tup(ui__Label(heading, static_cast<int64_t>(22LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), ui_theme__c_ink(), ben::String("")), ui__Label((ben::to_str(__ben_field_or_len(games)) + ben::String(" shown · ") + ben::to_str(s.total_catalog_games) + ben::String(" total")), static_cast<int64_t>(11LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), ui_theme__c_muted(), ben::String("")))), ui_theme__lp_btn(ben::String("Random"), ben::String("game:random"), static_cast<int64_t>(0LL), static_cast<int64_t>(30LL), false, false, static_cast<int64_t>(10LL), static_cast<int64_t>(12LL), true), ui_theme__lp_btn((ben::String("Filters ") + ben::to_str(filter_cnt)), ben::String("popup:filters"), static_cast<int64_t>(0LL), static_cast<int64_t>(30LL), ((filter_cnt > static_cast<int64_t>(0LL)) || (s.active_popup == ben::String("filters"))), false, static_cast<int64_t>(10LL), static_cast<int64_t>(12LL), true), ui_theme__lp_btn(ben::String("View"), ben::String("popup:view"), static_cast<int64_t>(0LL), static_cast<int64_t>(30LL), (s.active_popup == ben::String("view")), false, static_cast<int64_t>(12LL), static_cast<int64_t>(12LL), true), ui_theme__lp_btn(ben::String("Grid"), ben::String("view:grid"), static_cast<int64_t>(46LL), static_cast<int64_t>(30LL), (s.view_mode == ben::String("grid")), false, static_cast<int64_t>(6LL), static_cast<int64_t>(11LL), true), ui_theme__lp_btn(ben::String("List"), ben::String("view:list"), static_cast<int64_t>(42LL), static_cast<int64_t>(30LL), (s.view_mode == ben::String("list")), false, static_cast<int64_t>(6LL), static_cast<int64_t>(11LL), true)));
  BEN_TRACE_LINE(190);
  ben::Array<El> view_content;
  BEN_TRACE_LINE(191);
  if ((__ben_field_or_len(games) == static_cast<int64_t>(0LL))) {
    view_content.push_back(ui__Card(static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(12LL), ui_theme__c_panel(), ui_theme__c_line(), ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("No matching games"), static_cast<int64_t>(17LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), ui_theme__c_ink(), ben::String("")), ui__Label(ben::String("Try clearing your search or release filters."), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), ui_theme__c_muted(), ben::String("")), ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(32LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Spacer(static_cast<int64_t>(1LL)), ui_theme__lp_btn(ben::String("Reset Filters"), ben::String("filter:reset"), static_cast<int64_t>(0LL), static_cast<int64_t>(30LL), false, true, static_cast<int64_t>(12LL), static_cast<int64_t>(12LL), true), ui__Spacer(static_cast<int64_t>(1LL)))))));
  } else {
    if ((s.view_mode == ben::String("list"))) {
      { auto __ben_iter = games;
      for (const auto& g : __ben_iter) {
        view_content.push_back(ui_library__build_game_list_row(g, (g.id == s.selected_game_id)));
      } }
    } else {
      ben::Array<El> cards;
      { auto __ben_iter = games;
      for (const auto& g : __ben_iter) {
        cards.push_back(ui_library__build_game_card(g, (g.id == s.selected_game_id)));
      } }
      view_content.push_back(ui__Flow(static_cast<int64_t>(12LL), static_cast<int64_t>(2LL), cards));
    }
  }
  BEN_TRACE_LINE(210);
  auto body_row = ui__Row(static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Scroll(s.scroll_y, static_cast<int64_t>(4LL), static_cast<int64_t>(8LL), static_cast<int64_t>(1LL), view_content), ui_library__build_alphabet_rail(s)));
  BEN_TRACE_LINE(215);
  return ui__Column(static_cast<int64_t>(10LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), true, ui_theme__c_bg(), ben::make_arr_or_tup(ben::move(hdr_row), ui__Divider(), ben::move(body_row)));
}

El ui_library__build_status_bar(const AppState& s) {
  BEN_TRACE_FN("ui_library__build_status_bar", "src/ui_library.ben", 221);
  BEN_TRACE_LINE(222);
  auto dot_col = ui_theme__c_green();
  BEN_TRACE_LINE(223);
  auto left_txt = s.status_msg;
  BEN_TRACE_LINE(224);
  if ((!s.toast_msg.empty())) {
    left_txt = s.toast_msg;
  }
  BEN_TRACE_LINE(226);
  return ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(8LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), true, ui_theme__c_panel(), ben::String(""), ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(8LL), static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(4LL), true, dot_col, ben::String(""), {}), ui__Label(left_txt, static_cast<int64_t>(11LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), ui_theme__c_muted(), ben::String("")), ui_theme__lp_pill(ben::String("✓ 2 recent downloads"), ben::String("nav:downloads"), static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), false, ui__rgb(static_cast<int64_t>(255LL), static_cast<int64_t>(180LL), static_cast<int64_t>(84LL)), static_cast<int64_t>(10LL)), ui__Label(ben::String("native BenUI shell"), static_cast<int64_t>(11LL), false, true, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), ui_theme__c_muted(), ben::String(""))));
}

UiTree ui_library__build_app_tree(const AppState& s) {
  BEN_TRACE_FN("ui_library__build_app_tree", "src/ui_library.ben", 233);
  BEN_TRACE_LINE(234);
  auto top_bar = ui_library__build_top_bar(s);
  BEN_TRACE_LINE(235);
  auto status_bar = ui_library__build_status_bar(s);
  BEN_TRACE_LINE(237);
  auto mid_area = ui__Spacer(static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(238);
  if ((s.active_screen == ben::String("couch"))) {
    mid_area = ui_views_sub__build_couch_mode_view(s);
  } else {
    if ((s.active_screen == ben::String("controllers"))) {
      mid_area = ui_views_sub__build_controller_view(s);
    } else {
      if ((s.active_screen == ben::String("downloads"))) {
        mid_area = ui_views_sub__build_downloads_view(s);
      } else {
        if ((s.active_screen == ben::String("settings"))) {
          mid_area = ui_views_sub__build_settings_view(s);
        } else {
          ben::Array<El> panes;
          if (s.sidebar_visible) {
            panes.push_back(ui_library__build_sidebar(s));
          }
          panes.push_back(ui_library__build_library_center(s));
          if (s.details_visible) {
            panes.push_back(ui_views_sub__build_details_pane(s));
          }
          if (s.assistant_open) {
            panes.push_back(ui_views_sub__build_assistant_panel(s));
          }
          mid_area = ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), panes);
        }
      }
    }
  }
  BEN_TRACE_LINE(257);
  ben::Array<El> root_children = ben::make_arr_or_tup(ben::move(top_bar), ben::move(mid_area), ben::move(status_bar));
  BEN_TRACE_LINE(258);
  auto overlays = ui_views_sub__build_popups_and_modals(s);
  BEN_TRACE_LINE(259);
  { auto __ben_iter = overlays;
  for (const auto& ov : __ben_iter) {
    root_children.push_back(ov);
  } }
  BEN_TRACE_LINE(262);
  auto root = ui__Column(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), true, ui_theme__c_bg(), root_children);
  BEN_TRACE_LINE(263);
  return ui__build_themed(root, ui_theme__lunchpail_theme(), s.win_w, s.win_h);
}

void ui_library__render_with_vector_polish(int64_t canvas, const UiTree& tree, const AppState& s) {
  BEN_TRACE_FN("ui_library__render_with_vector_polish", "src/ui_library.ben", 265);
  BEN_TRACE_LINE(266);
  ui__render_tree_hovered(canvas, tree, s.hovered_action);
  BEN_TRACE_LINE(268);
  { auto __ben_iter = tree.nodes;
  for (const auto& n : __ben_iter) {
    if (((n.action == ben::String("brand:badge")) && (n.rect.w > static_cast<int64_t>(10LL)))) {
      auto r = n.rect;
      auto cx = (r.x + (r.w / static_cast<int64_t>(2LL)));
      auto cy = (r.y + (r.h / static_cast<int64_t>(2LL)));
      ui__ui_fill_rect(canvas, (cx - static_cast<int64_t>(9LL)), (cy - static_cast<int64_t>(5LL)), static_cast<int64_t>(18LL), static_cast<int64_t>(10LL), static_cast<int64_t>(4LL), static_cast<int64_t>(16LL), static_cast<int64_t>(20LL), static_cast<int64_t>(28LL), static_cast<int64_t>(245LL));
      ui__ui_fill_rect(canvas, (cx - static_cast<int64_t>(6LL)), (cy - static_cast<int64_t>(1LL)), static_cast<int64_t>(4LL), static_cast<int64_t>(2LL), static_cast<int64_t>(0LL), static_cast<int64_t>(255LL), static_cast<int64_t>(180LL), static_cast<int64_t>(84LL), static_cast<int64_t>(255LL));
      ui__ui_fill_rect(canvas, (cx - static_cast<int64_t>(5LL)), (cy - static_cast<int64_t>(2LL)), static_cast<int64_t>(2LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), static_cast<int64_t>(255LL), static_cast<int64_t>(180LL), static_cast<int64_t>(84LL), static_cast<int64_t>(255LL));
      ui__ui_fill_rect(canvas, (cx + static_cast<int64_t>(3LL)), (cy - static_cast<int64_t>(2LL)), static_cast<int64_t>(2LL), static_cast<int64_t>(2LL), static_cast<int64_t>(1LL), static_cast<int64_t>(94LL), static_cast<int64_t>(227LL), static_cast<int64_t>(145LL), static_cast<int64_t>(255LL));
      ui__ui_fill_rect(canvas, (cx + static_cast<int64_t>(5LL)), cy, static_cast<int64_t>(2LL), static_cast<int64_t>(2LL), static_cast<int64_t>(1LL), static_cast<int64_t>(255LL), static_cast<int64_t>(180LL), static_cast<int64_t>(84LL), static_cast<int64_t>(255LL));
      break;
    }
  } }
  BEN_TRACE_LINE(282);
  if (((s.box_3d_mode && (s.active_screen == ben::String("library"))) && s.details_visible)) {
    { auto __ben_iter = tree.nodes;
    for (const auto& n : __ben_iter) {
      if ((((n.action == ben::String("details:toggle_3d")) && (n.kind == ben::String("column"))) && (n.rect.w > static_cast<int64_t>(120LL)))) {
        auto r = n.rect;
        ui__ui_draw_line(canvas, (r.x + static_cast<int64_t>(8LL)), (r.y + static_cast<int64_t>(4LL)), (r.x + static_cast<int64_t>(18LL)), (r.y - static_cast<int64_t>(4LL)), static_cast<int64_t>(255LL), static_cast<int64_t>(180LL), static_cast<int64_t>(84LL), static_cast<int64_t>(190LL));
        ui__ui_draw_line(canvas, (r.x + static_cast<int64_t>(18LL)), (r.y - static_cast<int64_t>(4LL)), ((r.x + r.w) - static_cast<int64_t>(4LL)), (r.y - static_cast<int64_t>(4LL)), static_cast<int64_t>(255LL), static_cast<int64_t>(180LL), static_cast<int64_t>(84LL), static_cast<int64_t>(160LL));
        ui__ui_draw_line(canvas, ((r.x + r.w) - static_cast<int64_t>(4LL)), (r.y - static_cast<int64_t>(4LL)), ((r.x + r.w) - static_cast<int64_t>(1LL)), (r.y + static_cast<int64_t>(8LL)), static_cast<int64_t>(255LL), static_cast<int64_t>(180LL), static_cast<int64_t>(84LL), static_cast<int64_t>(160LL));
        break;
      }
    } }
  }
}

