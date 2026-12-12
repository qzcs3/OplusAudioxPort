// Prevent compiler-rt's outline-atomics CPU-feature constructor from being
// linked into this effect library.
//
// Why: clang links libclang_rt.builtins(aarch64.c.o) whenever outline atomics
// are used. On Android that object's __init_cpu_features_constructor reads the
// platform-only `ro.arch` property to detect the SoC. This library is loaded
// by the vendor effect HAL (u:r:hal_audio_default:s0), which Treble neverallow
// forbids from reading default_prop/system_prop, so every load emitted
// `avc: denied { read } ... default_prop` (observed in the v42 audit).
//
// Defining the feature flag locally resolves the outline-atomic references and
// keeps the portable LL/SC path, so aarch64.c.o (and its property read) is
// never pulled in. 0 == no LSE atomics: always correct on ARMv8-A, only a
// negligible performance difference for this effect library.

extern "C" unsigned long long __aarch64_have_lse_atomics
    __attribute__((visibility("hidden"))) = 0;
