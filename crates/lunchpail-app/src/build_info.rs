//! Build identity for the running binary: the short git revision and the time
//! it was compiled. Shown quietly in the main window so a local dev build is
//! identifiable at a glance; the values are embedded by `build.rs`.

use cxx_qt_lib::QString;

#[cxx_qt::bridge]
pub mod qobject {
    unsafe extern "C++" {
        include!("cxx-qt-lib/qstring.h");
        type QString = cxx_qt_lib::QString;
    }

    unsafe extern "RustQt" {
        #[qobject]
        #[qml_element]
        #[qproperty(QString, build_hash)]
        #[qproperty(QString, built_unix)]
        type BuildInfo = super::BuildInfoRust;
    }
}

pub struct BuildInfoRust {
    build_hash: QString,
    built_unix: QString,
}

impl Default for BuildInfoRust {
    fn default() -> Self {
        // The installed package sets both at run time (its wrapper), so
        // they never change the compiled code: a new commit doesn't
        // recompile the app (devloop's build is reused as is).
        let runtime = |name: &str, built: &str| std::env::var(name).unwrap_or_else(|_| built.to_string());
        Self {
            build_hash: QString::from(&runtime("LUNCHPAIL_BUILD_HASH", env!("LUNCHPAIL_BUILD_HASH"))),
            // Seconds since the Unix epoch; the QML side formats it locally.
            built_unix: QString::from(&runtime("LUNCHPAIL_BUILT_UNIX", env!("LUNCHPAIL_BUILT_UNIX"))),
        }
    }
}
