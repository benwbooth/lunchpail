#include "ben_common.hpp"

ControllerControl controllers__ctrl(const ben::String& id, const ben::String& label, int64_t x, int64_t y, const ben::String& group, bool analog) {
  BEN_TRACE_FN("controllers__ctrl", "src/controllers.ben", 29);
  BEN_TRACE_LINE(30);
  return ControllerControl{id, label, x, y, group, analog};
}

ControllerLayout controllers__layout_brawler64() {
  BEN_TRACE_FN("controllers__layout_brawler64", "src/controllers.ben", 32);
  BEN_TRACE_LINE(33);
  return ControllerLayout{ben::String("brawler64"), ben::String("Retro Fighters Brawler64"), ben::String("n64"), ben::String("modern-pad"), ben::make_arr_or_tup(controllers__ctrl(ben::String("dpad_up"), ben::String("D-Up"), static_cast<int64_t>(110LL), static_cast<int64_t>(140LL), ben::String("dpad"), false), controllers__ctrl(ben::String("dpad_down"), ben::String("D-Down"), static_cast<int64_t>(110LL), static_cast<int64_t>(185LL), ben::String("dpad"), false), controllers__ctrl(ben::String("dpad_left"), ben::String("D-Left"), static_cast<int64_t>(88LL), static_cast<int64_t>(162LL), ben::String("dpad"), false), controllers__ctrl(ben::String("dpad_right"), ben::String("D-Right"), static_cast<int64_t>(132LL), static_cast<int64_t>(162LL), ben::String("dpad"), false), controllers__ctrl(ben::String("stick"), ben::String("Analog Stick"), static_cast<int64_t>(145LL), static_cast<int64_t>(105LL), ben::String("stick"), true), controllers__ctrl(ben::String("a"), ben::String("A"), static_cast<int64_t>(345LL), static_cast<int64_t>(155LL), ben::String("face"), false), controllers__ctrl(ben::String("b"), ben::String("B"), static_cast<int64_t>(315LL), static_cast<int64_t>(135LL), ben::String("face"), false), controllers__ctrl(ben::String("c_up"), ben::String("C-Up"), static_cast<int64_t>(370LL), static_cast<int64_t>(100LL), ben::String("c"), false), controllers__ctrl(ben::String("c_down"), ben::String("C-Down"), static_cast<int64_t>(370LL), static_cast<int64_t>(132LL), ben::String("c"), false), controllers__ctrl(ben::String("c_left"), ben::String("C-Left"), static_cast<int64_t>(352LL), static_cast<int64_t>(116LL), ben::String("c"), false), controllers__ctrl(ben::String("c_right"), ben::String("C-Right"), static_cast<int64_t>(388LL), static_cast<int64_t>(116LL), ben::String("c"), false), controllers__ctrl(ben::String("start"), ben::String("Start"), static_cast<int64_t>(240LL), static_cast<int64_t>(135LL), ben::String("system"), false), controllers__ctrl(ben::String("l"), ben::String("L"), static_cast<int64_t>(105LL), static_cast<int64_t>(42LL), ben::String("shoulder"), false), controllers__ctrl(ben::String("r"), ben::String("R"), static_cast<int64_t>(375LL), static_cast<int64_t>(42LL), ben::String("shoulder"), false), controllers__ctrl(ben::String("z"), ben::String("Z Left"), static_cast<int64_t>(105LL), static_cast<int64_t>(22LL), ben::String("shoulder"), true), controllers__ctrl(ben::String("z_right"), ben::String("Z Right"), static_cast<int64_t>(375LL), static_cast<int64_t>(22LL), ben::String("shoulder"), true))};
}

ben::Array<ControllerControl> controllers__standard_pad_controls() {
  BEN_TRACE_FN("controllers__standard_pad_controls", "src/controllers.ben", 58);
  BEN_TRACE_LINE(59);
  return ben::make_arr_or_tup(controllers__ctrl(ben::String("dpad_up"), ben::String("D-Up"), static_cast<int64_t>(120LL), static_cast<int64_t>(110LL), ben::String("dpad"), false), controllers__ctrl(ben::String("dpad_down"), ben::String("D-Down"), static_cast<int64_t>(120LL), static_cast<int64_t>(154LL), ben::String("dpad"), false), controllers__ctrl(ben::String("dpad_left"), ben::String("D-Left"), static_cast<int64_t>(98LL), static_cast<int64_t>(132LL), ben::String("dpad"), false), controllers__ctrl(ben::String("dpad_right"), ben::String("D-Right"), static_cast<int64_t>(142LL), static_cast<int64_t>(132LL), ben::String("dpad"), false), controllers__ctrl(ben::String("a"), ben::String("A / Cross"), static_cast<int64_t>(356LL), static_cast<int64_t>(152LL), ben::String("face"), false), controllers__ctrl(ben::String("b"), ben::String("B / Circle"), static_cast<int64_t>(382LL), static_cast<int64_t>(130LL), ben::String("face"), false), controllers__ctrl(ben::String("x"), ben::String("X / Square"), static_cast<int64_t>(330LL), static_cast<int64_t>(130LL), ben::String("face"), false), controllers__ctrl(ben::String("y"), ben::String("Y / Triangle"), static_cast<int64_t>(356LL), static_cast<int64_t>(108LL), ben::String("face"), false), controllers__ctrl(ben::String("select"), ben::String("Select"), static_cast<int64_t>(210LL), static_cast<int64_t>(134LL), ben::String("system"), false), controllers__ctrl(ben::String("start"), ben::String("Start"), static_cast<int64_t>(268LL), static_cast<int64_t>(134LL), ben::String("system"), false), controllers__ctrl(ben::String("l"), ben::String("L1"), static_cast<int64_t>(110LL), static_cast<int64_t>(44LL), ben::String("shoulder"), false), controllers__ctrl(ben::String("r"), ben::String("R1"), static_cast<int64_t>(366LL), static_cast<int64_t>(44LL), ben::String("shoulder"), false));
}

ben::Array<ControllerLayout> controllers__all_controller_layouts() {
  BEN_TRACE_FN("controllers__all_controller_layouts", "src/controllers.ben", 74);
  BEN_TRACE_LINE(75);
  auto std_c = controllers__standard_pad_controls();
  BEN_TRACE_LINE(76);
  auto b64 = controllers__layout_brawler64();
  BEN_TRACE_LINE(77);
  return ben::make_arr_or_tup(b64, ControllerLayout{ben::String("snes"), ben::String("Super Nintendo (SNES)"), ben::String("nintendo"), ben::String("dogbone"), std_c}, ControllerLayout{ben::String("nes"), ben::String("Nintendo NES"), ben::String("nintendo"), ben::String("rect"), std_c}, ControllerLayout{ben::String("n64"), ben::String("Nintendo 64 Trident"), ben::String("n64"), ben::String("trident"), b64.controls}, ControllerLayout{ben::String("dualshock"), ben::String("PlayStation DualShock"), ben::String("sony"), ben::String("dualshock"), std_c}, ControllerLayout{ben::String("playstation-digital"), ben::String("PlayStation Digital"), ben::String("sony"), ben::String("ps1"), std_c}, ControllerLayout{ben::String("xbox"), ben::String("Xbox Wireless Controller"), ben::String("xbox"), ben::String("xbox"), std_c}, ControllerLayout{ben::String("genesis-6btn"), ben::String("Sega Genesis 6-Button"), ben::String("sega"), ben::String("6btn"), std_c}, ControllerLayout{ben::String("gameboy"), ben::String("Game Boy / GBC"), ben::String("handheld"), ben::String("handheld"), std_c}, ControllerLayout{ben::String("gba"), ben::String("Game Boy Advance"), ben::String("handheld"), ben::String("handheld"), std_c}, ControllerLayout{ben::String("arcade-6btn"), ben::String("Arcade Fightstick (6-Btn)"), ben::String("arcade"), ben::String("stick"), std_c}, ControllerLayout{ben::String("switch-pro"), ben::String("Nintendo Switch Pro"), ben::String("nintendo"), ben::String("modern"), std_c});
}

ben::String controllers__render_layout_svg(const ControllerLayout& layout) {
  BEN_TRACE_FN("controllers__render_layout_svg", "src/controllers.ben", 92);
  BEN_TRACE_LINE(93);
  ben::Array<ben::String> items;
  BEN_TRACE_LINE(94);
  items.push_back(ben::String("<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 480 260\" width=\"480\" height=\"260\">"));
  BEN_TRACE_LINE(95);
  items.push_back(ben::String("<rect x=\"12\" y=\"12\" width=\"456\" height=\"236\" rx=\"26\" fill=\"#131923\" stroke=\"#283244\" stroke-width=\"2\"/>"));
  BEN_TRACE_LINE(96);
  items.push_back(ben::String("<rect x=\"64\" y=\"52\" width=\"352\" height=\"156\" rx=\"44\" fill=\"#1a2230\" stroke=\"#38465e\" stroke-width=\"2\"/>"));
  BEN_TRACE_LINE(97);
  items.push_back((ben::String("<text x=\"240\" y=\"38\" text-anchor=\"middle\" fill=\"#f4f7fb\" font-family=\"sans-serif\" font-size=\"14\" font-weight=\"bold\">") + ben::to_str(layout.name) + ben::String("</text>")));
  BEN_TRACE_LINE(98);
  { auto __ben_iter = layout.controls;
  for (const auto& c : __ben_iter) {
    auto fill = ben::String("#ffb454");
    if ((c.group == ben::String("dpad"))) {
      fill = ben::String("#62d6c6");
    } else {
      if ((c.group == ben::String("shoulder"))) {
        fill = ben::String("#8d99aa");
      } else {
        if ((c.group == ben::String("system"))) {
          fill = ben::String("#5ee391");
        }
      }
    }
    items.push_back((ben::String("<circle cx=\"") + ben::to_str(c.x) + ben::String("\" cy=\"") + ben::to_str(c.y) + ben::String("\" r=\"11\" fill=\"") + ben::to_str(fill) + ben::String("\" fill-opacity=\"0.85\" stroke=\"#f4f7fb\" stroke-width=\"1.2\"/>")));
    items.push_back((ben::String("<text x=\"") + ben::to_str(c.x) + ben::String("\" y=\"") + ben::to_str((c.y + static_cast<int64_t>(22LL))) + ben::String("\" text-anchor=\"middle\" fill=\"#cbd5e1\" font-family=\"sans-serif\" font-size=\"9\">") + ben::to_str(c.label) + ben::String("</text>")));
  } }
  BEN_TRACE_LINE(108);
  items.push_back(ben::String("</svg>"));
  BEN_TRACE_LINE(109);
  return ben::str_join(items, ben::String("\n"));
}

int64_t controllers__export_controller_svgs(const ben::String& directory) {
  BEN_TRACE_FN("controllers__export_controller_svgs", "src/controllers.ben", 111);
  BEN_TRACE_LINE(112);
  if (directory.empty()) {
    return (-static_cast<int64_t>(1LL));
  }
  BEN_TRACE_LINE(114);
  (void)(fs__mkdir_p(directory));
  BEN_TRACE_LINE(115);
  auto layouts = controllers__all_controller_layouts();
  BEN_TRACE_LINE(116);
  { auto __ben_iter = layouts;
  for (const auto& l : __ben_iter) {
    auto svg = controllers__render_layout_svg(l);
    (void)(fs__write_text((ben::to_str(directory) + ben::String("/") + ben::to_str(l.id) + ben::String(".svg")), svg));
  } }
  BEN_TRACE_LINE(119);
  return __ben_field_or_len(layouts);
}

ben::String controllers__read_sys_str(const ben::String& base, const ben::String& attr) {
  BEN_TRACE_FN("controllers__read_sys_str", "src/controllers.ben", 121);
  BEN_TRACE_LINE(122);
  auto p = (ben::to_str(base) + ben::String("/") + ben::to_str(attr));
  BEN_TRACE_LINE(123);
  if ((!fs__path_exists(p))) {
    return ben::String("");
  }
  BEN_TRACE_LINE(125);
  return ben::or_else(fs__read_text(p), ben::String("")).trim();
}

ben::Array<ben::String> controllers__probe_numbering_json_lines() {
  BEN_TRACE_FN("controllers__probe_numbering_json_lines", "src/controllers.ben", 127);
  BEN_TRACE_LINE(128);
  ben::Array<ben::String> lines;
  BEN_TRACE_LINE(129);
  auto sys_inp = ben::String("/sys/class/input");
  BEN_TRACE_LINE(130);
  if ((!fs__path_exists(sys_inp))) {
    return lines;
  }
  BEN_TRACE_LINE(132);
  int64_t idx = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(133);
  { auto __ben_iter = fs__list_dir(sys_inp);
  for (const auto& entry : __ben_iter) {
    if (ben::str_starts_with(entry, ben::String("js"))) {
      auto name = controllers__read_sys_str((ben::to_str(sys_inp) + ben::String("/") + ben::to_str(entry) + ben::String("/device")), ben::String("name"));
      auto label = name;
      if (label.empty()) {
        label = (ben::String("Joystick ") + ben::to_str(entry));
      }
      lines.push_back(json__obj(ben::make_arr_or_tup(json__kv(ben::String("device"), (ben::String("/dev/input/") + ben::to_str(entry))), json__kv(ben::String("name"), label), json__kv_int(ben::String("index"), idx))));
      idx += static_cast<int64_t>(1LL);
    }
  } }
  BEN_TRACE_LINE(145);
  return lines;
}

ben::Array<MappingRow> controllers__brawler64_mapping_rows() {
  BEN_TRACE_FN("controllers__brawler64_mapping_rows", "src/controllers.ben", 147);
  BEN_TRACE_LINE(148);
  return ben::make_arr_or_tup(MappingRow{ben::String("dpad"), ben::String("D-Pad (U/D/L/R)"), ben::String("Hat 0"), ben::String("input_player1_up..right"), ben::String("calibrated")}, MappingRow{ben::String("stick"), ben::String("Analog Stick"), ben::String("Axis 0 / Axis 1"), ben::String("input_player1_l_x/y"), ben::String("calibrated")}, MappingRow{ben::String("a"), ben::String("A Button"), ben::String("Button 0 (South)"), ben::String("input_player1_b_btn"), ben::String("calibrated")}, MappingRow{ben::String("b"), ben::String("B Button"), ben::String("Button 2 (West)"), ben::String("input_player1_y_btn"), ben::String("calibrated")}, MappingRow{ben::String("c"), ben::String("C-Buttons (U/D/L/R)"), ben::String("Right Stick / C-Pad"), ben::String("input_player1_r_x/y"), ben::String("calibrated")}, MappingRow{ben::String("l"), ben::String("L Shoulder"), ben::String("Button 4 (LB)"), ben::String("input_player1_l_btn"), ben::String("calibrated")}, MappingRow{ben::String("r"), ben::String("R Shoulder"), ben::String("Button 5 (RB)"), ben::String("input_player1_r_btn"), ben::String("calibrated")}, MappingRow{ben::String("z"), ben::String("Z Trigger (Left/Right)"), ben::String("Axis 2 / Axis 5"), ben::String("input_player1_l2/r2"), ben::String("calibrated")});
}

