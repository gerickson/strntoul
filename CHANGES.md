# Changes and What's New in strntoul

#### 2.0.0 (2026-04-06)

    * Added six new interfaces:

      1. `strnto[u]ll`
      2. `strnto[iu]max`
      3. `strnto[u]q`

    * Fixed a bug in signed conversion where values representable in the
      unsigned type but exceeding the signed range (for example,
      0x8000000000000000 for a 64-bit signed type) were silently cast rather
      than clamped with `ERANGE`. Historically, this affected `strntol` for
      inputs between `LONG_MAX` + 1 and `ULONG_MAX` that did not trigger unsigned
      overflow.

#### 1.0.1 (2026-04-04)

    * Addresses an issue with single digit conversion of zero ('0') that should
      succeed with both `strntol` and `strtoul`.

#### 1.0.0 (2024-02-28)

    * Initial public release independent of [OpenHLX](https://github.com/gerickson/openhlx/),
      from which [these sources came](https://github.com/gerickson/openhlx/tree/main/src/lib/utilities).
