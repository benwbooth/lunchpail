{
  description = "Lunchpail canonical game database and native frontend";

  inputs = {
    nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";
    # LaunchBox's arcade list, which the app's arcade lookup is generated
    # from (launchbox-data/ is ignored by git: not ours to publish). Ben's
    # local copy; elsewhere, --override-input arcade path:/your/Arcade.xml.
    arcade = {
      url = "path:/home/ben/src/lunchpail/launchbox-data/Arcade.xml";
      flake = false;
    };
    # Current Eden AppImages use DwarFS. Keep its NixOS extraction tool on a
    # known-good nixpkgs revision while the primary rolling input advances.
    nixpkgs-dwarfs.url = "github:NixOS/nixpkgs/a5cc6f2c37bf518436dc8d1c288ccd0c43c2f4c4";
    flake-utils.url = "github:numtide/flake-utils";
  };

  outputs = { self, nixpkgs, nixpkgs-dwarfs, flake-utils, arcade }:
    flake-utils.lib.eachSystem [ "x86_64-linux" "aarch64-linux" "aarch64-darwin" ] (system:
      let
        pkgs = import nixpkgs { inherit system; };
        onnxruntimeRocm = pkgs.onnxruntime.override { rocmSupport = true; };
        onnxruntimeForHost = if system == "x86_64-linux" then onnxruntimeRocm else pkgs.onnxruntime;
        dwarfsPkgs = import nixpkgs-dwarfs { inherit system; };
        dwarfs = dwarfsPkgs.dwarfs;
        sherpaArchives = {
          x86_64-linux = { target = "linux-x64"; sha256 = "e1fdc5b67530e15741ef897fa5ffff297056f3bf0c6d829a27af9225a4c4b5a6"; };
          aarch64-linux = { target = "linux-aarch64"; sha256 = "77983e3cf29aa60f2e531d249dbd01d15596530550c8db2e9e02fc6a655da6bb"; };
          aarch64-darwin = { target = "osx-arm64"; sha256 = "9091bf160dc7fdacedbc906b212badf53c2993f4e5277a0e03998e96c31d60da"; };
        };
        sherpaArchive = pkgs.fetchurl {
          url = "https://github.com/k2-fsa/sherpa-onnx/releases/download/v1.13.8/sherpa-onnx-v1.13.8-${sherpaArchives.${system}.target}-static-lib.tar.bz2";
          inherit (sherpaArchives.${system}) sha256;
        };
        sherpaLibraries = pkgs.runCommand "sherpa-onnx-1.13.8-static" { nativeBuildInputs = [ pkgs.bzip2 ]; } ''
          mkdir -p $out
          tar -xjf ${sherpaArchive} -C $out --strip-components=1
        '';
        # MAME's CHD core, linked so compressed disc images (CHD) work on every
        # host without a chdman install. libchdman-rs ships its static archives
        # as release assets; the URLs and hashes below are the pinned inputs,
        # and build.rs links whichever one matches the target triple.
        chdmanArchives = {
          x86_64-linux = {
            name = "libchdman_rs-x86_64-unknown-linux-gnu-glibc2.35.a";
            hash = "sha256-U0D05l0P0MQNWx3Txq0dXaplPdt/k6/7cPBIDLx4Ghc=";
          };
          aarch64-linux = {
            name = "libchdman_rs-aarch64-unknown-linux-gnu-glibc2.35.a";
            hash = "sha256-Xh5Y9nl4goWdvHhFFhIOdA4XhTm4GALTY4OJTNNH7Gw=";
          };
          aarch64-darwin = {
            name = "libchdman_rs-aarch64-apple-darwin.a";
            hash = "sha256-vLumhaclyOhG0zS/pt6To+4rHevQUtVWW856UBz+i+g=";
          };
        };
        chdmanArchive = pkgs.fetchurl {
          url = "https://github.com/danifunker/libchdman-rs/releases/download/v0.289.0/${chdmanArchives.${system}.name}";
          hash = chdmanArchives.${system}.hash;
        };
        # Qt 6.11's Flite discovery accidentally reads an empty environment.
        # Without this correction it ignores LD_LIBRARY_PATH and cannot find
        # Nix's voice libraries (there is deliberately no /usr/lib fallback).
        qtSpeech = if pkgs.stdenv.hostPlatform.isLinux then pkgs.qt6.qtspeech.overrideAttrs (old: {
          postPatch = (old.postPatch or "") + ''
            substituteInPlace src/plugins/tts/flite/qtexttospeech_flite_processor.cpp \
              --replace-warn 'const QProcessEnvironment pe;' 'const auto pe = QProcessEnvironment::systemEnvironment();'
          '';
        }) else pkgs.qt6.qtspeech;
        qtModules = with pkgs.qt6; [
          qtbase
          qtdeclarative
          qtimageformats
          qtmultimedia
          qtquick3d
          qtSpeech
          qtsvg
        ] ++ pkgs.lib.optionals pkgs.stdenv.hostPlatform.isLinux [
          qtwayland
          # The desktop Quick Controls style follows KDE's active widget
          # theme and color scheme instead of Qt's generic Linux Fusion style.
          pkgs.kdePackages.qqc2-desktop-style
        ];
        qtEnv = pkgs.qt6.env "lunchpail-qt-env" qtModules;
        workspaceVersion = (builtins.fromTOML (builtins.readFile ./Cargo.toml)).workspace.package.version;
        databaseTool = pkgs.rustPlatform.buildRustPackage {
          pname = "lunchpail-db";
          version = workspaceVersion;
          src = pkgs.lib.cleanSource ./.;
          cargoLock.lockFile = ./Cargo.lock;
          LUNCHPAIL_7Z = "${pkgs.p7zip}/bin/7z";
          # Link the pinned MAME CHD archive instead of compiling MAME or
          # downloading an asset inside the sandbox.
          LIBCHDMAN_PREBUILT_LOCAL_ARCHIVE = "${chdmanArchive}";
          cargoBuildFlags = [ "--package" "lunchpail-db" ];
          cargoTestFlags = [ "--package" "lunchpail-db" ];
        };
        controllerProbe = pkgs.rustPlatform.buildRustPackage {
          pname = "lunchpail-controller-probe";
          version = workspaceVersion;
          src = pkgs.lib.cleanSource ./.;
          cargoLock.lockFile = ./Cargo.lock;
          cargoBuildFlags = [ "--package" "lunchpail-controller-probe" ];
          cargoTestFlags = [ "--package" "lunchpail-controller-probe" ];
          meta = with pkgs.lib; {
            description = "Target-runtime SDL3 controller inventory for Lunchpail adapters";
            license = licenses.mit;
            mainProgram = "lunchpail-controller-probe";
            platforms = platforms.linux ++ platforms.darwin;
          };
        };
        cargoDeps = pkgs.rustPlatform.importCargoLock { lockFile = ./Cargo.lock; allowBuiltinFetchGit = true; };
        # Build in a persistent target directory (/var/tmp/cargo-nix, exposed
        # to the sandbox by the system flake) so rebuilds only recompile what
        # changed; devloop runs these same steps on the working tree at every
        # save, so the system's build of a commit compiles nothing.
        persistentCargo = name: cargoArgs: extra: ''
          runHook preBuild
          workDir=$TMPDIR/cargo-nix
          if [ -w /var/tmp/cargo-nix ]; then
            workDir=/var/tmp/cargo-nix/${name}
          fi
          # The store vendor copy only changes with Cargo.lock; the per-build
          # copy gets new mtimes, which would rebuild every dependency.
          # A fixed path for the vendored crates (a symlink, set under the lock
          # below): cargo fingerprints each dependency by its path, so a new
          # vendor folder in the store (any Cargo.lock change) rebuilt them all.
          sed -i "s|^directory = .*|directory = \"$workDir/vendor\"|" "$NIX_BUILD_TOP/.cargo/config.toml"
          (
            # Writable by everyone: each build may run as a different nixbld
            # user. Kept to this subshell so the outputs get normal modes.
            umask 000
            mkdir -p "$workDir/src" "$workDir/target"
            touch "$workDir"
            # One build at a time in this directory: devloop's builds of the
            # working tree (home-services devloop/nix-dev-build) run these
            # same steps, and two syncs into src/ would mix their files.
            exec {lock}>>"$workDir/.lock"
            flock "$lock"
            ln -sfn ${cargoDeps} "$workDir/vendor.new" && mv -fT "$workDir/vendor.new" "$workDir/vendor"
            # Nix seeds GCC with the output's hash (-frandom-seed), which
            # differs per commit and in devloop's builds; bindgen reruns on
            # any change to its clang flags, and everything above it with
            # it. A fixed seed keeps builds deterministic and reusable.
            for v in $(env | sed -n 's/^\([A-Za-z_][A-Za-z0-9_]*\)=.*-frandom-seed=.*/\1/p'); do
              case ''${!v} in *-frandom-seed=*)
                export "$v=$(sed 's/-frandom-seed=[^ ]*/-frandom-seed=${name}/g' <<<"''${!v}")" ;;
              esac
            done
            # Only rewrite files whose content changed (cargo checks mtimes).
            rsync -rc --no-times --no-perms --chmod=a+rwX --delete ./ "$workDir/src/"
            # mold links several times faster than the default linker.
            export RUSTFLAGS="''${RUSTFLAGS:-} -C link-arg=-fuse-ld=mold"
            # The linker wrapper rejects output paths outside the build dir.
            export NIX_ENFORCE_PURITY=0
            cd "$workDir/src"
            # cxx-qt copies its QML exports with fs::copy, which also
            # chmods the destination: that fails on a file left by another
            # nixbld user. The exports are regenerated every build anyway.
            rm -rf "$workDir/target/cxxqt"
            # Build scripts that copy files out of the read-only store
            # (fs::copy keeps the mode): libsqlite3-sys its bindings,
            # libssh2-sys and lzfse-sys their headers. A copy left by
            # another nixbld user is read-only to this one and the script
            # panics (lzfse.h, 2026-11-25). Any build-script run whose out/
            # holds a file this user can't write goes, fingerprint
            # included: with only out/ removed cargo still thinks the
            # script ran and the crate then fails to find its outputs.
            for d in "$workDir"/target/*/build/*; do
              [ -d "$d/out" ] || continue
              if [ -n "$(find "$d/out" -type f ! -writable -print -quit 2>/dev/null)" ]; then
                rm -rf "$d" "$(dirname "$(dirname "$d")")/.fingerprint/$(basename "$d")"
                continue
              fi
            done
            # fs::copy also chmods its destination, which only the owner
            # may: a writable file another nixbld user left in a build
            # script's out/ still fails (tree-sitter's stdlib-symbols.txt,
            # 2026-11-30). Copy such files over themselves (mode and times
            # kept) so this user owns them; cheaper than rerunning scripts.
            find "$workDir"/target -path '*/build/*/out/*' -type f ! -user "$(id -u)" -print0 2>/dev/null |
              while IFS= read -r -d "" f; do
                cp -p "$f" "$f.own" 2>/dev/null && mv -f "$f.own" "$f" || rm -f "$f.own"
              done
            # A build script that copies a read-only file out of the store
            # (libsqlite3-sys's bindgen.rs) leaves a read-only copy, and its next
            # run can't copy over it: make such files writable first.
            find "$workDir"/target -path '*/build/*/out/*' -type f -user "$(id -u)" ! -perm -u+w \
              -exec chmod a+rwX {} + 2>/dev/null || true
            # The dev profile for incremental builds, but optimized as for
            # everyday use (it's the installed app): -O3, no debug info, no
            # debug assertions or overflow checks, whatever Cargo.toml's
            # dev profile says (it's for quick test builds).
            CARGO_PROFILE_DEV_OPT_LEVEL=3 CARGO_PROFILE_DEV_DEBUG=false \
            CARGO_PROFILE_DEV_DEBUG_ASSERTIONS=false CARGO_PROFILE_DEV_OVERFLOW_CHECKS=false \
            CARGO_HOME="$NIX_BUILD_TOP/.cargo" CARGO_TARGET_DIR="$workDir/target" \
              cargo build ${cargoArgs} --offline --locked -j "$NIX_BUILD_CORES"
            ${extra}
            find "$workDir/target" -mindepth 1 -user "$(id -u)" ! -perm -o+w -exec chmod a+rwX {} + 2>/dev/null || true
          )
          ln -sfn "$workDir/target" target
          runHook postBuild
        '';
        frontend = pkgs.rustPlatform.buildRustPackage {
          pname = "lunchpail";
          version = workspaceVersion;
          src = pkgs.lib.cleanSource ./.;
          inherit cargoDeps;
          nativeBuildInputs = with pkgs; [
            cmake
            ninja
            p7zip
            pkg-config
            rustPlatform.bindgenHook
            python3
            qt6.wrapQtAppsHook
            rsync
            mold
            flock
          ] ++ pkgs.lib.optionals pkgs.stdenv.hostPlatform.isLinux [ pkgs.shaderc ];
          # NixOS 26.11's cargo hook sets AWS_LC_SYS_USE_SYSTEM=1: provide aws-lc.
          buildInputs = qtModules ++ [ onnxruntimeForHost pkgs.aws-lc ]
            ++ pkgs.lib.optionals pkgs.stdenv.hostPlatform.isLinux [
            dwarfs
            pkgs.systemd
            pkgs.alsa-lib
            pkgs.spirv-headers
            pkgs.vulkan-headers
            pkgs.vulkan-loader
          ];
          SHERPA_ONNX_LIB_DIR = "${sherpaLibraries}/lib";
          dontUseCmakeConfigure = true;
          dontUseNinjaBuild = true;
          dontUseNinjaInstall = true;
          QMAKE = "${qtEnv}/bin/qmake";
          ORT_LIB_PATH = "${onnxruntimeForHost}/lib";
          ORT_DYLIB_PATH = "${onnxruntimeForHost}/lib/${if pkgs.stdenv.hostPlatform.isDarwin then "libonnxruntime.dylib" else "libonnxruntime.so"}";
          ORT_PREFER_DYNAMIC_LINK = "1";
          LIBCHDMAN_PREBUILT_LOCAL_ARCHIVE = "${chdmanArchive}";
          LUNCHPAIL_ARCADE_XML = "${arcade}";
          LUNCHPAIL_SDL3_LIBRARY = "${pkgs.lib.getLib pkgs.sdl3}/lib/${if pkgs.stdenv.hostPlatform.isDarwin then "libSDL3.dylib" else "libSDL3.so.0"}";
          # Release builds embed the exact flake revision for the UI build
          # label; the build time is stamped in preBuild.
          preBuild = ''
            export PATH="${qtEnv}/bin:${qtEnv}/libexec:$PATH"
            export QMAKE="${qtEnv}/bin/qmake"
            export QT_INCLUDE_PATH="${qtEnv}/include"
            export QT_LIBEXEC_PATH="${qtEnv}/libexec"
            # Stamp the real build time into the binary for the window's build
            # label. Nix caches by derivation, so an unchanged input keeps the
            # existing build; a source change produces the new timestamp.
          '';
          # The dev profile, optimized (persistentCargo), then the inference
          # workers (release, no LTO) in the same persistent folder.
          buildPhase = persistentCargo "lunchpail"
            "--profile dev --package lunchpail-app --package lunchpail-controller-probe --bin lunchpail --bin lunchpail-controller-probe ${pkgs.lib.optionalString (system == "x86_64-linux") "--features rocm-ocr"}"
            ''
              CARGO_HOME="$NIX_BUILD_TOP/.cargo" CARGO_PROFILE_RELEASE_LTO=false \
                python3 packaging/build-inference.py --offline --target ${pkgs.stdenv.hostPlatform.rust.rustcTarget} \
                  --target-root "$workDir/target/inference" --output "$workDir/target/inference"
            '';
          # (Its tests are a separate build: run them with cargo test.)
          installPhase = ''
            runHook preInstall
            install -Dm755 target/debug/lunchpail $out/bin/lunchpail
            install -Dm755 target/debug/lunchpail-controller-probe $out/bin/lunchpail-controller-probe
            runHook postInstall
          '';
          doCheck = false;
          checkPhase = ''
            runHook preCheck
            export QML2_IMPORT_PATH="${qtEnv}/lib/qt-6/qml"
            export QML_IMPORT_PATH="${qtEnv}/lib/qt-6/qml"
            export QT_PLUGIN_PATH="${qtEnv}/lib/qt-6/plugins"
            export XDG_CACHE_HOME="$TMPDIR/lunchpail-test-cache"
            # Display-session tests write private RetroArch appendconfigs via
            # ProjectDirs. A Nix build has no writable user home.
            export XDG_DATA_HOME="$TMPDIR/lunchpail-test-data"
            mkdir -p "$XDG_CACHE_HOME" "$XDG_DATA_HOME"
            QT_QPA_PLATFORM=offscreen qmltestrunner \
              -input crates/lunchpail-app/tests/qml
            # Include Lunchpail's C++ text snapping, which ordinary QML tests
            # do not install. Repeated release changes must not drift labels.
            "$QT_LIBEXEC_PATH/moc" crates/lunchpail-app/tests/button_labels.cpp \
              -o "$TMPDIR/button_labels.moc"
            $CXX -std=c++17 -fPIC crates/lunchpail-app/tests/button_labels.cpp \
              -Icrates/lunchpail-app/include -I"$TMPDIR" \
              $(pkg-config --cflags --libs Qt6QuickTest Qt6Quick Qt6Qml Qt6Gui Qt6Core) \
              -o "$TMPDIR/button-label-tests"
            QT_QPA_PLATFORM=offscreen QT_SCALE_FACTOR=1.3 "$TMPDIR/button-label-tests" \
              -input crates/lunchpail-app/tests/qml/tst_button_labels.qml
            $CXX -std=c++17 -fPIC crates/lunchpail-app/tests/ui_settings_migration.cpp \
              -Icrates/lunchpail-app/include $(pkg-config --cflags --libs Qt6Core) \
              -o "$TMPDIR/ui-settings-migration-tests"
            "$TMPDIR/ui-settings-migration-tests"
            cargo test --package lunchpail-app --lib --release \
              ${pkgs.lib.optionalString (system == "x86_64-linux") "--features rocm-ocr"} \
              --target ${pkgs.stdenv.hostPlatform.rust.rustcTarget}
            runHook postCheck
          '';
          postInstall = ''
            install -m0755 target/inference/lunchpail-*-cpu target/inference/lunchpail-*-gpu "$out/bin/"
            mkdir -p "$out/share/lunchpail"
            cp -R packaging/inference-licenses "$out/share/lunchpail/"
            7z x -y "artifacts/lunchpail.db.7z" "-o$out/share/lunchpail" >/dev/null
            install -Dm644 assets/lunchpail.svg \
              "$out/share/icons/hicolor/scalable/apps/io.github.benwbooth.Lunchpail.svg"
            install -Dm644 packaging/io.github.benwbooth.Lunchpail.desktop \
              "$out/share/applications/io.github.benwbooth.Lunchpail.desktop"
            install -Dm644 packaging/io.github.benwbooth.Lunchpail.metainfo.xml \
              "$out/share/metainfo/io.github.benwbooth.Lunchpail.metainfo.xml"
          '';
          preFixup = ''
            # The revision and its time for the About box, at run time (they
            # would otherwise recompile the app at every commit).
            qtWrapperArgs+=(--set LUNCHPAIL_BUILD_HASH "${self.shortRev or self.dirtyShortRev or ""}")
            qtWrapperArgs+=(--set LUNCHPAIL_BUILT_UNIX "${toString (self.lastModified or 0)}")
            qtWrapperArgs+=(--prefix PATH : "${pkgs.lib.makeBinPath [ pkgs.xdelta ]}")
            qtWrapperArgs+=(--set LUNCHPAIL_DATABASE "$out/share/lunchpail/lunchpail.db")
            qtWrapperArgs+=(--set ORT_DYLIB_PATH "${onnxruntimeForHost}/lib/${if pkgs.stdenv.hostPlatform.isDarwin then "libonnxruntime.dylib" else "libonnxruntime.so"}")
          '' + pkgs.lib.optionalString pkgs.stdenv.hostPlatform.isLinux ''
            qtWrapperArgs+=(--prefix PATH : "${pkgs.lib.makeBinPath [ dwarfs ]}")
            # Qt discovers Flite voice libraries dynamically rather than via
            # the engine plugin's RPATH. Nix has no /usr/lib fallback.
            qtWrapperArgs+=(--prefix LD_LIBRARY_PATH : "${pkgs.lib.getLib pkgs.flite}/lib")
          '';
          meta = with pkgs.lib; {
            description = "Native Rust and Qt game library frontend";
            license = licenses.mit;
            mainProgram = "lunchpail";
            platforms = platforms.linux ++ platforms.darwin;
          };
        };
        # Iteration builds: identical frontend without the release test
        # suite. `nix run .#lunchpail-fast` launches in a fraction of the
        # time; the default package keeps full gates for CI and commits.
        # The fast profile also drops release LTO/single-codegen (parallel
        # codegen, no thin-LTO link) via pure env overrides.
        frontendFast = frontend.overrideAttrs (previous: {
          pname = "lunchpail-fast";
          doCheck = false;
          CARGO_PROFILE_RELEASE_LTO = "false";
          CARGO_PROFILE_RELEASE_CODEGEN_UNITS = "16";
        });
      in
      {
        checks.controller-probe = controllerProbe;
        packages = {
          default = frontend;
          lunchpail = frontend;
          lunchpail-fast = frontendFast;
          lunchpail-db = databaseTool;
          lunchpail-controller-probe = controllerProbe;
        } // pkgs.lib.optionalAttrs pkgs.stdenv.hostPlatform.isLinux {
          simcoupe-controller = pkgs.callPackage ./packaging/simcoupe-controller.nix { };
          retroarch-relative-routing = pkgs.callPackage ./packaging/retroarch-relative-routing.nix { };
          mame-game-mouse-only = pkgs.callPackage ./packaging/mame-game-mouse-only.nix { };
        } // pkgs.lib.optionalAttrs (system == "x86_64-linux") {
          onnxruntime-rocm = onnxruntimeRocm;
        };

        apps.default = {
          type = "app";
          program = "${frontend}/bin/lunchpail";
        };

        apps.lunchpail-db = {
          type = "app";
          program = "${databaseTool}/bin/lunchpail-db";
        };

        apps.lunchpail-controller-probe = {
          type = "app";
          program = "${controllerProbe}/bin/lunchpail-controller-probe";
        };

        apps.lunchpail-fast = {
          type = "app";
          program = "${frontendFast}/bin/lunchpail";
        };

        devShells.default = pkgs.mkShell {
          nativeBuildInputs = [ pkgs.rustPlatform.bindgenHook ];
          LUNCHPAIL_SDL3_LIBRARY = "${pkgs.lib.getLib pkgs.sdl3}/lib/${if pkgs.stdenv.hostPlatform.isDarwin then "libSDL3.dylib" else "libSDL3.so.0"}";
          packages = (with pkgs; [
            cargo
            cmake
            clippy
            ninja
            p7zip
            pkg-config
            rust-analyzer
            rustc
            rustfmt
            sqlite
            watchexec
            xdelta
          ]) ++ qtModules ++ [ onnxruntimeForHost ]
          ++ pkgs.lib.optionals pkgs.stdenv.hostPlatform.isLinux [
            dwarfs
            pkgs.mold
            pkgs.systemd
            pkgs.alsa-lib
            pkgs.shaderc
            pkgs.spirv-headers
            pkgs.vulkan-headers
            pkgs.vulkan-loader
          ];

          SHERPA_ONNX_LIB_DIR = "${sherpaLibraries}/lib";
          QMAKE = "${qtEnv}/bin/qmake";
          ORT_LIB_PATH = "${onnxruntimeForHost}/lib";
          ORT_DYLIB_PATH = "${onnxruntimeForHost}/lib/${if pkgs.stdenv.hostPlatform.isDarwin then "libonnxruntime.dylib" else "libonnxruntime.so"}";
          ORT_PREFER_DYNAMIC_LINK = "1";
          LIBCHDMAN_PREBUILT_LOCAL_ARCHIVE = "${chdmanArchive}";
          QT_QPA_PLATFORM = pkgs.lib.optionalString pkgs.stdenv.hostPlatform.isLinux "wayland;xcb";
          # Local dev builds show the real build time; release builds set the
          # pinned flake time instead.
          LUNCHPAIL_BUILT_UNIX = "now";

          shellHook = ''
            # A host-wide -L/usr/lib (nix-ld's system glibc) would link the
            # app against a newer glibc than the shell's Qt runtime provides.
            unset NIX_CFLAGS_LINK
            export PATH="${qtEnv}/bin:${qtEnv}/libexec:$PATH"
            export QMAKE="${qtEnv}/bin/qmake"
            export QT_INCLUDE_PATH="${qtEnv}/include"
            export QT_LIBEXEC_PATH="${qtEnv}/libexec"
            # The desktop session's QT_PLUGIN_PATH points at the system Qt, whose
            # platform plugins cannot load into this Qt ("no Qt platform plugin").
            export QT_PLUGIN_PATH="${qtEnv}/lib/qt-6/plugins"
            # mold only exists in the dev shell (Linux); nix builds use the
            # default linker so sandboxed derivations stay reproducible.
            ${pkgs.lib.optionalString pkgs.stdenv.hostPlatform.isLinux ''
              export RUSTFLAGS="''${RUSTFLAGS:-} -C link-arg=-fuse-ld=mold"
              # Link with this shell's compiler. A user-level cargo config may name
              # the system `clang`, whose newer glibc produces binaries that cannot
              # start against this shell's glibc ("GLIBC_2.43 not found").
              export CARGO_TARGET_X86_64_UNKNOWN_LINUX_GNU_LINKER="$CC"
              # An FHS host environment (e.g. an app's bubblewrap rootfs) exports
              # -L/usr/lib and /usr/include for its own newer glibc. Linking
              # against those produces binaries this shell's glibc cannot load.
              unset NIX_CFLAGS_LINK
              NIX_LDFLAGS="''${NIX_LDFLAGS//-L\/usr\/lib32/}"
              export NIX_LDFLAGS="''${NIX_LDFLAGS//-L\/usr\/lib/}"
              export NIX_CFLAGS_COMPILE="''${NIX_CFLAGS_COMPILE//-idirafter \/usr\/include/}"
              export LD_LIBRARY_PATH="${pkgs.lib.getLib pkgs.flite}/lib''${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
            ''}
            # Incremental dev loop: rebuild the app on any code change and
            # restart it, instead of waiting on a release build or CI. The
            # first debug link takes a few minutes; later one-file Rust
            # rebuilds are around twenty seconds.
            lunchpail-dev() {
              watchexec --restart --shell=none \
                --watch crates \
                --watch vendor \
                --watch Cargo.toml \
                --watch Cargo.lock \
                --exts rs,qml,json,toml,lock \
                -- cargo run -p lunchpail-app --bin lunchpail
            }
            export -f lunchpail-dev 2>/dev/null || true
          '';
        };

        formatter = pkgs.nixpkgs-fmt;
      });
}
