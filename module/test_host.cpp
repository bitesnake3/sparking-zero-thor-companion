// Linux test: run the module's image path against a local romfs dump.
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
#include <cstdlib>
#include "core/mods/dsmod_module_abi.h"
#include "core/mods/dsmod_module_extensions.h"
extern "C" const EdenDsmodModuleApi* eden_dsmod_get_module(uint32_t, uint64_t);
extern "C" const EdenDsmodModuleExtensions* eden_dsmod_get_extensions(uint32_t, uint64_t);
#include <span>
namespace Tegra::Texture::ASTC { void Decompress(std::span<const uint8_t>, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, std::span<uint8_t>); }
static EdenDsmodBool Astc(void*, uint32_t w, uint32_t h, uint32_t bw, uint32_t bh, const uint8_t* in, size_t n, uint8_t* out, size_t on) {
    Tegra::Texture::ASTC::Decompress(std::span<const uint8_t>(in, n), w, h, 1, bw, bh, std::span<uint8_t>(out, on));
    return 1;
}
extern "C" int64_t sz_selftest_skill(void*, const EdenDsmodHostApi*, const char*, int);
static std::string root;
static size_t RomRead(void*, const char* path, uint64_t off, void* out, size_t n) {
    std::string p = path; if (p.rfind("romfs:/", 0) == 0) p = root + "/" + p.substr(7);
    FILE* f = fopen(p.c_str(), "rb"); if (!f) return 0;
    if (!out) { fseeko(f, 0, SEEK_END); size_t s = ftello(f); fclose(f); return s; }
    fseeko(f, off, SEEK_SET); size_t r = fread(out, 1, n, f); fclose(f); return r;
}
// Optional game code for the pak-key search: SZ_MAIN=<flat main image> (tools/nso_flat.py).
static std::vector<unsigned char> mainimg;
static const uint64_t kMainBase = 0x8000000;
static EdenDsmodBool MemRead(void*, uint64_t a, void* out, size_t n) {
    if (a < kMainBase || a + n > kMainBase + mainimg.size()) return 0;
    memcpy(out, mainimg.data() + (a - kMainBase), n); return 1;
}
static void LogFn(void*, uint32_t, const char* m) { fprintf(stderr, "%s\n", m); }
static void Sink(void* r, uint32_t w, uint32_t h, const uint8_t* px, size_t n) {
    FILE* f = fopen((const char*)r, "wb"); uint32_t wh[2] = {w, h}; if (getenv("SZ_WH")) fwrite(wh, 4, 2, f); fwrite(px, 1, n, f); fclose(f); fprintf(stderr, "image %ux%u\n", w, h);
}
int main(int c, char** v) {
    root = v[1];
    EdenDsmodHostApi host{}; host.read_romfs = RomRead; host.log = LogFn;
    if (const char* m = getenv("SZ_MAIN")) {
        if (FILE* f = fopen(m, "rb")) { fseeko(f, 0, SEEK_END); mainimg.resize(ftello(f)); fseeko(f, 0, SEEK_SET);
            if (fread(mainimg.data(), 1, mainimg.size(), f) != mainimg.size()) mainimg.clear(); fclose(f); }
        host.main_base = kMainBase; host.main_size = mainimg.size(); host.read_memory = MemRead;
    }
    auto* api = eden_dsmod_get_module(EDEN_DSMOD_MODULE_ABI_VERSION, EDEN_DSMOD_MODULE_ABI_HASH);
    auto* ext = eden_dsmod_get_extensions(EDEN_DSMOD_EXT_VERSION, EDEN_DSMOD_EXT_HASH);
    void* inst = api->create(&host, "{}");
    EdenDsmodHostExtensions hx{};  // Eden's ASTC decoder, as the real host offers it
    hx.decode_astc = Astc;
    if (ext->configure) ext->configure(inst, &hx);
    if (c > 4) { for (int i = 4; i < c; ++i) printf("%s: skills %lld %lld blasts %lld %lld %lld\n", v[i], (long long)sz_selftest_skill(inst, &host, v[i], 0), (long long)sz_selftest_skill(inst, &host, v[i], 1), (long long)sz_selftest_skill(inst, &host, v[i], 2), (long long)sz_selftest_skill(inst, &host, v[i], 3), (long long)sz_selftest_skill(inst, &host, v[i], 4)); }
    if (c > 4) for (int i = 4; i < c; ++i) { printf("%s forms:\n", v[i]); sz_selftest_skill(inst, &host, v[i], 9); }
    bool ok = ext->load_image(inst, &host, v[2], (void*)v[3], Sink);
    api->destroy(inst); return ok ? 0 : 1;
}
