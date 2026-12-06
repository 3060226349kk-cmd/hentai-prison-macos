// audit_henpri_assets.cpp — read-only offscreen ANGLE Metal audit of Hentai
// Prison (HENPRI v1.0.2): 10-volume pf6 chain, every PC / DX11 / mobile shader,
// RFT3 gaiji + mixed TTF/RFT text, _m.ogv alpha-mask playback, all ASF movies
// (wmv3 + wmav2/wmapro), every Theora .ogv, and BOWX/BOWG/BOWS saves including
// the Full-CG g.script bank. Never opens a window, never writes anywhere.
#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <GLES2/gl2.h>

#include "audio/audio.h"
#include "config/ini.h"
#include "pack/pack_manager.h"
#include "render/compositor.h"
#include "render/layer_shader.h"
#include "render/rft_font.h"
#include "render/video_decoder.h"
#include "render/video_player.h"
#include "save/native_save.h"

#include <cctype>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <memory>
#include <set>
#include <string>
#include <vector>

#ifndef EGL_PLATFORM_ANGLE_ANGLE
#define EGL_PLATFORM_ANGLE_ANGLE 0x3202
#endif
#ifndef EGL_PLATFORM_ANGLE_TYPE_ANGLE
#define EGL_PLATFORM_ANGLE_TYPE_ANGLE 0x3203
#endif
#ifndef EGL_PLATFORM_ANGLE_TYPE_METAL_ANGLE
#define EGL_PLATFORM_ANGLE_TYPE_METAL_ANGLE 0x3489
#endif

namespace fs = std::filesystem;
namespace {
void Require(bool ok, const std::string &msg) {
    if (!ok) { std::cerr << "AUDIT FAIL: " << msg << "\n"; std::exit(1); }
}
std::vector<uint8_t> ReadDiskFile(const fs::path &p) {
    std::ifstream in(p, std::ios::binary | std::ios::ate);
    Require(bool(in), "open file " + p.string());
    const auto sz = static_cast<size_t>(in.tellg());
    std::vector<uint8_t> buf(sz);
    in.seekg(0);
    if (sz) Require(bool(in.read(reinterpret_cast<char *>(buf.data()), sz)), "read " + p.string());
    return buf;
}
std::string NormPath(std::string s) {
    for (char &c : s) c = (c == '\\') ? '/' : static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return s;
}
} // namespace

int main(int argc, char **argv) {
    const char *home = std::getenv("HOME");
    const std::string game_dir = argc >= 2 ? argv[1]
        : (home ? std::string(home) + "/Projects/Gal/HentaiPrison/game" : std::string());
    Require(!game_dir.empty(), "usage: audit_henpri_assets <game_dir>");
    setenv("ANGLE_DEFAULT_PLATFORM", "metal", 1);

    auto getDisplay = reinterpret_cast<PFNEGLGETPLATFORMDISPLAYEXTPROC>(eglGetProcAddress("eglGetPlatformDisplayEXT"));
    EGLDisplay dpy = EGL_NO_DISPLAY;
    if (getDisplay) {
        const EGLint a[] = {EGL_PLATFORM_ANGLE_TYPE_ANGLE, EGL_PLATFORM_ANGLE_TYPE_METAL_ANGLE, EGL_NONE};
        dpy = getDisplay(EGL_PLATFORM_ANGLE_ANGLE, reinterpret_cast<void *>(EGL_DEFAULT_DISPLAY), a);
    }
    Require(dpy != EGL_NO_DISPLAY && eglInitialize(dpy, nullptr, nullptr), "EGL init");
    eglBindAPI(EGL_OPENGL_ES_API);
    const EGLint cfgA[] = {EGL_SURFACE_TYPE, EGL_PBUFFER_BIT, EGL_RENDERABLE_TYPE, EGL_OPENGL_ES2_BIT,
                           EGL_RED_SIZE, 8, EGL_GREEN_SIZE, 8, EGL_BLUE_SIZE, 8, EGL_ALPHA_SIZE, 8, EGL_NONE};
    EGLConfig cfg = nullptr; EGLint ncfg = 0;
    Require(eglChooseConfig(dpy, cfgA, &cfg, 1, &ncfg) && ncfg > 0, "eglChooseConfig");
    const EGLint pbA[] = {EGL_WIDTH, 64, EGL_HEIGHT, 64, EGL_NONE};
    EGLSurface surf = eglCreatePbufferSurface(dpy, cfg, pbA);
    const EGLint ctxA[] = {EGL_CONTEXT_CLIENT_VERSION, 2, EGL_NONE};
    EGLContext ctx = eglCreateContext(dpy, cfg, EGL_NO_CONTEXT, ctxA);
    Require(surf != EGL_NO_SURFACE && ctx != EGL_NO_CONTEXT && eglMakeCurrent(dpy, surf, surf, ctx), "EGL pbuffer");
    const char *renderer = reinterpret_cast<const char *>(glGetString(GL_RENDERER));
    std::cout << "[Audit] GL_RENDERER = " << (renderer ? renderer : "null") << "\n";
    Require(renderer && std::strstr(renderer, "Metal"), "ANGLE renderer must be Metal");

    // 1. pack chain
    artc::PackManager pm;
    Require(pm.OpenChain((fs::path(game_dir) / "HENPRI.pfs").string(), {}), "OpenChain(HENPRI.pfs)");
    std::cout << "[Audit] PFS volumes = " << pm.Packs().size() << "\n";
    Require(pm.Packs().size() == 10, "expected 10 volumes (.pfs + .000/.010-.014/.020/.060/.061)");
    std::vector<uint8_t> ini_bytes;
    Require(pm.Read("system.ini", ini_bytes), "read system.ini");
    artc::Ini ini; ini.Parse(std::string(ini_bytes.begin(), ini_bytes.end()));
    Require(ini.GetInt("WINDOWS", "WIDTH", 0) == 1600 && ini.GetInt("WINDOWS", "HEIGHT", 0) == 900, "WINDOWS stage 1600x900");
    std::vector<uint8_t> tbl;
    Require(pm.Read("system/table/list_windows.tbl", tbl), "read list_windows.tbl");
    Require(std::string(tbl.begin(), tbl.end()).find("advkey={") != std::string::npos, "advkey table present");

    // 2. every shader on ANGLE Metal
    artc::LayerShaders shaders;
    std::set<std::string> paths;
    for (const auto &pack : pm.Packs())
        for (const auto &e : pack->Entries()) {
            const std::string n = NormPath(e.name);
            if (n.rfind("system/shader/", 0) != 0) continue;
            if (n.find(".hlsl") == std::string::npos && n.find(".glsl") == std::string::npos) continue;
            if (n.find(" - ") != std::string::npos) continue;  // stray "mul - コピー.hlsl" backup
            paths.insert(n);
        }
    size_t ok = 0;
    for (const auto &sp : paths) {
        std::vector<uint8_t> code;
        Require(pm.Read(sp, code), "read " + sp);
        if (shaders.Load(sp, std::string(code.begin(), code.end()))) ++ok;
        else std::cerr << "[Audit] shader failed: " << sp << "\n";
    }
    std::cout << "[Audit] ANGLE Metal shaders compiled: " << ok << "/" << paths.size() << "\n";
    Require(paths.size() >= 60 && ok == paths.size(), "every shader must compile on ANGLE Metal");
    shaders.ReleaseGl();

    // 3. RFT3 gaiji + mixed text + _m.ogv alpha mask
    {
        int matched = 0;
        const std::string rp = artc::RftFont::ResolvePackPath(pm, "font/gaiji", 40, &matched);
        Require(!rp.empty() && matched == 40, "resolve font/gaiji_40.rft");
        std::vector<uint8_t> rb;
        Require(pm.Read(rp, rb), "read " + rp);
        artc::RftFont rft;
        Require(rft.Load(std::move(rb), matched), "RftFont::Load");
        int decoded = 0; uint32_t first_cp = 0;
        for (uint32_t cp = 0x21; cp < 0xD800 && decoded < 10; ++cp) {
            if (!rft.HasGlyph(cp)) continue;
            std::vector<uint8_t> px; int gw = 0, gh = 0; bool rgba = false;
            Require(rft.DecodeGlyph(cp, px, gw, gh, rgba) && gw > 0 && gh > 0, "decode gaiji glyph");
            if (!first_cp) first_cp = cp;
            ++decoded;
        }
        std::cout << "[Audit] RFT3 gaiji glyphs decoded: " << decoded << "\n";
        Require(decoded >= 10, "at least 10 gaiji glyphs");

        artc::Compositor comp;
        comp.SetPackManager(&pm);
        comp.Init(1600, 900);
        Require(comp.LoadFont("font/ResourceHanRoundedCN-Medium.ttf"), "load CN TTF");
        std::string line = "外字测试X继续";
        const size_t pos = line.find('X');
        // replace the placeholder with the first real gaiji code point (UTF-8)
        std::string g;
        if (first_cp < 0x80) g = std::string(1, char(first_cp));
        else if (first_cp < 0x800) { g += char(0xC0 | (first_cp >> 6)); g += char(0x80 | (first_cp & 0x3F)); }
        else { g += char(0xE0 | (first_cp >> 12)); g += char(0x80 | ((first_cp >> 6) & 0x3F)); g += char(0x80 | (first_cp & 0x3F)); }
        line.replace(pos, 1, g);
        artc::TextSpan span; span.start = pos; span.length = g.size(); span.face = "font/gaiji"; span.size = 40.0f;
        Require(comp.SetText("audit.mw", line, 32.0f, 0xFFFFFF, 1000.0f, {{"outline", "2"}, {"outlinecolor", "000000"}}, {}, {span}),
                "SetText with gaiji span");
        int cw = 0, ch = 0;
        Require(comp.GetMessageLayerMetrics("audit.mw", cw, ch) && cw > 100 && cw < 800 && ch >= 32, "message metrics");
        comp.Update(0.0); comp.Draw();

        artc::Audio silent;
        auto mainv = std::make_shared<std::vector<uint8_t>>(), mask = std::make_shared<std::vector<uint8_t>>();
        Require(pm.Read("image/anime/arcdischarge.ogv", *mainv) && pm.Read("image/anime/arcdischarge_m.ogv", *mask), "read arcdischarge(+_m).ogv");
        artc::VideoPlayer vp(comp, silent);
        Require(vp.Start(mainv, "audit.ani", true, false, 0, 0.0, mask) && vp.HasMask(), "_m.ogv alpha mask active");
        comp.Update(16.0); comp.Draw(); vp.Stop(); comp.Shutdown();
        std::cout << "[Audit] mixed TTF+RFT3 text (" << cw << "x" << ch << ") and _m.ogv mask OK\n";
    }

    // 4. movies + animations
    {
        size_t movies = 0;
        for (const auto &e : fs::directory_iterator(fs::path(game_dir) / "movie")) {
            if (!e.is_regular_file() || e.path().extension() != ".dat") continue;
            auto bytes = std::make_shared<std::vector<uint8_t>>(ReadDiskFile(e.path()));
            artc::VideoDecoder dec;
            Require(dec.Open(bytes), "open movie/" + e.path().filename().string());
            artc::VideoDecoder::Frame f;
            Require(dec.Next(f) && f.width == 1600 && f.height == 900, "1600x900 frame movie/" + e.path().filename().string());
            auto aud = dec.OpenAudio(false);
            Require(aud != nullptr, "audio movie/" + e.path().filename().string());
            std::vector<int16_t> pcm(4096);
            Require(aud->ReadStereo(pcm.data(), 2048) > 0, "PCM movie/" + e.path().filename().string());
            ++movies;
        }
        std::cout << "[Audit] ASF movies decoded: " << movies << "\n";
        Require(movies == 9, "expected 9 movie/*.dat");
        size_t ogv = 0, total_frames = 0;
        std::set<std::string> seen_ogv;
        for (const auto &pack : pm.Packs())
            for (const auto &e : pack->Entries()) {
                const std::string n = NormPath(e.name);
                if (n.size() < 4 || n.substr(n.size() - 4) != ".ogv") continue;
                if (!seen_ogv.insert(n).second) continue;  // same path in several volumes
                auto b = std::make_shared<std::vector<uint8_t>>();
                Require(pm.Read(n, *b), "read " + n);
                artc::VideoDecoder dec;
                Require(dec.Open(b), "open " + n);
                artc::VideoDecoder::Frame f;
                Require(dec.Next(f) && f.width > 0 && f.height > 0, "frame " + n);
                // Decode to the end: repeat-frame (zero-length) packets and
                // mid-stream damage must not cut the clip short.
                size_t frames = 1;
                while (dec.Next(f)) ++frames;
                Require(frames >= 2 || dec.DurationMs() < 100.0, "full decode " + n);
                total_frames += frames;
                ++ogv;
            }
        std::cout << "[Audit] Theora .ogv fully decoded: " << ogv << " clips, " << total_frames << " frames\n";
        Require(ogv == 31, "expected 31 image/anime/*.ogv");
    }

    // 5. saves shipped with this copy
    {
        const fs::path sd = fs::path(game_dir) / "_saves" / "savedata";
        std::string err;
        artc::NativeGlobals g;
        Require(artc::DecodeNativeGlobals(ReadDiskFile(sd / "saveg.dat"), g, err), "BOWG saveg.dat: " + err);
        std::map<std::string, std::string> sys;
        Require(artc::DecodeNativeSystem(ReadDiskFile(sd / "system.dat"), sys, err), "BOWX system.dat: " + err);
        artc::NativeSave s1;
        Require(artc::DecodeNativeSave(ReadDiskFile(sd / "save0001.dat"), s1, err), "BOWS save0001.dat: " + err);
        artc::NativeGlobals cg;
        Require(artc::DecodeNativeGlobals(ReadDiskFile(fs::path(game_dir) / "_saves" / "全CG存档" / "saveg.dat"), cg, err), "Full-CG BOWG: " + err);
        Require(cg.variables.count("g.script") == 1 && !cg.variables["g.script"].empty(), "Full-CG saveg.dat has g.script");
        std::cout << "[Audit] BOWG/BOWX/BOWS + Full-CG g.script verified\n";
    }

    eglMakeCurrent(dpy, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
    eglDestroyContext(dpy, ctx); eglDestroySurface(dpy, surf); eglTerminate(dpy);
    std::cout << "[Audit] ALL HENTAI PRISON STATIC & OFFSCREEN METAL AUDITS PASSED.\n";
    return 0;
}
