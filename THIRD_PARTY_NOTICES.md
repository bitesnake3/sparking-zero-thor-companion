# Third-party code

The native module (`module/`) includes the following code. Each keeps its own notice in its files.

| Component | Path | License | Source |
|---|---|---|---|
| ooz (Kraken / LZNA / BitKnit decompressor), by Powzix | `module/third_party/ooz/` | GPL-3.0-or-later (`COPYING`) | https://github.com/powzix/ooz, vendored with local changes listed in its `README.md` |
| BCn texture decoder (Skyline, derived from SwiftShader) | `module/third_party/bc_decoder/` | MPL-2.0 | https://github.com/skyline-emu/skyline |
| tiny-AES-c | `module/third_party/aes/` | The Unlicense (public domain, `unlicense.txt`) | https://github.com/kokke/tiny-AES-c |
| stb_truetype.h, stb_image.h, by Sean Barrett | `module/third_party/stb/` | Public domain or MIT, at your choice (notice at the end of each file) | https://github.com/nothings/stb |

The module is built against the dual-screen module headers of [Eden Duo](https://github.com/igawa6/eden-duo) (not included).

Because the module links GPL-3.0-or-later code, the module as a whole is distributed under GPL-3.0-or-later.
