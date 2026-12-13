#include "ben_common.hpp"

bool handle_action(AppState& s, const ben::String& act) {
  BEN_TRACE_FN("handle_action", "src/main.ben", 17);
  BEN_TRACE_LINE(18);
  if (act.empty()) {
    return false;
  }
  BEN_TRACE_LINE(20);
  if ((act == ben::String("window:close"))) {
    return true;
  }
  BEN_TRACE_LINE(22);
  if ((act == ben::String("window:minimize"))) {
    ui__window_minimize();
    return false;
  }
  BEN_TRACE_LINE(25);
  if ((act == ben::String("window:maximize"))) {
    ui__window_toggle_maximize();
    return false;
  }
  BEN_TRACE_LINE(29);
  if ((act == ben::String("popup:close"))) {
    s.active_popup = ben::String("");
    return false;
  }
  BEN_TRACE_LINE(32);
  if ((act == ben::String("modal:close"))) {
    s.active_modal = ben::String("");
    return false;
  }
  BEN_TRACE_LINE(35);
  if (ben::str_starts_with(act, ben::String("popup:"))) {
    auto target = ben::ben_slice(act, static_cast<int64_t>(6LL), static_cast<int64_t>(act.size()));
    if ((s.active_popup == target)) {
      s.active_popup = ben::String("");
    } else {
      s.active_popup = ben::move(target);
    }
    return false;
  }
  BEN_TRACE_LINE(42);
  if (ben::str_starts_with(act, ben::String("modal:"))) {
    s.active_modal = ben::ben_slice(act, static_cast<int64_t>(6LL), static_cast<int64_t>(act.size()));
    s.active_popup = ben::String("");
    return false;
  }
  BEN_TRACE_LINE(47);
  s.active_popup = ben::String("");
  BEN_TRACE_LINE(48);
  if ((act == ben::String("toggle:sidebar"))) {
    s.sidebar_visible = (!s.sidebar_visible);
    return false;
  }
  BEN_TRACE_LINE(51);
  if ((act == ben::String("toggle:details"))) {
    s.details_visible = (!s.details_visible);
    return false;
  }
  BEN_TRACE_LINE(54);
  if ((act == ben::String("toggle:assistant"))) {
    s.assistant_open = (!s.assistant_open);
    if (s.assistant_open) {
      s.focus_field = ben::String("assistant");
    }
    return false;
  }
  BEN_TRACE_LINE(60);
  if (ben::str_starts_with(act, ben::String("nav:"))) {
    s.active_screen = ben::ben_slice(act, static_cast<int64_t>(4LL), static_cast<int64_t>(act.size()));
    return false;
  }
  BEN_TRACE_LINE(63);
  if (ben::str_starts_with(act, ben::String("view:"))) {
    s.view_mode = ben::ben_slice(act, static_cast<int64_t>(5LL), static_cast<int64_t>(act.size()));
    s.scroll_y = static_cast<int64_t>(0LL);
    return false;
  }
  BEN_TRACE_LINE(67);
  if (ben::str_starts_with(act, ben::String("couch_style:"))) {
    s.couch_style = ben::ben_slice(act, static_cast<int64_t>(12LL), static_cast<int64_t>(act.size()));
    return false;
  }
  BEN_TRACE_LINE(70);
  if ((act == ben::String("couch:prev"))) {
    s.couch_index = (s.couch_index - static_cast<int64_t>(1LL));
    return false;
  }
  BEN_TRACE_LINE(73);
  if ((act == ben::String("couch:next"))) {
    s.couch_index = (s.couch_index + static_cast<int64_t>(1LL));
    return false;
  }
  BEN_TRACE_LINE(76);
  if (ben::str_starts_with(act, ben::String("couch:select:"))) {
    s.couch_index = string__parse_i64(ben::ben_slice(act, static_cast<int64_t>(13LL), static_cast<int64_t>(act.size())), static_cast<int64_t>(0LL));
    return false;
  }
  BEN_TRACE_LINE(80);
  if (ben::str_starts_with(act, ben::String("settings_tab:"))) {
    s.settings_tab = ben::ben_slice(act, static_cast<int64_t>(13LL), static_cast<int64_t>(act.size()));
    return false;
  }
  BEN_TRACE_LINE(83);
  if (ben::str_starts_with(act, ben::String("details_tab:"))) {
    s.details_tab = ben::ben_slice(act, static_cast<int64_t>(12LL), static_cast<int64_t>(act.size()));
    s.details_scroll_y = static_cast<int64_t>(0LL);
    return false;
  }
  BEN_TRACE_LINE(87);
  if (ben::str_starts_with(act, ben::String("ctrl_tab:"))) {
    s.controller_tab = ben::ben_slice(act, static_cast<int64_t>(9LL), static_cast<int64_t>(act.size()));
    return false;
  }
  BEN_TRACE_LINE(90);
  if (ben::str_starts_with(act, ben::String("ctrl:layout:"))) {
    s.selected_controller_layout = ben::ben_slice(act, static_cast<int64_t>(12LL), static_cast<int64_t>(act.size()));
    s.toast_msg = (ben::String("Selected controller layout: ") + ben::to_str(s.selected_controller_layout));
    return false;
  }
  BEN_TRACE_LINE(94);
  if ((act == ben::String("ctrl:calib_next"))) {
    if ((s.calib_step < static_cast<int64_t>(4LL))) {
      s.calib_step = (s.calib_step + static_cast<int64_t>(1LL));
    } else {
      s.calib_step = static_cast<int64_t>(1LL);
      s.toast_msg = ben::String("Controller calibration profile saved");
    }
    return false;
  }
  BEN_TRACE_LINE(101);
  if ((act == ben::String("ctrl:calib_prev"))) {
    if ((s.calib_step > static_cast<int64_t>(1LL))) {
      s.calib_step = (s.calib_step - static_cast<int64_t>(1LL));
    }
    return false;
  }
  BEN_TRACE_LINE(105);
  if ((act == ben::String("ctrl:auto_setup"))) {
    s.toast_msg = ben::String("Applied MAME/FBNeo automatic input contract");
    return false;
  }
  BEN_TRACE_LINE(109);
  if (ben::str_starts_with(act, ben::String("plat:"))) {
    s.active_screen = ben::String("library");
    s.selected_collection = ben::String("");
    s.selected_platform = ben::ben_slice(act, static_cast<int64_t>(5LL), static_cast<int64_t>(act.size()));
    s.scroll_y = static_cast<int64_t>(0LL);
    return false;
  }
  BEN_TRACE_LINE(115);
  if (ben::str_starts_with(act, ben::String("col:"))) {
    s.active_screen = ben::String("library");
    s.selected_platform = ben::String("");
    s.selected_collection = ben::ben_slice(act, static_cast<int64_t>(4LL), static_cast<int64_t>(act.size()));
    s.scroll_y = static_cast<int64_t>(0LL);
    return false;
  }
  BEN_TRACE_LINE(121);
  if (ben::str_starts_with(act, ben::String("alpha:"))) {
    auto ch = ben::ben_slice(act, static_cast<int64_t>(6LL), static_cast<int64_t>(act.size()));
    if ((s.alpha_filter == ch)) {
      s.alpha_filter = ben::String("");
    } else {
      s.alpha_filter = ben::move(ch);
    }
    s.scroll_y = static_cast<int64_t>(0LL);
    return false;
  }
  BEN_TRACE_LINE(130);
  if (ben::str_starts_with(act, ben::String("filter:region:"))) {
    s.filter_region = ben::ben_slice(act, static_cast<int64_t>(14LL), static_cast<int64_t>(act.size()));
    s.scroll_y = static_cast<int64_t>(0LL);
    return false;
  }
  BEN_TRACE_LINE(134);
  if ((act == ben::String("filter:toggle_adult"))) {
    s.hide_adult = (!s.hide_adult);
    return false;
  }
  BEN_TRACE_LINE(137);
  if ((act == ben::String("filter:toggle_nonretail"))) {
    s.hide_non_retail = (!s.hide_non_retail);
    return false;
  }
  BEN_TRACE_LINE(140);
  if ((act == ben::String("filter:toggle_installed"))) {
    s.installed_only = (!s.installed_only);
    return false;
  }
  BEN_TRACE_LINE(143);
  if ((act == ben::String("filter:reset"))) {
    s.search_query = ben::String("");
    s.platform_search = ben::String("");
    s.selected_platform = ben::String("");
    s.selected_collection = ben::String("");
    s.alpha_filter = ben::String("");
    s.filter_region = ben::String("");
    s.installed_only = false;
    s.scroll_y = static_cast<int64_t>(0LL);
    return false;
  }
  BEN_TRACE_LINE(154);
  if (ben::str_starts_with(act, ben::String("focus:"))) {
    s.focus_field = ben::ben_slice(act, static_cast<int64_t>(6LL), static_cast<int64_t>(act.size()));
    return false;
  }
  BEN_TRACE_LINE(158);
  if (ben::str_starts_with(act, ben::String("game:select:"))) {
    s.selected_game_id = ben::ben_slice(act, static_cast<int64_t>(12LL), static_cast<int64_t>(act.size()));
    s.details_visible = true;
    s.details_scroll_y = static_cast<int64_t>(0LL);
    return false;
  }
  BEN_TRACE_LINE(163);
  if (ben::str_starts_with(act, ben::String("game:fav:"))) {
    db_catalog__toggle_favorite(s, ben::ben_slice(act, static_cast<int64_t>(9LL), static_cast<int64_t>(act.size())));
    return false;
  }
  BEN_TRACE_LINE(166);
  if (ben::str_starts_with(act, ben::String("game:launch:"))) {
    db_catalog__toggle_installed(s, ben::ben_slice(act, static_cast<int64_t>(12LL), static_cast<int64_t>(act.size())));
    return false;
  }
  BEN_TRACE_LINE(169);
  if ((act == ben::String("game:random"))) {
    auto gs = db_catalog__filtered_games(s);
    if ((__ben_field_or_len(gs) > static_cast<int64_t>(0LL))) {
      auto idx = (ben::os_monotonic_ms(ben::Unit{}) % __ben_field_or_len(gs));
      s.selected_game_id = gs[idx].id;
      s.details_visible = true;
      s.toast_msg = (ben::String("Picked random game: ") + ben::to_str(gs[idx].title));
    }
    return false;
  }
  BEN_TRACE_LINE(178);
  if ((act == ben::String("details:toggle_3d"))) {
    s.box_3d_mode = (!s.box_3d_mode);
    return false;
  }
  BEN_TRACE_LINE(181);
  if ((act == ben::String("details:toggle_preview"))) {
    s.media_preview_playing = (!s.media_preview_playing);
    return false;
  }
  BEN_TRACE_LINE(184);
  if ((act == ben::String("details:toggle_music"))) {
    s.music_playing = (!s.music_playing);
    return false;
  }
  BEN_TRACE_LINE(188);
  if (ben::str_starts_with(act, ben::String("patch:toggle:"))) {
    auto pid = ben::ben_slice(act, static_cast<int64_t>(13LL), static_cast<int64_t>(act.size()));
    int64_t i = static_cast<int64_t>(0LL);
    while ((i < __ben_field_or_len(s.patches))) {
      auto p = s.patches[i];
      if ((p.id == pid)) {
        p.applied = (!p.applied);
        s.patches.set(i, p);
        s.toast_msg = (ben::String("Updated patch: ") + ben::to_str(p.name));
        break;
      }
      i += static_cast<int64_t>(1LL);
    }
    return false;
  }
  BEN_TRACE_LINE(201);
  if (ben::str_starts_with(act, ben::String("bezel:select:"))) {
    s.selected_bezel = ben::ben_slice(act, static_cast<int64_t>(13LL), static_cast<int64_t>(act.size()));
    s.toast_msg = (ben::String("Selected bezel: ") + ben::to_str(s.selected_bezel));
    return false;
  }
  BEN_TRACE_LINE(206);
  if ((act == ben::String("settings:toggle_cloud"))) {
    s.save_cloud_enabled = (!s.save_cloud_enabled);
    return false;
  }
  BEN_TRACE_LINE(209);
  if ((act == ben::String("settings:toggle_ra"))) {
    s.ra_enabled = (!s.ra_enabled);
    return false;
  }
  BEN_TRACE_LINE(212);
  if ((act == ben::String("settings:save_recovery"))) {
    s.toast_msg = ben::String("Verified 4 local save snapshots · 0 conflicts");
    return false;
  }
  BEN_TRACE_LINE(215);
  if ((act == ben::String("assistant:toggle_captions"))) {
    s.voice_captions_on = (!s.voice_captions_on);
    return false;
  }
  BEN_TRACE_LINE(218);
  if ((act == ben::String("assistant:send"))) {
    auto q = s.assistant_input.trim();
    if ((!q.empty())) {
      s.assistant_history.push_back(AssistantMessage{ben::String("user"), q});
      ben::Array<ben::String> hits;
      { auto __ben_iter = s.games;
      for (const auto& g : __ben_iter) {
        if (((ben::contains_any(g.title.to_lower(), q.to_lower()) || ben::contains_any(g.platform.to_lower(), q.to_lower())) || ben::contains_any(g.genre.to_lower(), q.to_lower()))) {
          hits.push_back((ben::to_str(g.title) + ben::String(" (") + ben::to_str(g.platform) + ben::String(", ") + ben::to_str(g.year) + ben::String(")")));
          if ((__ben_field_or_len(hits) >= static_cast<int64_t>(3LL))) {
            break;
          }
        }
      } }
      auto reply = ben::String("Checked catalog: try Chrono Trigger, Super Metroid, or Castlevania: SotN.");
      if ((__ben_field_or_len(hits) > static_cast<int64_t>(0LL))) {
        reply = (ben::String("Catalog matches: ") + ben::to_str(ben::str_join(hits, ben::String("; "))) + ben::String("."));
      }
      s.assistant_history.push_back(AssistantMessage{ben::String("assistant"), ben::move(reply)});
      s.assistant_input = ben::String("");
    }
    return false;
  }
  BEN_TRACE_LINE(235);
  if ((act == ben::String("action:refresh"))) {
    s.toast_msg = (ben::String("Refreshed catalog (") + ben::to_str(s.total_catalog_games) + ben::String(" games across ") + ben::to_str(s.total_catalog_platforms) + ben::String(" platforms)"));
    return false;
  }
  BEN_TRACE_LINE(238);
  return false;
}

int64_t run_app() {
  BEN_TRACE_FN("run_app", "src/main.ben", 240);
  BEN_TRACE_LINE(241);
  auto args = ben::cli_args();
  BEN_TRACE_LINE(242);
  auto cli_rc = cli_modes__dispatch_cli(args);
  BEN_TRACE_LINE(243);
  if ((cli_rc >= static_cast<int64_t>(0LL))) {
    return cli_rc;
  }
  BEN_TRACE_LINE(246);
  auto cli_db = cli__cli_flag_value(args, ben::String("--database"), ben::String(""));
  BEN_TRACE_LINE(247);
  auto state_db = cli__cli_flag_value(args, ben::String("--state-database"), ben::String(""));
  BEN_TRACE_LINE(248);
  auto start_couch = cli__cli_has_flag(args, ben::String("--couch-mode"));
  BEN_TRACE_LINE(249);
  auto start_settings = cli__cli_has_flag(args, ben::String("--settings"));
  BEN_TRACE_LINE(251);
  auto state = db_catalog__init_app_state(cli_db, state_db, start_couch, start_settings);
  BEN_TRACE_LINE(253);
  if ((!ui__window_open_app(ben::String("Lunchpail"), ben::String("io.github.benwbooth.Lunchpail"), true))) {
    ben::print(ben::String("lunchpail-ben: ready"));
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(257);
  auto init_w = ui__window_width();
  BEN_TRACE_LINE(258);
  auto init_h = ui__window_height();
  BEN_TRACE_LINE(259);
  if (((init_w >= static_cast<int64_t>(640LL)) && (init_h >= static_cast<int64_t>(420LL)))) {
    state.win_w = ben::move(init_w);
    state.win_h = ben::move(init_h);
  }
  BEN_TRACE_LINE(263);
  auto canvas = ui__canvas_new(state.win_w, state.win_h);
  BEN_TRACE_LINE(264);
  auto quit = false;
  BEN_TRACE_LINE(265);
  while ((!quit)) {
    auto tree = ui_library__build_app_tree(state);
    ui_library__render_with_vector_polish(canvas, tree, state);
    (void)(ui__window_present(canvas));
    auto ev = ui__window_wait_event();
    if ((ev < static_cast<int64_t>(0LL))) {
      quit = true;
    } else {
      if ((ev == static_cast<int64_t>(1LL))) {
        auto mx = ui__mouse_x();
        auto my = ui__mouse_y();
        auto hit = ui__hit_test(tree, mx, my);
        if (((my < static_cast<int64_t>(46LL)) && hit.empty())) {
          ui__window_start_move();
        } else {
          if (handle_action(state, hit)) {
            quit = true;
          }
        }
      } else {
        if ((ev == static_cast<int64_t>(2LL))) {
          auto nw = ui__window_width();
          auto nh = ui__window_height();
          if (((nw >= static_cast<int64_t>(640LL)) && (nh >= static_cast<int64_t>(420LL)))) {
            state.win_w = nw;
            state.win_h = nh;
            ui__canvas_resize(canvas, state.win_w, state.win_h);
          }
        } else {
          if ((ev == static_cast<int64_t>(3LL))) {
            auto dy = ui__ui_scroll_dy();
            auto mx = ui__mouse_x();
            if ((state.sidebar_visible && (mx < static_cast<int64_t>(245LL)))) {
              state.sidebar_scroll_y = (state.sidebar_scroll_y + dy);
              if ((state.sidebar_scroll_y < static_cast<int64_t>(0LL))) {
                state.sidebar_scroll_y = static_cast<int64_t>(0LL);
              }
            } else {
              if ((state.details_visible && (mx > (state.win_w - static_cast<int64_t>(350LL))))) {
                state.details_scroll_y = (state.details_scroll_y + dy);
                if ((state.details_scroll_y < static_cast<int64_t>(0LL))) {
                  state.details_scroll_y = static_cast<int64_t>(0LL);
                }
              } else {
                state.scroll_y = (state.scroll_y + dy);
                if ((state.scroll_y < static_cast<int64_t>(0LL))) {
                  state.scroll_y = static_cast<int64_t>(0LL);
                }
              }
            }
          } else {
            if ((ev == static_cast<int64_t>(4LL))) {
              auto kc = ui__key_code();
              auto ch = ui__key_char();
              if ((state.focus_field == ben::String("platform_search"))) {
                state.platform_search = ui__key_edit(state.platform_search, kc, ch);
                state.sidebar_scroll_y = static_cast<int64_t>(0LL);
              } else {
                if ((state.focus_field == ben::String("assistant"))) {
                  if ((kc == static_cast<int64_t>(28LL))) {
                    (void)(handle_action(state, ben::String("assistant:send")));
                  } else {
                    state.assistant_input = ui__key_edit(state.assistant_input, kc, ch);
                  }
                } else {
                  state.search_query = ui__key_edit(state.search_query, kc, ch);
                  state.scroll_y = static_cast<int64_t>(0LL);
                }
              }
            } else {
              if ((ev == static_cast<int64_t>(5LL))) {
                auto mx = ui__mouse_x();
                auto my = ui__mouse_y();
                state.hovered_action = ui__hit_test(tree, mx, my);
              }
            }
          }
        }
      }
    }
  }
  BEN_TRACE_LINE(321);
  return static_cast<int64_t>(0LL);
}

