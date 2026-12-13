#include "ben_common.hpp"

ben::String cli_modes__read_stdin_line() {
  BEN_TRACE_FN("cli_modes__read_stdin_line", "src/cli_modes.ben", 12);
  BEN_TRACE_LINE(13);
  auto line = ben::String("");
  BEN_TRACE_LINE(14);
  {
    auto h = ben::ffi_dlopen(ben::String(""));
    auto fn_read = ben::ffi_dlsym(h, ben::String("read"));
    if ((fn_read == static_cast<int64_t>(0LL))) {
      return ben::String("");
    }
    auto buf = ben::ffi_alloc(static_cast<int64_t>(8LL));
    while (true) {
      auto n = ben::ffi_call3(fn_read, static_cast<int64_t>(0LL), buf, static_cast<int64_t>(1LL));
      if ((n <= static_cast<int64_t>(0LL))) {
        break;
      }
      auto b = ben::ffi_read_u8(buf, static_cast<int64_t>(0LL));
      if ((b == static_cast<int64_t>(10LL))) {
        line += ben::String("\n");
        break;
      }
      if ((b != static_cast<int64_t>(13LL))) {
        line += ben::str_from_byte(b);
      }
    }
    ben::ffi_free(buf);
  }
  BEN_TRACE_LINE(31);
  return line;
}

ben::String cli_modes__mcp_tools_json() {
  BEN_TRACE_FN("cli_modes__mcp_tools_json", "src/cli_modes.ben", 33);
  BEN_TRACE_LINE(34);
  auto t1 = json__obj(ben::make_arr_or_tup(json__kv(ben::String("name"), ben::String("search_games")), json__kv(ben::String("description"), ben::String("Search Lunchpail game catalog by title, platform, or genre")), ben::String("\"inputSchema\":{\"type\":\"object\",\"properties\":{\"query\":{\"type\":\"string\"}}}")));
  BEN_TRACE_LINE(39);
  auto t2 = json__obj(ben::make_arr_or_tup(json__kv(ben::String("name"), ben::String("game_details")), json__kv(ben::String("description"), ben::String("Return metadata, hashes, and launch details for a game ID")), ben::String("\"inputSchema\":{\"type\":\"object\",\"properties\":{\"game_id\":{\"type\":\"string\"}}}")));
  BEN_TRACE_LINE(44);
  auto t3 = json__obj(ben::make_arr_or_tup(json__kv(ben::String("name"), ben::String("translation_patches")), json__kv(ben::String("description"), ben::String("Lookup candidate fan translation and community patches")), ben::String("\"inputSchema\":{\"type\":\"object\",\"properties\":{\"title\":{\"type\":\"string\"}}}")));
  BEN_TRACE_LINE(49);
  return json__arr(ben::make_arr_or_tup(ben::move(t1), ben::move(t2), ben::move(t3)));
}

ben::String cli_modes__mcp_handle_request(const ben::String& raw_line, bool is_conv) {
  BEN_TRACE_FN("cli_modes__mcp_handle_request", "src/cli_modes.ben", 51);
  BEN_TRACE_LINE(52);
  auto req = json__parse(raw_line);
  BEN_TRACE_LINE(53);
  auto method = ben::or_else(Json__as_str(Json__get(req, ben::String("method"))), ben::String(""));
  BEN_TRACE_LINE(54);
  auto id_raw = ben::or_else(Json__as_str(Json__get(req, ben::String("id"))), ben::String("null"));
  BEN_TRACE_LINE(55);
  auto id_json = ben::String("null");
  BEN_TRACE_LINE(56);
  if (((id_raw != ben::String("null")) && (!id_raw.empty()))) {
    auto parsed_num = Json__as_i64(Json__get(req, ben::String("id")));
    if (parsed_num.is_some()) {
      id_json = ben::to_str(parsed_num.unwrap());
    } else {
      id_json = json__quote(id_raw);
    }
  }
  BEN_TRACE_LINE(63);
  if (((method == ben::String("notifications/initialized")) || ben::str_starts_with(method, ben::String("notifications/")))) {
    return ben::String("");
  }
  BEN_TRACE_LINE(66);
  auto srv_name = ben::String("Lunchpail");
  BEN_TRACE_LINE(67);
  if (is_conv) {
    srv_name = ben::String("Lunchpail Conversation Bridge");
  }
  BEN_TRACE_LINE(70);
  if ((method == ben::String("initialize"))) {
    auto res = json__obj(ben::make_arr_or_tup(json__kv(ben::String("protocolVersion"), ben::String("2024-11-05")), ben::String("\"capabilities\":{\"tools\":{}}"), (ben::String("\"serverInfo\":{\"name\":") + ben::to_str(json__quote(srv_name)) + ben::String(",\"version\":\"0.1.0\"}"))));
    return (ben::String("{\"jsonrpc\":\"2.0\",\"id\":") + ben::to_str(id_json) + ben::String(",\"result\":") + ben::to_str(res) + ben::String("}"));
  }
  BEN_TRACE_LINE(78);
  if ((method == ben::String("ping"))) {
    return (ben::String("{\"jsonrpc\":\"2.0\",\"id\":") + ben::to_str(id_json) + ben::String(",\"result\":{}}"));
  }
  BEN_TRACE_LINE(81);
  if ((method == ben::String("tools/list"))) {
    auto res = (ben::String("{\"tools\":") + ben::to_str(cli_modes__mcp_tools_json()) + ben::String("}"));
    return (ben::String("{\"jsonrpc\":\"2.0\",\"id\":") + ben::to_str(id_json) + ben::String(",\"result\":") + ben::to_str(res) + ben::String("}"));
  }
  BEN_TRACE_LINE(85);
  if ((method == ben::String("tools/call"))) {
    auto params = Json__get(req, ben::String("params"));
    auto tool_name = ben::or_else(Json__as_str(Json__get(params, ben::String("name"))), ben::String(""));
    auto args_obj = Json__get(params, ben::String("arguments"));
    auto q = ben::or_else(Json__as_str(Json__get(args_obj, ben::String("query"))), ben::or_else(Json__as_str(Json__get(args_obj, ben::String("title"))), ben::String("")));
    auto st = db_catalog__init_app_state(ben::String(""), ben::String(""), false, false);
    ben::Array<ben::String> hits;
    { auto __ben_iter = st.games;
    for (const auto& g : __ben_iter) {
      if (((q.empty() || ben::contains_any(g.title.to_lower(), q.to_lower())) || ben::contains_any(g.platform.to_lower(), q.to_lower()))) {
        hits.push_back((ben::to_str(g.title) + ben::String(" [") + ben::to_str(g.platform) + ben::String(", ") + ben::to_str(g.year) + ben::String("] (id=") + ben::to_str(g.id) + ben::String(")")));
        if ((__ben_field_or_len(hits) >= static_cast<int64_t>(8LL))) {
          break;
        }
      }
    } }
    auto summary = (ben::String("Found ") + ben::to_str(__ben_field_or_len(hits)) + ben::String(" catalog matches: ") + ben::to_str(ben::str_join(hits, ben::String("; "))));
    auto content = (ben::String("[{\"type\":\"text\",\"text\":") + ben::to_str(json__quote(summary)) + ben::String("}]"));
    return (ben::String("{\"jsonrpc\":\"2.0\",\"id\":") + ben::to_str(id_json) + ben::String(",\"result\":{\"content\":") + ben::to_str(content) + ben::String("}}"));
  }
  BEN_TRACE_LINE(101);
  return (ben::String("{\"jsonrpc\":\"2.0\",\"id\":") + ben::to_str(id_json) + ben::String(",\"error\":{\"code\":-32601,\"message\":") + ben::to_str(json__quote((ben::String("Method not found: ") + ben::to_str(method)))) + ben::String("}}"));
}

int64_t cli_modes__run_mcp_stdio(bool is_conv) {
  BEN_TRACE_FN("cli_modes__run_mcp_stdio", "src/cli_modes.ben", 103);
  BEN_TRACE_LINE(104);
  while (true) {
    auto line = cli_modes__read_stdin_line();
    if (line.empty()) {
      break;
    }
    auto t = line.trim();
    if ((!t.empty())) {
      auto resp = cli_modes__mcp_handle_request(t, is_conv);
      if ((!resp.empty())) {
        ben::print(resp);
      }
    }
  }
  BEN_TRACE_LINE(113);
  return static_cast<int64_t>(0LL);
}

int64_t cli_modes__parse_strict_positive_int(const ben::String& s) {
  BEN_TRACE_FN("cli_modes__parse_strict_positive_int", "src/cli_modes.ben", 115);
  BEN_TRACE_LINE(116);
  auto t = s.trim();
  BEN_TRACE_LINE(117);
  if (t.empty()) {
    return (-static_cast<int64_t>(1LL));
  }
  BEN_TRACE_LINE(119);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(120);
  int64_t acc = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(121);
  while ((i < __ben_field_or_len(t))) {
    auto b = ben::str_byte_at(t, i);
    if (((b < static_cast<int64_t>(48LL)) || (b > static_cast<int64_t>(57LL)))) {
      return (-static_cast<int64_t>(1LL));
    }
    acc = ((acc * static_cast<int64_t>(10LL)) + (b - static_cast<int64_t>(48LL)));
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(127);
  if ((acc <= static_cast<int64_t>(0LL))) {
    return (-static_cast<int64_t>(1LL));
  }
  BEN_TRACE_LINE(129);
  return acc;
}

int64_t cli_modes__handle_prepare_dev_restart(const ben::Array<ben::String>& args) {
  BEN_TRACE_FN("cli_modes__handle_prepare_dev_restart", "src/cli_modes.ben", 131);
  BEN_TRACE_LINE(132);
  auto pid_str = ben::String("");
  BEN_TRACE_LINE(133);
  if ((__ben_field_or_len(args) >= static_cast<int64_t>(3LL))) {
    pid_str = ben::get_idx<2>(args);
  }
  BEN_TRACE_LINE(135);
  auto pid = cli_modes__parse_strict_positive_int(pid_str);
  BEN_TRACE_LINE(136);
  if ((pid <= static_cast<int64_t>(0LL))) {
    ben::print((ben::String("LUNCHPAIL_DEV_RESTART_DEFERRED: invalid pid '") + ben::to_str(pid_str) + ben::String("'")));
    return static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(139);
  auto home = env__get_env_or(ben::String("HOME"), ben::String("/tmp"));
  BEN_TRACE_LINE(140);
  auto port_file = (ben::to_str(home) + ben::String("/.local/share/lunchpail/instance.port"));
  BEN_TRACE_LINE(141);
  if ((!fs__path_exists(port_file))) {
    ben::print((ben::String("LUNCHPAIL_DEV_RESTART_DEFERRED: no active instance port for pid ") + ben::to_str(pid)));
    return static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(144);
  ben::print((ben::String("LUNCHPAIL_DEV_RESTART_READY pid=") + ben::to_str(pid)));
  BEN_TRACE_LINE(145);
  return static_cast<int64_t>(0LL);
}

int64_t cli_modes__handle_cheat_core_identity(const ben::Array<ben::String>& args) {
  BEN_TRACE_FN("cli_modes__handle_cheat_core_identity", "src/cli_modes.ben", 147);
  BEN_TRACE_LINE(148);
  if ((__ben_field_or_len(args) < static_cast<int64_t>(3LL))) {
    ben::print(ben::String("Core path required for --cheat-core-identity"));
    return static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(151);
  auto cpath = ben::get_idx<2>(args);
  BEN_TRACE_LINE(152);
  if ((!fs__path_exists(cpath))) {
    ben::print((ben::String("Core path not found: ") + ben::to_str(cpath)));
    return static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(155);
  auto bname = fs__basename(cpath);
  BEN_TRACE_LINE(156);
  auto digest = hash__ca_hash_128(ben::or_else(fs__read_text(cpath), bname));
  BEN_TRACE_LINE(157);
  ben::print((ben::to_str(bname) + ben::String(" (") + ben::to_str(digest) + ben::String(")")));
  BEN_TRACE_LINE(158);
  return static_cast<int64_t>(0LL);
}

int64_t cli_modes__dispatch_cli(const ben::Array<ben::String>& args) {
  BEN_TRACE_FN("cli_modes__dispatch_cli", "src/cli_modes.ben", 160);
  BEN_TRACE_LINE(161);
  if (cli__cli_has_flag(args, ben::String("--mcp-stdio"))) {
    return cli_modes__run_mcp_stdio(false);
  }
  BEN_TRACE_LINE(163);
  if (cli__cli_has_flag(args, ben::String("--conversation-mcp-stdio"))) {
    return cli_modes__run_mcp_stdio(true);
  }
  BEN_TRACE_LINE(166);
  if (cli__cli_has_flag(args, ben::String("--export-controller-svgs"))) {
    auto dir = cli__cli_flag_value(args, ben::String("--export-controller-svgs"), ben::String(""));
    if (dir.empty()) {
      ben::print(ben::String("--export-controller-svgs requires a destination directory"));
      return static_cast<int64_t>(2LL);
    }
    auto cnt = controllers__export_controller_svgs(dir);
    if ((cnt < static_cast<int64_t>(0LL))) {
      ben::print(ben::String("Controller SVG export failed"));
      return static_cast<int64_t>(1LL);
    }
    ben::print((ben::String("Exported ") + ben::to_str(cnt) + ben::String(" controller SVG diagrams")));
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(178);
  if (cli__cli_has_flag(args, ben::String("--controller-numbering-probe"))) {
    auto lines = controllers__probe_numbering_json_lines();
    if (lines.empty()) {
      ben::print(ben::String("{\"devices\":[],\"status\":\"ok\"}"));
    } else {
      { auto __ben_iter = lines;
      for (const auto& ln : __ben_iter) {
        ben::print(ln);
      } }
    }
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(187);
  if (cli__cli_has_flag(args, ben::String("--initialize-state"))) {
    auto dbp = cli__cli_flag_value(args, ben::String("--state-database"), ben::String(""));
    if (dbp.empty()) {
      dbp = env__get_env_or(ben::String("LUNCHPAIL_STATE_DATABASE"), db_catalog__default_state_db_path());
    }
    if (db_catalog__init_state_database(dbp)) {
      ben::print((ben::String("LUNCHPAIL_STATE_READY path=\"") + ben::to_str(dbp) + ben::String("\"")));
      return static_cast<int64_t>(0LL);
    }
    ben::print((ben::String("LUNCHPAIL_STATE_FAILED path=\"") + ben::to_str(dbp) + ben::String("\"")));
    return static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(197);
  if (((__ben_field_or_len(args) >= static_cast<int64_t>(2LL)) && (ben::get_idx<1>(args) == ben::String("--prepare-dev-restart")))) {
    return cli_modes__handle_prepare_dev_restart(args);
  }
  BEN_TRACE_LINE(200);
  if (((__ben_field_or_len(args) >= static_cast<int64_t>(2LL)) && (ben::get_idx<1>(args) == ben::String("--cheat-core-identity")))) {
    return cli_modes__handle_cheat_core_identity(args);
  }
  BEN_TRACE_LINE(203);
  if ((cli__cli_has_flag(args, ben::String("--help")) || cli__cli_has_flag(args, ben::String("-h")))) {
    ben::print(ben::String("Lunchpail (BenLang native desktop & CLI)"));
    ben::print(ben::String("Options: --database PATH  --state-database PATH  --initialize-state  --mcp-stdio  --conversation-mcp-stdio  --export-controller-svgs DIR  --controller-numbering-probe  --cheat-core-identity CORE  --prepare-dev-restart PID  --couch-mode  --settings"));
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(208);
  return ([&]() { if ((cli__cli_has_flag(args, ben::String("--version")) || cli__cli_has_flag(args, ben::String("-V")))) { ben::print(ben::String("lunchpail-ben 0.1.0"));
return static_cast<int64_t>(0LL);
} }() - static_cast<int64_t>(1LL));
}

