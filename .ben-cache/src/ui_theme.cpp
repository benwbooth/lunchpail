#include "ben_common.hpp"

Color ui_theme__c_bg() {
  BEN_TRACE_FN("ui_theme__c_bg", "src/ui_theme.ben", 4);
  BEN_TRACE_LINE(5);
  return ui__rgb(static_cast<int64_t>(12LL), static_cast<int64_t>(17LL), static_cast<int64_t>(25LL));
}

Color ui_theme__c_panel() {
  BEN_TRACE_FN("ui_theme__c_panel", "src/ui_theme.ben", 7);
  BEN_TRACE_LINE(8);
  return ui__rgb(static_cast<int64_t>(19LL), static_cast<int64_t>(25LL), static_cast<int64_t>(35LL));
}

Color ui_theme__c_raised() {
  BEN_TRACE_FN("ui_theme__c_raised", "src/ui_theme.ben", 10);
  BEN_TRACE_LINE(11);
  return ui__rgb(static_cast<int64_t>(26LL), static_cast<int64_t>(34LL), static_cast<int64_t>(48LL));
}

Color ui_theme__c_card() {
  BEN_TRACE_FN("ui_theme__c_card", "src/ui_theme.ben", 13);
  BEN_TRACE_LINE(14);
  return ui__rgb(static_cast<int64_t>(22LL), static_cast<int64_t>(29LL), static_cast<int64_t>(41LL));
}

Color ui_theme__c_line() {
  BEN_TRACE_FN("ui_theme__c_line", "src/ui_theme.ben", 16);
  BEN_TRACE_LINE(17);
  return ui__rgb(static_cast<int64_t>(40LL), static_cast<int64_t>(50LL), static_cast<int64_t>(68LL));
}

Color ui_theme__c_line_soft() {
  BEN_TRACE_FN("ui_theme__c_line_soft", "src/ui_theme.ben", 19);
  BEN_TRACE_LINE(20);
  return ui__rgb(static_cast<int64_t>(32LL), static_cast<int64_t>(41LL), static_cast<int64_t>(56LL));
}

Color ui_theme__c_ink() {
  BEN_TRACE_FN("ui_theme__c_ink", "src/ui_theme.ben", 22);
  BEN_TRACE_LINE(23);
  return ui__rgb(static_cast<int64_t>(244LL), static_cast<int64_t>(247LL), static_cast<int64_t>(251LL));
}

Color ui_theme__c_muted() {
  BEN_TRACE_FN("ui_theme__c_muted", "src/ui_theme.ben", 25);
  BEN_TRACE_LINE(26);
  return ui__rgb(static_cast<int64_t>(141LL), static_cast<int64_t>(153LL), static_cast<int64_t>(170LL));
}

Color ui_theme__c_amber() {
  BEN_TRACE_FN("ui_theme__c_amber", "src/ui_theme.ben", 28);
  BEN_TRACE_LINE(29);
  return ui__rgb(static_cast<int64_t>(255LL), static_cast<int64_t>(180LL), static_cast<int64_t>(84LL));
}

Color ui_theme__c_amber_tint() {
  BEN_TRACE_FN("ui_theme__c_amber_tint", "src/ui_theme.ben", 31);
  BEN_TRACE_LINE(32);
  return ui__rgba(static_cast<int64_t>(255LL), static_cast<int64_t>(180LL), static_cast<int64_t>(84LL), static_cast<int64_t>(26LL));
}

Color ui_theme__c_green() {
  BEN_TRACE_FN("ui_theme__c_green", "src/ui_theme.ben", 34);
  BEN_TRACE_LINE(35);
  return ui__rgb(static_cast<int64_t>(94LL), static_cast<int64_t>(227LL), static_cast<int64_t>(145LL));
}

Color ui_theme__c_green_dark() {
  BEN_TRACE_FN("ui_theme__c_green_dark", "src/ui_theme.ben", 37);
  BEN_TRACE_LINE(38);
  return ui__rgb(static_cast<int64_t>(16LL), static_cast<int64_t>(32LL), static_cast<int64_t>(24LL));
}

Color ui_theme__c_teal() {
  BEN_TRACE_FN("ui_theme__c_teal", "src/ui_theme.ben", 40);
  BEN_TRACE_LINE(41);
  return ui__rgb(static_cast<int64_t>(98LL), static_cast<int64_t>(214LL), static_cast<int64_t>(198LL));
}

Color ui_theme__c_red() {
  BEN_TRACE_FN("ui_theme__c_red", "src/ui_theme.ben", 43);
  BEN_TRACE_LINE(44);
  return ui__rgb(static_cast<int64_t>(235LL), static_cast<int64_t>(95LL), static_cast<int64_t>(95LL));
}

Color ui_theme__c_glass_bg() {
  BEN_TRACE_FN("ui_theme__c_glass_bg", "src/ui_theme.ben", 46);
  BEN_TRACE_LINE(47);
  return ui__rgba(static_cast<int64_t>(24LL), static_cast<int64_t>(29LL), static_cast<int64_t>(38LL), static_cast<int64_t>(228LL));
}

Color ui_theme__c_glass_rim() {
  BEN_TRACE_FN("ui_theme__c_glass_rim", "src/ui_theme.ben", 49);
  BEN_TRACE_LINE(50);
  return ui__rgba(static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(46LL));
}

ben::String ui_theme__sel_str(bool cond, const ben::String& a, const ben::String& b) {
  BEN_TRACE_FN("ui_theme__sel_str", "src/ui_theme.ben", 52);
  BEN_TRACE_LINE(53);
  if (cond) {
    return a;
  }
  BEN_TRACE_LINE(55);
  return b;
}

int64_t ui_theme__sel_i64(bool cond, int64_t a, int64_t b) {
  BEN_TRACE_FN("ui_theme__sel_i64", "src/ui_theme.ben", 57);
  BEN_TRACE_LINE(58);
  if (cond) {
    return a;
  }
  BEN_TRACE_LINE(60);
  return b;
}

Color ui_theme__sel_col(bool cond, const Color& a, const Color& b) {
  BEN_TRACE_FN("ui_theme__sel_col", "src/ui_theme.ben", 62);
  BEN_TRACE_LINE(63);
  if (cond) {
    return a;
  }
  BEN_TRACE_LINE(65);
  return b;
}

Theme ui_theme__lunchpail_theme() {
  BEN_TRACE_FN("ui_theme__lunchpail_theme", "src/ui_theme.ben", 67);
  BEN_TRACE_LINE(68);
  return Theme{ben::String("lunchpail-dark"), ui_theme__c_bg(), ui_theme__c_panel(), ui_theme__c_raised(), ui_theme__c_amber(), ui_theme__c_ink(), ui_theme__c_muted(), ui_theme__c_line(), static_cast<int64_t>(8LL), static_cast<int64_t>(12LL), static_cast<int64_t>(46LL), static_cast<int64_t>(28LL), static_cast<int64_t>(8LL)};
}

El ui_theme__lp_btn(const ben::String& text, const ben::String& action, int64_t width, int64_t height, bool active, bool primary, int64_t pad, int64_t size, bool enabled) {
  BEN_TRACE_FN("ui_theme__lp_btn", "src/ui_theme.ben", 84);
  BEN_TRACE_LINE(85);
  auto bg = ui_theme__c_raised();
  BEN_TRACE_LINE(86);
  auto fg = ui_theme__c_ink();
  BEN_TRACE_LINE(87);
  auto bd = ui_theme__c_line();
  BEN_TRACE_LINE(88);
  auto bold = false;
  BEN_TRACE_LINE(89);
  if ((primary && enabled)) {
    bg = ui_theme__c_green();
    fg = ui__rgb(static_cast<int64_t>(12LL), static_cast<int64_t>(22LL), static_cast<int64_t>(18LL));
    bd = ui_theme__c_green();
    bold = true;
  } else {
    if (active) {
      bg = ui_theme__c_amber_tint();
      fg = ui_theme__c_amber();
      bd = ui_theme__c_amber();
      bold = true;
    } else {
      if ((!enabled)) {
        bg = ui_theme__c_panel();
        fg = ui_theme__c_muted();
        bd = ui_theme__c_line_soft();
      }
    }
  }
  BEN_TRACE_LINE(103);
  return El{ben::String("button"), text, {}, {}, action, {}, pad, width, height, {}, static_cast<int64_t>(8LL), size, {}, bold, {}, {}, {}, primary, enabled, {}, true, ben::move(bg), true, ben::move(fg), true, ben::move(bd), {}};
}

El ui_theme__lp_pill(const ben::String& text, const ben::String& action, int64_t width, int64_t height, bool active, const Color& accent_col, int64_t pad) {
  BEN_TRACE_FN("ui_theme__lp_pill", "src/ui_theme.ben", 123);
  BEN_TRACE_LINE(124);
  auto bg = ui_theme__c_raised();
  BEN_TRACE_LINE(125);
  auto fg = ui__rgb(static_cast<int64_t>(215LL), static_cast<int64_t>(222LL), static_cast<int64_t>(232LL));
  BEN_TRACE_LINE(126);
  auto bd = ui_theme__c_line();
  BEN_TRACE_LINE(127);
  if (active) {
    bg = ui__rgba(accent_col.r, accent_col.g, accent_col.b, static_cast<int64_t>(36LL));
    fg = accent_col;
    bd = accent_col;
  }
  BEN_TRACE_LINE(131);
  return El{ben::String("button"), text, {}, {}, action, {}, pad, width, height, {}, (height / static_cast<int64_t>(2LL)), static_cast<int64_t>(11LL), {}, active, {}, {}, {}, {}, true, {}, true, ben::move(bg), true, ben::move(fg), true, ben::move(bd), {}};
}

El ui_theme__lp_sidebar_row(const ben::String& icon_txt, const ben::String& label, const ben::String& count_str, const ben::String& action, bool active, const Color& dot_col, bool has_dot) {
  BEN_TRACE_FN("ui_theme__lp_sidebar_row", "src/ui_theme.ben", 150);
  BEN_TRACE_LINE(151);
  auto bg = ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(152);
  auto fg = ui_theme__c_ink();
  BEN_TRACE_LINE(153);
  auto bd = ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(154);
  if (active) {
    bg = ui__rgba(static_cast<int64_t>(255LL), static_cast<int64_t>(180LL), static_cast<int64_t>(84LL), static_cast<int64_t>(22LL));
    bd = ui__rgba(static_cast<int64_t>(255LL), static_cast<int64_t>(180LL), static_cast<int64_t>(84LL), static_cast<int64_t>(115LL));
  }
  BEN_TRACE_LINE(157);
  ben::Array<El> left_items;
  BEN_TRACE_LINE(158);
  if (active) {
    left_items.push_back(ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(3LL), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), true, ui_theme__c_amber(), ben::String(""), {}));
  }
  BEN_TRACE_LINE(160);
  if (has_dot) {
    left_items.push_back(ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(10LL), static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(5LL), true, dot_col, ben::String(""), {}));
  } else {
    if ((!icon_txt.empty())) {
      left_items.push_back(ui__Label(icon_txt, static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(18LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), ui_theme__c_muted(), ben::String("")));
    }
  }
  BEN_TRACE_LINE(164);
  left_items.push_back(ui__Label(label, static_cast<int64_t>(12LL), active, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), fg, ben::String("")));
  BEN_TRACE_LINE(165);
  if ((!count_str.empty())) {
    left_items.push_back(ui__Label(count_str, static_cast<int64_t>(11LL), false, true, static_cast<int64_t>(44LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), ui_theme__c_muted(), ben::String("")));
  }
  BEN_TRACE_LINE(167);
  return ui__Card(static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(32LL), static_cast<int64_t>(0LL), static_cast<int64_t>(8LL), bg, bd, action, [&]() { auto _v0 = ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), left_items); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }());
}

