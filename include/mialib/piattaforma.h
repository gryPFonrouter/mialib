/*
 * piattaforma.h - NUOVO: rileva il sistema e cosa offre (Linux, macOS, Windows, WASI/a-Shell, ecc.).
 *
 * Macro definite:
 *   MIALIB_OS_WINDOWS / MIALIB_OS_WASI / MIALIB_OS_MACOS / MIALIB_OS_LINUX / MIALIB_OS_POSIX (uno solo vale 1)
 *   MIALIB_HAS_SIGNALS   1 se <signal.h> e' utilizzabile, 0 altrimenti.
 *                        Su WASI (a-Shell) <signal.h> da' errore se non si compila con
 *                        -D_WASI_EMULATED_SIGNAL -lwasi-emulated-signal: in quel caso vale 1, altrimenti 0.
 *                        Si puo' forzare dall'esterno: -DMIALIB_HAS_SIGNALS=0 oppure =1.
 */
#ifndef MIALIB_PIATTAFORMA_H
#define MIALIB_PIATTAFORMA_H

#define MIALIB_OS_WINDOWS 0
#define MIALIB_OS_WASI    0
#define MIALIB_OS_MACOS   0
#define MIALIB_OS_LINUX   0
#define MIALIB_OS_POSIX   0

#if defined(_WIN32)
#undef MIALIB_OS_WINDOWS
#define MIALIB_OS_WINDOWS 1
#elif defined(__wasi__) || defined(__wasm__)
#undef MIALIB_OS_WASI
#define MIALIB_OS_WASI 1
#elif defined(__APPLE__)
#undef MIALIB_OS_MACOS
#define MIALIB_OS_MACOS 1
#elif defined(__linux__)
#undef MIALIB_OS_LINUX
#define MIALIB_OS_LINUX 1
#else
#undef MIALIB_OS_POSIX
#define MIALIB_OS_POSIX 1
#endif

#ifndef MIALIB_HAS_SIGNALS
#if MIALIB_OS_WASI && !defined(_WASI_EMULATED_SIGNAL)
#define MIALIB_HAS_SIGNALS 0
#else
#define MIALIB_HAS_SIGNALS 1
#endif
#endif

#endif /* MIALIB_PIATTAFORMA_H */
