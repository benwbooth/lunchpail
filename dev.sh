#!/usr/bin/env bash
# Keep a live Lunchpail running while you edit code, via devloop
# (~/src/home-services/devloop). Every change to crates/, vendor/ or the
# inference build rebuilds incrementally; once the build succeeds the running
# Lunchpail is swapped for the new one, and a failed build leaves it alone.
# The build is the one the Lunchpail launcher runs (target/debug, optimized:
# see [profile.dev] in Cargo.toml). Shows the log here; Ctrl+C stops it.
exec "$HOME/src/home-services/devloop/devloop" dev lunchpail "$@"
