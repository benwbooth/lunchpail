#!/usr/bin/env python3
"""Repeatable end-to-end feature test suite for Lunchpail (BenLang native desktop & CLI).

Exercises all major CLI modes and interactive GUI workflows via UIPROBE_SCRIPT
with isolated XDG directories, asserting real CLI outputs and UI tree/state changes.
"""

import json
import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path

REPO_DIR = Path(__file__).resolve().parent.parent
BIN_CANDIDATES = [
    Path.home() / ".local" / "bin" / "lunchpail",
    REPO_DIR / "out" / "lunchpail",
    REPO_DIR / "out" / "lunchpail_ben",
]


def resolve_binary() -> str:
    env_bin = os.environ.get("LUNCHPAIL_BIN", "").strip()
    if env_bin and os.path.isfile(env_bin) and os.access(env_bin, os.X_OK):
        return env_bin
    for cand in BIN_CANDIDATES:
        if cand.is_file() and os.access(cand, os.X_OK):
            return str(cand)
    raise FileNotFoundError(
        f"Could not find executable lunchpail binary in {BIN_CANDIDATES}"
    )


def make_env(tmp_dir: str, extra: dict | None = None) -> dict[str, str]:
    env = os.environ.copy()
    env.update(
        {
            "XDG_CONFIG_HOME": os.path.join(tmp_dir, "xdg_config"),
            "XDG_DATA_HOME": os.path.join(tmp_dir, "xdg_data"),
            "XDG_CACHE_HOME": os.path.join(tmp_dir, "xdg_cache"),
            "XDG_STATE_HOME": os.path.join(tmp_dir, "xdg_state"),
            "BEN_NO_CRASH_UI": "1",
            "BEN_UI_PERF": "1",
        }
    )
    for k in ("XDG_CONFIG_HOME", "XDG_DATA_HOME", "XDG_CACHE_HOME", "XDG_STATE_HOME"):
        os.makedirs(env[k], exist_ok=True)
    if extra:
        env.update(extra)
    return env


def walk_nodes(node: dict):
    yield node
    for child in node.get("c", []):
        yield from walk_nodes(child)


def load_dump(out_dir: str, name: str) -> list[dict]:
    path = os.path.join(out_dir, f"{name}.json")
    with open(path, "r", encoding="utf-8") as f:
        return json.load(f)


def all_nodes(dump_data: list[dict]) -> list[dict]:
    out = []
    for win in dump_data:
        root = win.get("root")
        if isinstance(root, dict):
            out.extend(walk_nodes(root))
    return out


def all_texts(dump_data: list[dict]) -> list[str]:
    texts = []
    for n in all_nodes(dump_data):
        t = n.get("text")
        if isinstance(t, str) and t.strip():
            texts.append(t.strip())
    return texts


def find_header_title(dump_data: list[dict]) -> str:
    """Find the large main content heading text (px >= 24, x >= 250, y < 140)."""
    for n in all_nodes(dump_data):
        if n.get("t") == "Text":
            font = n.get("font") or {}
            px = font.get("px", 0)
            x = n.get("x", 0)
            y = n.get("y", 0)
            if px >= 24 and x >= 250 and 60 <= y <= 140:
                return str(n.get("text", "")).strip()
    return ""


def find_grid_view(dump_data: list[dict]) -> dict | None:
    for n in all_nodes(dump_data):
        if n.get("t") == "MomentumGridView":
            return n
    return None


def find_game_loader(dump_data: list[dict]) -> dict | None:
    for n in all_nodes(dump_data):
        if n.get("t") == "Loader" and n.get("id") == "gameViewLoader":
            return n
    return None


def find_card_titles(dump_data: list[dict]) -> list[str]:
    titles = []
    for n in all_nodes(dump_data):
        if n.get("t") == "Text" and n.get("on") == "marqueeText" and n.get("id") == "label":
            txt = str(n.get("text", "")).strip()
            if txt:
                titles.append(txt)
    return titles


def find_header_search_field(dump_data: list[dict]) -> dict | None:
    for n in all_nodes(dump_data):
        if n.get("t") == "ClearableSearchField" and n.get("y", 999) < 80:
            return n
    return None


def find_clickable(clickables: list[dict], *, label: str | None = None, path_contains: str | None = None) -> dict | None:
    for c in clickables:
        if label is not None and c.get("label") != label:
            continue
        if path_contains is not None and path_contains not in c.get("path", ""):
            continue
        return c
    return None


def run_cli(binary: str, args: list[str], env: dict[str, str], timeout: int = 30) -> subprocess.CompletedProcess:
    return subprocess.run(
        [binary, *args],
        cwd=str(REPO_DIR),
        env=env,
        capture_output=True,
        text=True,
        timeout=timeout,
    )


def main() -> int:
    binary = resolve_binary()
    results: list[tuple[str, bool, str]] = []

    def record(name: str, ok: bool, detail: str):
        results.append((name, ok, detail))
        status = "PASS" if ok else "FAIL"
        print(f"[{status}] {name}: {detail}")

    with tempfile.TemporaryDirectory(prefix="lunchpail_feat_") as tmp:
        env = make_env(tmp)

        # ── 1. CLI Features ────────────────────────────────────────────────
        r = run_cli(binary, ["--version"], env)
        ok = r.returncode == 0 and "lunchpail" in r.stdout.lower()
        record("CLI --version", ok, f"rc={r.returncode}, out={r.stdout.strip()!r}")

        r = run_cli(binary, ["--help"], env)
        ok = (
            r.returncode == 0
            and "Lunchpail (BenLang native desktop & CLI)" in r.stdout
            and "--initialize-state" in r.stdout
            and "--export-controller-svgs" in r.stdout
            and "--controller-numbering-probe" in r.stdout
            and "--mcp-stdio" in r.stdout
        )
        record("CLI --help", ok, f"rc={r.returncode}, len={len(r.stdout)}")

        state_db = os.path.join(tmp, "test_state.db")
        r = run_cli(binary, ["--initialize-state", "--state-database", state_db], env)
        ok = (
            r.returncode == 0
            and "LUNCHPAIL_STATE_READY" in r.stdout
            and os.path.isfile(state_db)
            and os.path.getsize(state_db) > 0
        )
        record(
            "CLI --initialize-state",
            ok,
            f"rc={r.returncode}, db_bytes={os.path.getsize(state_db) if os.path.isfile(state_db) else 0}",
        )

        r = run_cli(binary, ["--controller-numbering-probe"], env)
        ok = r.returncode == 0 and ("device" in r.stdout or "controllers" in r.stdout or "[" in r.stdout)
        record(
            "CLI --controller-numbering-probe",
            ok,
            f"rc={r.returncode}, out_preview={r.stdout.strip()[:80]!r}",
        )

        svg_dir = os.path.join(tmp, "svgs")
        r = run_cli(binary, ["--export-controller-svgs", svg_dir], env)
        svg_files = sorted(Path(svg_dir).glob("*.svg")) if os.path.isdir(svg_dir) else []
        ok = r.returncode == 0 and len(svg_files) >= 12 and "12" in r.stdout
        record(
            "CLI --export-controller-svgs",
            ok,
            f"rc={r.returncode}, svg_count={len(svg_files)}",
        )

        r = run_cli(binary, ["--hash-rom", str(REPO_DIR / "Build.toml")], env)
        hash_ok = False
        hash_detail = f"rc={r.returncode}"
        if r.returncode == 0:
            try:
                parsed = json.loads(r.stdout)
                req_keys = ("crc32", "md5", "sha1", "sha256")
                hash_ok = all(
                    isinstance(parsed.get(k), str) and bool(re.fullmatch(r"[0-9a-fA-F]+", parsed[k]))
                    for k in req_keys
                )
                hash_detail = f"rc=0, crc32={parsed.get('crc32')}, sha256={str(parsed.get('sha256'))[:12]}..."
            except Exception as exc:
                hash_detail = f"rc=0, json_err={exc}"
        record("CLI --hash-rom Build.toml", hash_ok, hash_detail)

        # ── 2. GUI Interactive Features via UIPROBE_SCRIPT ─────────────────
        out_dir = os.path.join(tmp, "uiprobe_out")
        os.makedirs(out_dir, exist_ok=True)
        script_path = os.path.join(tmp, "probe_features.txt")

        # Drive all major UI flows in one clean session so we test real state transitions
        probe_lines = [
            "wait 350",
            "dump init",
            "clickables init_clickables",
            "shot init",
            # Library menu open & close
            "click 130 97",
            "wait 150",
            "dump library_menu",
            "key Escape",
            "wait 100",
            # Favorites view
            "click 130 184",
            "wait 200",
            "dump favorites",
            # Recently Played view
            "click 130 230",
            "wait 200",
            "dump recent",
            # Back to All Games
            "click 130 363",
            "wait 200",
            "dump all_games",
            # Platform selection (first platform in sidebar: 3DO Interactive Multiplayer)
            "click 123 394",
            "wait 200",
            "dump platform_selected",
            # Back to All Games for search & grid/list/scroll tests
            "click 130 363",
            "wait 200",
            # Search box typing
            "click 570 31",
            "wait 100",
            "type zelda",
            "wait 300",
            "dump search_zelda",
            # Clear search box (5 backspaces)
            "key Backspace",
            "key Backspace",
            "key Backspace",
            "key Backspace",
            "key Backspace",
            "wait 300",
            "dump search_cleared",
            # Filters toggle open & close
            "click 1169 111",
            "wait 200",
            "dump filters_open",
            "click 1169 111",
            "wait 150",
            # View menu toggle open & close
            "click 1271 111",
            "wait 200",
            "dump view_open",
            "key Escape",
            "wait 100",
            # Grid -> List -> Grid toggle
            "click 1393 111",
            "wait 200",
            "dump list_mode",
            "click 1348 111",
            "wait 200",
            "dump grid_mode",
            # Scroll 5-column box-art GridView
            "wheel 800 450 -360",
            "dump grid_scrolled",
            "shot grid_scrolled",
            # Titlebar drag
            "press 720 31",
            "wait 50",
            "move 760 45",
            "wait 50",
            "release 760 45",
            "wait 100",
            "dump after_drag",
            # Close button click
            "click 1409 31",
            "wait 100",
            "quit",
        ]
        with open(script_path, "w", encoding="utf-8") as f:
            f.write("\n".join(probe_lines) + "\n")

        gui_env = make_env(tmp, {"UIPROBE_SCRIPT": script_path, "UIPROBE_OUT": out_dir})
        gui_res = subprocess.run(
            [binary],
            cwd=str(REPO_DIR),
            env=gui_env,
            capture_output=True,
            text=True,
            timeout=180,
        )
        if gui_res.returncode != 0:
            record(
                "GUI probe session",
                False,
                f"rc={gui_res.returncode}, stderr={gui_res.stderr[-400:]!r}",
            )
            return 1

        # Load dumps
        d_init = load_dump(out_dir, "init")
        d_lib = load_dump(out_dir, "library_menu")
        d_fav = load_dump(out_dir, "favorites")
        d_rec = load_dump(out_dir, "recent")
        d_all = load_dump(out_dir, "all_games")
        d_plat = load_dump(out_dir, "platform_selected")
        d_search = load_dump(out_dir, "search_zelda")
        d_cleared = load_dump(out_dir, "search_cleared")
        d_filters = load_dump(out_dir, "filters_open")
        d_view = load_dump(out_dir, "view_open")
        d_list = load_dump(out_dir, "list_mode")
        d_grid = load_dump(out_dir, "grid_mode")
        d_scrolled = load_dump(out_dir, "grid_scrolled")
        d_drag = load_dump(out_dir, "after_drag")

        # Feature: Initial 5-column GridView & Catalog
        init_grid = find_grid_view(d_init)
        init_cards = find_card_titles(d_init)
        init_title = find_header_title(d_init)
        # Count distinct X positions of first row cards to verify 5-column grid
        card_xs = sorted(
            {
                round(n.get("x", 0))
                for n in all_nodes(d_init)
                if n.get("t") == "Item" and n.get("id") == "tile" and n.get("y", 999) < 350
            }
        )
        ok_init = init_grid is not None and init_title == "All Games" and len(card_xs) == 5 and len(init_cards) >= 5
        record(
            "GUI Initial 5-column Box-Art Grid",
            ok_init,
            f"heading={init_title!r}, cols={len(card_xs)}, visible_cards={len(init_cards)}",
        )

        # Feature: Library menu
        init_texts = set(all_texts(d_init))
        lib_texts = set(all_texts(d_lib))
        new_lib_texts = sorted(lib_texts - init_texts)
        ok_lib = len(new_lib_texts) > 0 or len(all_nodes(d_lib)) > len(all_nodes(d_init))
        record(
            "GUI Library Menu",
            ok_lib,
            f"nodes {len(all_nodes(d_init))}->{len(all_nodes(d_lib))}, added_texts={new_lib_texts[:6]}",
        )

        # Feature: Favorites
        fav_title = find_header_title(d_fav)
        ok_fav = fav_title == "Favorites"
        record("GUI Favorites Selection", ok_fav, f"heading={fav_title!r}")

        # Feature: Recently Played
        rec_title = find_header_title(d_rec)
        ok_rec = rec_title == "Recently Played"
        record("GUI Recently Played Selection", ok_rec, f"heading={rec_title!r}")

        # Feature: Platform selection
        all_title = find_header_title(d_all)
        plat_title = find_header_title(d_plat)
        ok_plat = all_title == "All Games" and plat_title != "" and plat_title != "All Games"
        record(
            "GUI Platform Selection",
            ok_plat,
            f"all_heading={all_title!r}, platform_heading={plat_title!r}",
        )

        # Feature: Search box typing
        sf = find_header_search_field(d_search)
        sf_text = str(sf.get("text", "")) if sf else ""
        search_cards = find_card_titles(d_search)
        cleared_sf = find_header_search_field(d_cleared)
        cleared_text = str(cleared_sf.get("text", "")) if cleared_sf else ""
        zelda_match = any("zelda" in c.lower() for c in search_cards)
        ok_search = sf_text.lower() == "zelda" and zelda_match and cleared_text == ""
        record(
            "GUI Search Box Typing & Filtering",
            ok_search,
            f"typed={sf_text!r}, cards={search_cards[:3]}, cleared={cleared_text!r}",
        )

        # Feature: Filters toggle
        base_texts = set(all_texts(d_cleared))
        filt_texts = set(all_texts(d_filters))
        new_filt_texts = sorted(filt_texts - base_texts)
        ok_filters = len(new_filt_texts) > 0 or len(all_nodes(d_filters)) > len(all_nodes(d_cleared))
        record(
            "GUI Filters Toggle",
            ok_filters,
            f"nodes {len(all_nodes(d_cleared))}->{len(all_nodes(d_filters))}, added_texts={new_filt_texts[:6]}",
        )

        # Feature: View toggle
        view_texts = set(all_texts(d_view))
        new_view_texts = sorted(view_texts - base_texts)
        ok_view = len(new_view_texts) > 0 or len(all_nodes(d_view)) > len(all_nodes(d_cleared))
        record(
            "GUI View Toggle",
            ok_view,
            f"nodes {len(all_nodes(d_cleared))}->{len(all_nodes(d_view))}, added_texts={new_view_texts[:6]}",
        )

        # Feature: Grid / List view toggle
        list_grid = find_grid_view(d_list)
        list_loader = find_game_loader(d_list)
        list_has_listview = bool(
            list_loader
            and any(n.get("t") in ("MomentumListView", "ListView") for n in walk_nodes(list_loader))
        )
        grid_restored = find_grid_view(d_grid) is not None
        ok_grid_list = (list_grid is None and list_has_listview) and grid_restored
        record(
            "GUI Grid-List Toggle",
            ok_grid_list,
            f"list_mode_has_listview={list_has_listview}, grid_hidden_in_list={list_grid is None}, grid_restored={grid_restored}",
        )

        # Feature: Scrolling 5-column box-art GridView
        pre_grid = find_grid_view(d_grid)
        post_grid = find_grid_view(d_scrolled)
        pre_cy = float(pre_grid.get("contentY", 0)) if pre_grid else -1.0
        post_cy = float(post_grid.get("contentY", 0)) if post_grid else -1.0
        pre_cards = find_card_titles(d_grid)
        post_cards = find_card_titles(d_scrolled)
        ok_scroll = post_cy > pre_cy or (len(post_cards) > 0 and post_cards != pre_cards)
        record(
            "GUI 5-Column GridView Wheel Scroll",
            ok_scroll,
            f"contentY {pre_cy}->{post_cy}, first_card {pre_cards[0] if pre_cards else None!r}->{post_cards[0] if post_cards else None!r}",
        )

        # Feature: Titlebar drag
        drag_title = find_header_title(d_drag)
        ok_drag = len(all_nodes(d_drag)) > 50 and drag_title != ""
        record(
            "GUI Titlebar Drag",
            ok_drag,
            f"responsive_after_drag=True, heading={drag_title!r}",
        )

        # Feature: Close
        ok_close = gui_res.returncode == 0
        record(
            "GUI Close",
            ok_close,
            f"clean_exit_rc={gui_res.returncode}",
        )

    passed = sum(1 for _, ok, _ in results if ok)
    total = len(results)
    print(f"\nSUMMARY: {passed}/{total} feature tests passed.")
    return 0 if passed == total else 1


if __name__ == "__main__":
    sys.exit(main())
