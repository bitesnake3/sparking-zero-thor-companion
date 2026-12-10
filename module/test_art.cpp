// PC test for the on-device renderer (never shipped): draws pictures from art_recipes.bin with resources read from
// files (fonts and textures from companion/gameart, text from a TSV dump of the game's tables) and writes each as
// <out>/<picture>.rgba (u32 w, u32 h, RGBA) for tools/art_compare.py.
// usage: test_art <recipes.bin> <gameart dir> <text.tsv> <out dir> [prefix]
#include <cstdint>
#include <cstring>
#include <array>
#include <algorithm>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#include "sz_art.inc"

namespace fs = std::filesystem;

static std::vector<uint8_t> ReadAll(const std::string& p) {
    std::ifstream f(p, std::ios::binary);
    return std::vector<uint8_t>((std::istreambuf_iterator<char>(f)), {});
}

struct FileRes : art::Resources {
    std::string dir;
    std::map<std::string, std::vector<uint8_t>> fontBytes;
    std::map<std::string, stbtt_fontinfo> fonts;
    std::unordered_map<std::string, std::string> text;
    bool Texture(const std::string& name, art::Img& out) override {
        int w, h, c;
        unsigned char* p = stbi_load((dir + "/tex/" + name + ".png").c_str(), &w, &h, &c, 4);
        if (!p) return false;
        out = art::Img(w, h, 4);
        std::memcpy(out.px.data(), p, out.px.size());
        stbi_image_free(p);
        return true;
    }
    const stbtt_fontinfo* Font(const std::string& file) override {
        auto it = fonts.find(file);
        if (it != fonts.end()) return &it->second;
        auto& b = fontBytes[file] = ReadAll(dir + "/fonts/" + file);
        stbtt_fontinfo& fi = fonts[file];
        if (!stbtt_InitFont(&fi, b.data(), stbtt_GetFontOffsetForIndex(b.data(), 0))) return nullptr;
        return &fi;
    }
    const std::string* Text(const std::string& key) override {
        auto it = text.find(key);
        return it == text.end() ? nullptr : &it->second;
    }
};

int main(int argc, char** argv) {
    if (argc < 5) { std::cerr << "usage\n"; return 1; }
    auto bin = ReadAll(argv[1]);
    art::Renderer r(size_t(512) << 20);
    if (!r.Load(bin.data(), bin.size())) { std::cerr << "bad recipes\n"; return 1; }
    FileRes res;
    res.dir = argv[2];
    {   // TSV: key \t text (\n as \\n)
        std::ifstream t(argv[3]);
        std::string line;
        while (std::getline(t, line)) {
            const size_t tab = line.find('\t');
            if (tab == std::string::npos) continue;
            std::string v = line.substr(tab + 1), o;
            for (size_t i = 0; i < v.size(); ++i) {
                if (v[i] == '\\' && i + 1 < v.size()) { char n = v[++i]; o += n == 'n' ? '\n' : n == 't' ? '\t' : n == 'r' ? '\r' : n; }
                else o += v[i];
            }
            res.text[line.substr(0, tab)] = o;
        }
    }
    const std::string out = argv[4], prefix = argc > 5 ? argv[5] : "";
    if (const char* dbg = std::getenv("ART_DEBUG")) {
        std::vector<uint32_t> ks; std::stringstream ss(dbg); std::string t;
        while (std::getline(ss, t, ',')) ks.push_back(uint32_t(std::stoul(t)));
        r.DebugNodes(ks, res); return 0;
    }
    std::ifstream names(std::string(argv[1]) + ".names");
    std::string name;
    int ok = 0, bad = 0;
    while (std::getline(names, name)) {
        if (name.rfind(prefix, 0) != 0) continue;
        art::Img im;
        std::string err;
        if (!r.Picture(name, res, im, &err)) { ++bad; std::cerr << name << ": " << err << "\n"; continue; }
        if (!err.empty()) std::cerr << name << ": warning " << err << "\n";
        const fs::path p = fs::path(out) / (name + ".rgba");
        fs::create_directories(p.parent_path());
        std::ofstream f(p, std::ios::binary);
        uint32_t wh[2] = {uint32_t(im.w), uint32_t(im.h)};
        f.write(reinterpret_cast<const char*>(wh), 8);
        f.write(reinterpret_cast<const char*>(im.px.data()), std::streamsize(im.px.size()));
        ++ok;
    }
    std::cerr << ok << " drawn, " << bad << " failed\n";
    return bad ? 2 : 0;
}
