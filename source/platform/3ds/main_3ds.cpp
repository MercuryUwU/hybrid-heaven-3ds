// Hybrid Heaven: Recompiled, Nintendo 3DS entry point (rt64-3ds).
#include <cinttypes>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <sys/stat.h>
#include <dirent.h>

#include <3ds.h>

#include "recomp3ds.h"
#include "librecomp/rsp.hpp"
#include "librecomp/game.hpp"
#include "ultramodern/ultra64.h"
#include "hh/callbacks.h"
#include "hh/controller_pak.h"

extern "C" void recomp_entrypoint(uint8_t* rdram, recomp_context* ctx);
RspExitReason aspMain_run(uint8_t* rdram, uint32_t ucode_addr);

namespace {

using namespace recomp3ds;
// A = A, B = B, L = Z, R = R, START = START; C buttons on X/Y/ZL/ZR and the
// C-Stick; the D-pad as the N64's D-pad.
const ButtonMap kButtons[] = {
    { KEY_A, N64_A }, { KEY_B, N64_B }, { KEY_L, N64_Z }, { KEY_R, N64_R }, { KEY_START, N64_START },
    { KEY_X, N64_CUP }, { KEY_Y, N64_CLEFT }, { KEY_ZL, N64_CDOWN }, { KEY_ZR, N64_CRIGHT },
    { KEY_DUP, N64_DUP }, { KEY_DDOWN, N64_DDOWN }, { KEY_DLEFT, N64_DLEFT }, { KEY_DRIGHT, N64_DRIGHT },
};

const MenuDefault kDefaults[] = {
    { "separation", 0 },          // 3D off until the player raises the slider row
    { "stick_deadzone", 15 },
    { "cstick_deadzone", 20 },
    { "frame_cap", 1 },
};

// The stock aspMain (text at 0x80036530): the only RSP task besides graphics.
constexpr uint32_t kAspMainText = 0x80036530;

RspUcodeFunc* get_rsp_microcode(const OSTask* task) {
    if (task->t.type == M_AUDTASK || ((uint32_t)task->t.ucode & 0x00FFFFFFu) == (kAspMainText & 0x00FFFFFFu)) {
        return aspMain_run;
    }
    fprintf(stderr, "[hh] unknown RSP task: type %" PRIu32 " ucode 0x%08" PRIx32 "\n",
            (uint32_t)task->t.type, (uint32_t)task->t.ucode);
    return nullptr;
}

std::string get_game_thread_name(const OSThread* t) {
    return "[Game] " + std::to_string(t != nullptr ? t->id : -1);
}

using rt64_3ds::ProjKind;
using rt64_3ds::StereoClass;
// Every perspective draw is the world.
const rt64_3ds::StereoRule kRules[] = {
    { 0, 0, ProjKind::Perspective, StereoClass::World },
    { 0xFFFFFFFF, 0xFFFFFFFF, ProjKind::Perspective, StereoClass::World },
};

// Once a second (the stats line): Controller Pak writes go to the card from
// here, never from the game thread.
void append_stats(const uint8_t*, char* buf, size_t size) {
    hh::pak::flush();
    if (size) buf[0] = '\0';
}

void on_init(uint8_t* rdram, recomp_context* ctx) {
    (void)rdram; (void)ctx;
    hh::register_runtime_functions();
}

void register_overlays() {
    hh::register_sections();
}

void flush_paks_at_exit() { hh::pak::flush(); }

// ---- ROM finder: any Hybrid Heaven USA dump (z64/v64/n64, any name) in the usual
// folders is copied to sdmc:/3ds/HybridHeaven/hybridheaven_us.z64 in big-endian order.
const char* kDir = "sdmc:/3ds/HybridHeaven";
const char* kTarget = "sdmc:/3ds/HybridHeaven/hybridheaven_us.z64";

int rom_order(const uint8_t* h) {
    if (h[0] == 0x80 && h[1] == 0x37 && h[2] == 0x12 && h[3] == 0x40) return 0;   // z64
    if (h[0] == 0x37 && h[1] == 0x80 && h[2] == 0x40 && h[3] == 0x12) return 1;   // v64
    if (h[0] == 0x40 && h[1] == 0x12 && h[2] == 0x37 && h[3] == 0x80) return 2;   // n64
    return -1;
}
void to_z64(uint8_t* b, size_t n, int order) {
    if (order == 1) for (size_t i = 0; i + 1 < n; i += 2) std::swap(b[i], b[i + 1]);
    else if (order == 2) for (size_t i = 0; i + 3 < n; i += 4) { std::swap(b[i], b[i + 3]); std::swap(b[i + 1], b[i + 2]); }
}
bool is_hh(const char* path, int* order_out) {
    FILE* f = fopen(path, "rb");
    if (!f) return false;
    uint8_t h[0x40];
    bool ok = fread(h, 1, sizeof(h), f) == sizeof(h);
    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fclose(f);
    if (!ok || size != 0x1000000) return false;
    int o = rom_order(h);
    if (o < 0) return false;
    to_z64(h, sizeof(h), o);
    if (memcmp(h + 0x20, "HYBRID HEAVEN", 13) != 0 || h[0x3E] != 'E') return false;
    *order_out = o;
    return true;
}
bool copy_rom(const char* src, int order) {
    FILE* in = fopen(src, "rb");
    if (!in) return false;
    FILE* out = fopen(kTarget, "wb");
    if (!out) { fclose(in); return false; }
    static uint8_t buf[0x10000];
    size_t n;
    bool ok = true;
    while ((n = fread(buf, 1, sizeof(buf), in)) > 0) {
        to_z64(buf, n, order);
        if (fwrite(buf, 1, n, out) != n) { ok = false; break; }
    }
    fclose(in); fclose(out);
    if (!ok) remove(kTarget);
    return ok;
}
void find_rom() {
    mkdir("sdmc:/3ds", 0777);
    mkdir(kDir, 0777);
    mkdir("sdmc:/3ds/HybridHeaven/saves", 0777);
    int order;
    if (is_hh(kTarget, &order) && order == 0) return;
    const char* dirs[] = { "sdmc:/3ds/HybridHeaven", "sdmc:/3ds/hybridheaven", "sdmc:/roms/n64", "sdmc:/roms/N64", "sdmc:/roms",
                           "sdmc:/n64", "sdmc:/N64", "sdmc:/3ds", "sdmc:/" };
    for (const char* d : dirs) {
        DIR* dir = opendir(d);
        if (!dir) continue;
        while (struct dirent* e = readdir(dir)) {
            const char* dot = strrchr(e->d_name, '.');
            if (!dot || (strcasecmp(dot, ".z64") && strcasecmp(dot, ".n64") && strcasecmp(dot, ".v64") && strcasecmp(dot, ".rom") && strcasecmp(dot, ".bin")))
                continue;
            std::string p = std::string(d) + (d[strlen(d) - 1] == '/' ? "" : "/") + e->d_name;
            if (p == kTarget) continue;
            if (is_hh(p.c_str(), &order)) {
                closedir(dir);
                if (order == 0 && strcmp(d, kDir) == 0) { rename(p.c_str(), kTarget); return; }
                copy_rom(p.c_str(), order);
                return;
            }
        }
        closedir(dir);
    }
}

}   // namespace

namespace hh {
// No rumble motor on a 3DS.
void set_pak_rumble(int, bool) {}
}

int main(int argc, char** argv) {
    (void)argc; (void)argv;
    find_rom();
    hh::pak::set_storage_directory("sdmc:/3ds/HybridHeaven/saves");
    atexit(flush_paks_at_exit);

    // sdmc:/3ds/HybridHeaven/env.txt: KEY=VALUE lines become environment
    // variables (the desktop's HH_* switches, e.g. HH_EXPANSION_PAK=1).
    if (FILE* f = fopen("sdmc:/3ds/HybridHeaven/env.txt", "r")) {
        char line[160];
        while (fgets(line, sizeof(line), f)) {
            char* eq = strchr(line, '=');
            if (!eq || line[0] == '#') continue;
            *eq = '\0';
            char* v = eq + 1;
            v[strcspn(v, "\r\n")] = '\0';
            setenv(line, v, 1);
        }
        fclose(f);
    }

    recomp3ds::GameDesc desc{};
    desc.game_id = u8"hybridheaven_us";
    desc.sd_dir = "HybridHeaven";
    desc.rom_hint = "Put your Hybrid Heaven (USA) ROM (.z64/.v64/.n64, any name)\nin sdmc:/3ds/HybridHeaven/ or sdmc:/roms/n64/.";
    recomp::Version::from_string("0.1.0", desc.project_version);
    desc.mods_folder = false;
    desc.entry = recomp::GameEntry{
        .rom_hash = 0x0F6A72F2C36A216DULL,
        .internal_name = "HYBRID HEAVEN USA",
        .display_name = "Hybrid Heaven",
        .game_id = u8"hybridheaven_us",
        .mod_game_id = "hh",
        .save_type = recomp::SaveType::None,   // Controller Pak (si_pak.cpp)
        .thumbnail_bytes = {},
        .is_enabled = false,
        .decompression_routine = nullptr,
        .has_compressed_code = false,
        .entrypoint_address = (gpr)(int32_t)0x80000400,
        .entrypoint = recomp_entrypoint,
        .on_init_callback = on_init,
    };
    desc.rsp.get_rsp_microcode = get_rsp_microcode;
    desc.register_overlays = register_overlays;
    desc.register_patches = nullptr;
    desc.get_game_thread_name = get_game_thread_name;
    desc.rom_room_mb = 8;
    // Status "card present": the joybus answers come from si_pak.cpp.
    desc.controller_pak = ultramodern::input::Pak::RumblePak;
    desc.append_stats = append_stats;

    desc.render.game_name = "Hybrid Heaven";
    desc.render.gbi = rt64_3ds::Gbi::F3DEX2;     // F3DEX2 fifo 2.06
    desc.render.vi_width = 320;
    desc.render.vi_height = 240;
    desc.render.rules = kRules;
    desc.render.rule_count = sizeof(kRules) / sizeof(kRules[0]);
    desc.render.unclassified_persp = StereoClass::World;
    desc.render.unclassified_ortho = StereoClass::Hud;
    desc.render.crosshair_row = false;
    desc.render.early_drawn = true;
    desc.render.rect_exact_point = true;   // 1:1 lettering drawn point-sampled (Quest 64's fix)

    desc.audio_hle = true;
    desc.audio_hle_family = recomp3ds::AudioHle::Aspmain;   // stock aspMain (libaudio ABI 1)
    desc.audio_margin_frames = 4;
    desc.audio_async = true;

    desc.button_map = kButtons;
    desc.button_map_count = sizeof(kButtons) / sizeof(kButtons[0]);
    desc.menu_defaults = kDefaults;
    desc.menu_default_count = sizeof(kDefaults) / sizeof(kDefaults[0]);
    return recomp3ds::run(desc);
}
