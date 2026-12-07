// No Updates + Selection Box 3D for Levi Launcher - Minecraft Bedrock 1.26.66.01 (arm64)
// Preserves all block update freeze logic from NoUpdates_2.cpp and adds an
// independent Selection Box 3D module with toggle and color configuration.

#include <pl/Mod.hpp>
#include <pl/ModMenu.hpp>
#include <pl/memory/Hook.hpp>

#include <algorithm>
#include <array>
#include <atomic>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <mutex>
#include <sstream>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include <link.h>

namespace {

// ============================================================================
// 1. No Updates (Base 1.26.66.01 arm64)
// ============================================================================
struct Target {
  uintptr_t rva;
  int group;
  bool on = true;
};

constexpr Target kTargets[] = {
    {0x1089eb1c,0}, {0x1089ebcc,0}, {0x1089ed94,0}, {0x1089eed0,0}, {0x1089ef80,0},
    {0x108d955c,0}, {0x108d960c,0}, {0x108fe998,0}, {0x108fea48,0}, {0x1087adc0,1},
    {0x1087af20,1}, {0x1087b130,1}, {0x1087b6c4,1}, {0x1088c984,1}, {0x108b1a0c,1},
    {0x108d9a2c,1}, {0x108ea9c8,1}, {0x108d8484,1}, {0x108d8694,1}, {0x108feba8,1},
    {0x108e8dc4,1}, {0x108fe318,1}, {0x108fe5d8,1}, {0x10a20cd8,1}, {0x10a0de24,1},
    {0x10feea78,1}, {0x10fb9244,1}, {0x10fed06c,1}, {0x11003848,1}, {0x98a0fd0,2},
    {0x98a11c8,2}, {0x98a13c0,2}, {0x98a2ac8,2}, {0x98a2cc0,2}, {0x98a2f20,2},
    {0x110189b8,2}, {0x11018b18,2}, {0x11018c90,2}, {0x1088d484,2}, {0x1088d534,2},
    {0x1087a668,2}, {0x1087aa68,2}, {0x1087abc8,2}, {0x1087ae70,2}, {0x1087b080,2},
    {0x1087b564,2}, {0x1089ff44,2}, {0x1089fff4,2}, {0x108a00a4,2}, {0x108a0154,2},
    {0x1088c774,2}, {0x1088c824,2}, {0x1088ca34,2}, {0x1088cb94,2}, {0x1088cda4,2},
    {0x1088ce54,2}, {0x1088cf04,2}, {0x1088d064,2}, {0x1088d1c4,2}, {0x1088d324,2},
    {0x108b2b64,2}, {0x108b2e24,2}, {0x108b32e4,2}, {0x1089fc84,2}, {0x1089fd34,2},
    {0x1089fde4,2}, {0x1089fe94,2}, {0x108c3794,2}, {0x108c3844,2}, {0x108c39a4,2},
    {0x108b1abc,2}, {0x108b1f70,2}, {0x108b2440,2}, {0x108b24f0,2}, {0x108b25a0,2},
    {0x108b2650,2}, {0x108b27b0,2}, {0x108d93fc,2}, {0x108d94ac,2}, {0x108d96bc,2},
    {0x108d976c,2}, {0x108d997c,2}, {0x108c2564,2}, {0x108c27fc,2}, {0x108c2f3c,2},
    {0x108c309c,2}, {0x108c32c4,2}, {0x108c3424,2}, {0x108c3584,2}, {0x108ea918,2},
    {0x108d83d4,2}, {0x108d8534,2}, {0x108d908c,2}, {0x108feaf8,2}, {0x108ff0c4,2},
    {0x108ff224,2}, {0x108ff510,2}, {0x108ff8ac,2}, {0x108ffcf8,2}, {0x108ffe58,2},
    {0x108e8bb4,2}, {0x108e8d14,2}, {0x108e9548,2}, {0x108ea5a8,2}, {0x108ea658,2},
    {0x10918c88,2}, {0x10918f48,2}, {0x109190a8,2}, {0x109192b8,2}, {0x10919368,2},
    {0x108fde48,2}, {0x108fdef8,2}, {0x108fdfa8,2}, {0x108fe058,2}, {0x108fe108,2},
    {0x108fe1b8,2}, {0x108fe478,2}, {0x108fe898,2}, {0x109ec388,2}, {0x10918028,2},
    {0x10918188,2}, {0x10918238,2}, {0x10918448,2}, {0x109184f8,2}, {0x109185a8,2},
    {0x10918658,2}, {0x10918a78,2}, {0x10a20644,2}, {0x10a206f4,2}, {0x10a20854,2},
    {0x10a20a6c,2}, {0x10a20c28,2}, {0x10a0db64,2}, {0x10a0dd74,2}, {0x10a20384,2},
    {0x10a204e4,2}, {0x10fc18b4,2}, {0x10fc1964,2}, {0x10f88b70,2}, {0x10fed11c,2},
    {0x10fed1cc,2}, {0x10fed3dc,2}, {0x10fed53c,2}, {0x10feebd8,2}, {0x10feec88,2},
    {0x10fb93a4,2}, {0x10fb9504,2}, {0x10fb9664,2}, {0x10fb9874,2}, {0x110062b4,2},
    {0x11006414,2}, {0x11006574,2}, {0x11006624,2}, {0x11006ebc,2}, {0x110070cc,2},
    {0x1100717c,2}, {0x10feccfc,2}, {0x11018df0,2}, {0x110190ec,2}, {0x11019bac,2},
    {0x11019c5c,2}, {0x11019dbc,2}, {0x11003798,2}, {0x110038f8,2}, {0x11005ff4,2},
    {0x10a20594,0,true}, {0x10a207a4,0,false}, {0x10a20b78,0,true}, {0x10a20f98,0,false},
    {0x10a0dcc4,0,true}, {0x10879e74,0,false}, {0x109ec2d8,0,false}, {0x109180d8,0,true},
    {0x109182e8,0,true}, {0x109187b8,0,false}, {0x10918bd8,0,false}, {0x10918e98,0,true},
    {0x10919208,0,false}, {0x108fdc38,0,false}, {0x108fe3c8,0,true}, {0x108fe738,0,false},
    {0x108ffda8,0,true}, {0x108e89a4,0,true}, {0x108e8a54,0,true}, {0x108e8b04,0,true},
    {0x108c34d4,0,true}, {0x108e9498,0,false}, {0x108ea708,0,false}, {0x108d8744,0,false},
    {0x108d913c,0,true}, {0x108d981c,0,true}, {0x108c24b4,0,false}, {0x108c3374,0,true},
    {0x108b1ec0,0,false}, {0x108b2180,0,false}, {0x108b22e0,0,true}, {0x108b2700,0,false},
    {0x108b2d74,0,true}, {0x1088cae4,0,true}, {0x1088ccf4,0,true}, {0x1088d114,0,true},
    {0x1088d3d4,0,false}, {0x1087a470,0,false}, {0x1087a908,0,false}, {0x1087ab18,0,true},
    {0x1087afd0,0,true}, {0x1087b4b4,0,true}, {0x110187a8,0,false}, {0x11018a68,0,true},
    {0xe75e620,0,false}, {0x11018d40,0,false}, {0x11019afc,0,true}, {0x11019d0c,0,true},
    {0x11005dd4,0,false}, {0x11005f44,0,true}, {0x11006204,0,true}, {0x11006364,0,false},
    {0x110064c4,0,true}, {0x1100701c,0,true}, {0x10fece5c,0,false}, {0x10fed48c,0,true},
    {0x10feeb28,0,true}, {0x10fb90e4,0,true}, {0x10fb9194,0,true}, {0x10fb92f4,0,true},
    {0x10fb9454,0,true}, {0x10fb95b4,0,true}, {0x10fb97c4,0,true}, {0x10fc1f50,0,false},
    {0x10f88ac0,0,true}, {0x11006e0c,2,true}, {0x108d8f2c,2,true}, {0x10a20d88,1,true},
    {0x108fe688,1,true}, {0x1088cc44,1,true}, {0x1088d274,1,false}, {0x1087c41c,1,true},
};
constexpr size_t kCount = sizeof(kTargets) / sizeof(kTargets[0]);

constexpr unsigned char kExpected[16] = {0x02, 0x20, 0x41, 0xa9, 0x09, 0x04,
                                         0x40, 0xf9, 0x20, 0x05, 0x88, 0x8b,
                                         0x68, 0x00, 0x00, 0x36};

constexpr const char *kModuleId = "no_updates.main";
constexpr const char *kBoxModuleId = "no_updates.selection_box";
constexpr const char *kBoxColorPresetId = "no_updates.box_color_preset";

using Fn = uintptr_t (*)(void *, void *, void *, void *, void *, void *,
                         void *, void *);

std::atomic<bool> gFrozen[3];
Fn gOrig[kCount]{};

template <size_t I>
uintptr_t detour(void *a, void *b, void *c, void *d, void *e, void *f,
                 void *g, void *h) {
  if (gFrozen[kTargets[I].group].load(std::memory_order_relaxed))
    return 0;
  return gOrig[I](a, b, c, d, e, f, g, h);
}

template <size_t... I>
std::array<void *, sizeof...(I)> makeDetours(std::index_sequence<I...>) {
  return {reinterpret_cast<void *>(&detour<I>)...};
}

uintptr_t gBase = 0;

uintptr_t findBase() {
  std::ifstream maps("/proc/self/maps");
  std::string line;
  while (std::getline(maps, line)) {
    if (line.find("libminecraftpe.so") == std::string::npos)
      continue;
    size_t sp1 = line.find(' ');
    size_t sp2 = line.find(' ', sp1 + 1);
    if (sp1 == std::string::npos || sp2 == std::string::npos)
      continue;
    unsigned long long off = strtoull(line.c_str() + sp2 + 1, nullptr, 16);
    if (off == 0)
      return static_cast<uintptr_t>(strtoull(line.c_str(), nullptr, 16));
  }
  return 0;
}

std::string filesDir() {
  std::string pkg;
  {
    std::ifstream f("/proc/self/cmdline");
    std::getline(f, pkg, '\0');
  }
  if (pkg.empty())
    pkg = "com.mojang.minecraftpe";
  const char *dirs[] = {"/data/data/", "/storage/emulated/0/Android/data/"};
  for (const char *d : dirs) {
    std::string base = std::string(d) + pkg + "/files/";
    std::ofstream w(base + "no_updates.state", std::ios::app);
    if (w.good())
      return base;
  }
  return "";
}

bool loadState() {
  std::string d = filesDir();
  if (d.empty())
    return false;
  std::ifstream f(d + "no_updates.state");
  char c = '0';
  f >> c;
  return c == '1';
}

void saveState(bool on) {
  std::string d = filesDir();
  if (d.empty())
    return;
  std::ofstream f(d + "no_updates.state", std::ios::trunc);
  f << (on ? '1' : '0');
}

// ============================================================================
// 2. Modulo Externo: Selection Box 3D (Toggle + Configuracao de Cor)
// ============================================================================
struct Vec3 {
  float x, y, z;
};

struct BlockPos {
  int x, y, z;
};

struct RGBA {
  float r, g, b, a;
};

struct HashedString {
  uint64_t hash;
  std::string str;

  explicit HashedString(const std::string &s) : hash(computeHash(s)), str(s) {}

  static uint64_t computeHash(const std::string &s) {
    uint64_t h = 0xCBF29CE484222325ULL;
    for (unsigned char c : s) {
      h ^= c;
      h *= 0x100000001B3ULL;
    }
    return h;
  }
};

struct MaterialPtr {
  void *ptr = nullptr;
  MaterialPtr() = default;
  explicit operator bool() const { return ptr != nullptr; }
};

std::mutex g_boxMutex;
std::atomic<bool> g_boxEnabled{true};
std::atomic<bool> g_boxCyanPreset{false};

RGBA g_boxColor{1.0f, 0.85f, 0.1f, 0.90f};
RGBA g_pos1Color{0.2f, 1.0f, 0.2f, 0.95f};
RGBA g_pos2Color{0.2f, 0.6f, 1.0f, 0.95f};

bool g_hasPos1 = false;
bool g_hasPos2 = false;
BlockPos g_pos1{0, 0, 0};
BlockPos g_pos2{0, 0, 0};

struct ClipboardBlock {
  int dx, dy, dz;
  std::string blockName;
};
std::vector<ClipboardBlock> g_clipboard;

using RenderLevelFn = void (*)(void *, void *, void *);
using TessellatorBeginFn = void (*)(void *, int, int, bool);
using TessellatorVertexFn = void (*)(void *, float, float, float);
using TessellatorColorFn = void (*)(void *, float, float, float, float);
using MeshRenderImmediatelyFn = void (*)(void *, void *, MaterialPtr *);
using GetMatFn = MaterialPtr *(*)(MaterialPtr *, void *, const HashedString &);

RenderLevelFn g_renderLevelOriginal = nullptr;
void *g_renderLevelTarget = nullptr;

TessellatorBeginFn g_tessBegin = nullptr;
TessellatorVertexFn g_tessVertex = nullptr;
TessellatorColorFn g_tessColor = nullptr;
MeshRenderImmediatelyFn g_meshRenderImmediately = nullptr;
GetMatFn g_getMaterial = nullptr;

void *g_renderMaterialGroup = nullptr;
MaterialPtr g_matSelection;
pl::memory::HookHandle g_boxRenderHook;

constexpr uintptr_t SCREEN_CONTEXT_TESSELLATOR_OFFSET = 0xC8;
constexpr uintptr_t SCREEN_CONTEXT_COLOR_HOLDER_OFFSET = 0x20;
constexpr uintptr_t SHADER_COLOR_DIRTY_OFFSET = 0x10;
constexpr uintptr_t LEVEL_RENDERER_CAMERA_POS_OFFSET = 0x350;

constexpr const char *TESSELLATOR_BEGIN_PATTERN =
    "? ? ? D1 ? ? ? FD ? ? ? 6D ? ? ? 6D ? ? ? 6D ? ? ? A9 ? ? ? A9 ? ? ? A9 ? ? ? A9 ? ? ? A9 ? ? ? 91 57 D0 3B D5";
constexpr const char *TESSELLATOR_VERTEX_PATTERN =
    "? ? ? 52 ? ? ? 39 04 01 27 1E 00 08 24 1E 21 08 24 1E 42 08 24 1E 63 08 24 1E 08 00 38 1E";
constexpr const char *TESSELLATOR_COLOR_PATTERN =
    "? ? ? 71 ? ? ? 54 E9 03 00 2A ? ? ? ? ? ? ? 91 ? ? ? ? ? ? ? 78 6B 09 0C 8B";

void saveBoxConfig() {
  std::string d = filesDir();
  if (d.empty())
    return;
  std::lock_guard<std::mutex> lock(g_boxMutex);
  std::ofstream f(d + "selection_box.cfg", std::ios::trunc);
  if (f.good()) {
    f << (g_boxEnabled.load() ? 1 : 0) << " "
      << (g_boxCyanPreset.load() ? 1 : 0) << " "
      << g_boxColor.r << " " << g_boxColor.g << " " << g_boxColor.b << " " << g_boxColor.a << "\n";
  }
}

void loadBoxConfig() {
  std::string d = filesDir();
  if (d.empty())
    return;
  std::ifstream f(d + "selection_box.cfg");
  if (!f.good())
    return;

  int enabled = 1, cyan = 0;
  RGBA col{1.0f, 0.85f, 0.1f, 0.90f};
  if (f >> enabled >> cyan >> col.r >> col.g >> col.b >> col.a) {
    g_boxEnabled.store(enabled != 0);
    g_boxCyanPreset.store(cyan != 0);
    std::lock_guard<std::mutex> lock(g_boxMutex);
    g_boxColor = col;
  }
}

void applyColorPreset(bool useCyan) {
  std::lock_guard<std::mutex> lock(g_boxMutex);
  if (useCyan) {
    g_boxColor = {0.05f, 0.92f, 1.0f, 0.92f};
  } else {
    g_boxColor = {1.0f, 0.85f, 0.1f, 0.90f};
  }
}

bool setBoxColorByNameOrRgb(const std::string &arg1, std::istringstream &rest) {
  std::string low = arg1;
  for (char &c : low) {
    c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
  }

  RGBA chosen{1.0f, 0.85f, 0.1f, 0.90f};
  if (low == "gold" || low == "yellow") {
    chosen = {1.0f, 0.85f, 0.1f, 0.90f};
  } else if (low == "cyan" || low == "aqua") {
    chosen = {0.05f, 0.92f, 1.0f, 0.92f};
  } else if (low == "green" || low == "lime") {
    chosen = {0.15f, 1.0f, 0.35f, 0.92f};
  } else if (low == "red") {
    chosen = {1.0f, 0.2f, 0.25f, 0.92f};
  } else if (low == "purple" || low == "magenta") {
    chosen = {0.75f, 0.25f, 1.0f, 0.92f};
  } else if (low == "white") {
    chosen = {1.0f, 1.0f, 1.0f, 0.95f};
  } else {
    int r = 0, g = 0, b = 0;
    try {
      r = std::stoi(arg1);
    } catch (...) {
      return false;
    }
    if (!(rest >> g >> b))
      return false;
    r = std::clamp(r, 0, 255);
    g = std::clamp(g, 0, 255);
    b = std::clamp(b, 0, 255);
    chosen = {r / 255.0f, g / 255.0f, b / 255.0f, 0.92f};
  }

  {
    std::lock_guard<std::mutex> lock(g_boxMutex);
    g_boxColor = chosen;
  }
  saveBoxConfig();
  return true;
}

template <typename T>
T readMem(const void *base, uintptr_t offset) {
  if (!base)
    return T{};
  T val{};
  std::memcpy(&val, reinterpret_cast<const uint8_t *>(base) + offset, sizeof(T));
  return val;
}

class ScopedShaderColor {
public:
  explicit ScopedShaderColor(void *screenContext) : m_screenContext(screenContext) {
    if (!m_screenContext)
      return;
    m_colorHolder = readMem<uint8_t *>(m_screenContext, SCREEN_CONTEXT_COLOR_HOLDER_OFFSET);
    if (m_colorHolder) {
      std::memcpy(m_savedColor.data(), m_colorHolder, sizeof(float) * 4);
      const float white[4] = {1.0f, 1.0f, 1.0f, 1.0f};
      std::memcpy(m_colorHolder, white, sizeof(white));
      m_colorHolder[SHADER_COLOR_DIRTY_OFFSET] = 1;
    }
  }

  ~ScopedShaderColor() {
    if (m_colorHolder) {
      std::memcpy(m_colorHolder, m_savedColor.data(), sizeof(float) * 4);
      m_colorHolder[SHADER_COLOR_DIRTY_OFFSET] = 1;
    }
  }

private:
  void *m_screenContext = nullptr;
  uint8_t *m_colorHolder = nullptr;
  std::array<float, 4> m_savedColor{1.0f, 1.0f, 1.0f, 1.0f};
};

uintptr_t findByPattern(const char *pattern) {
  struct Segment {
    uintptr_t start;
    size_t size;
  };
  std::vector<Segment> segments;

  dl_iterate_phdr([](struct dl_phdr_info *info, size_t, void *data) -> int {
    if (info->dlpi_name && std::strstr(info->dlpi_name, "libminecraftpe.so")) {
      auto *segs = static_cast<std::vector<Segment> *>(data);
      for (int i = 0; i < info->dlpi_phnum; ++i) {
        if (info->dlpi_phdr[i].p_type == PT_LOAD && (info->dlpi_phdr[i].p_flags & PF_X)) {
          segs->push_back({info->dlpi_addr + info->dlpi_phdr[i].p_vaddr, info->dlpi_phdr[i].p_memsz});
        }
      }
      return 1;
    }
    return 0;
  }, &segments);

  std::vector<int16_t> bytes;
  const char *p = pattern;
  while (*p) {
    while (*p == ' ')
      ++p;
    if (!*p)
      break;
    if (*p == '?') {
      bytes.push_back(-1);
      while (*p == '?')
        ++p;
    } else {
      char *end = nullptr;
      long val = std::strtol(p, &end, 16);
      bytes.push_back(static_cast<int16_t>(val));
      p = end;
    }
  }

  if (bytes.empty())
    return 0;

  for (const auto &seg : segments) {
    const auto *data = reinterpret_cast<const uint8_t *>(seg.start);
    if (seg.size < bytes.size())
      continue;
    for (size_t i = 0; i <= seg.size - bytes.size(); ++i) {
      bool match = true;
      for (size_t j = 0; j < bytes.size(); ++j) {
        if (bytes[j] != -1 && data[i + j] != static_cast<uint8_t>(bytes[j])) {
          match = false;
          break;
        }
      }
      if (match)
        return seg.start + i;
    }
  }
  return 0;
}

void appendBoxLines(std::vector<std::pair<Vec3, Vec3>> &lines,
                    float minX, float minY, float minZ,
                    float maxX, float maxY, float maxZ) {
  lines.push_back({{minX, minY, minZ}, {maxX, minY, minZ}});
  lines.push_back({{maxX, minY, minZ}, {maxX, minY, maxZ}});
  lines.push_back({{maxX, minY, maxZ}, {minX, minY, maxZ}});
  lines.push_back({{minX, minY, maxZ}, {minX, minY, minZ}});

  lines.push_back({{minX, maxY, minZ}, {maxX, maxY, minZ}});
  lines.push_back({{maxX, maxY, minZ}, {maxX, maxY, maxZ}});
  lines.push_back({{maxX, maxY, maxZ}, {minX, maxY, maxZ}});
  lines.push_back({{minX, maxY, maxZ}, {minX, maxY, minZ}});

  lines.push_back({{minX, minY, minZ}, {minX, maxY, minZ}});
  lines.push_back({{maxX, minY, minZ}, {maxX, maxY, minZ}});
  lines.push_back({{maxX, minY, maxZ}, {maxX, maxY, maxZ}});
  lines.push_back({{minX, minY, maxZ}, {minX, maxY, maxZ}});
}

void ensureMaterials() {
  if (g_matSelection)
    return;
  if (g_getMaterial && g_renderMaterialGroup) {
    HashedString matName("selection_box");
    g_getMaterial(&g_matSelection, g_renderMaterialGroup, matName);
  }
}

void RenderLevelHook(void *levelRenderer, void *screenContext, void *renderObj) {
  if (g_renderLevelOriginal) {
    g_renderLevelOriginal(levelRenderer, screenContext, renderObj);
  }

  if (!g_boxEnabled.load(std::memory_order_relaxed))
    return;
  if (!levelRenderer || !screenContext)
    return;
  if (!g_tessBegin || !g_tessVertex || !g_tessColor || !g_meshRenderImmediately)
    return;

  bool hasPos1 = false, hasPos2 = false;
  BlockPos p1{}, p2{};
  RGBA boxCol{}, p1Col{}, p2Col{};
  {
    std::lock_guard<std::mutex> lock(g_boxMutex);
    hasPos1 = g_hasPos1;
    hasPos2 = g_hasPos2;
    p1 = g_pos1;
    p2 = g_pos2;
    boxCol = g_boxColor;
    p1Col = g_pos1Color;
    p2Col = g_pos2Color;
  }

  if (!hasPos1 && !hasPos2)
    return;

  ensureMaterials();
  if (!g_matSelection)
    return;

  void *tessellator = readMem<void *>(screenContext, SCREEN_CONTEXT_TESSELLATOR_OFFSET);
  if (!tessellator)
    return;

  Vec3 camPos = readMem<Vec3>(levelRenderer, LEVEL_RENDERER_CAMERA_POS_OFFSET);

  auto drawLines = [&](const std::vector<std::pair<Vec3, Vec3>> &lines, const RGBA &c) {
    if (lines.empty())
      return;
    g_tessBegin(tessellator, 1, static_cast<int>(lines.size() * 2), false);
    g_tessColor(tessellator, c.r, c.g, c.b, c.a);
    for (const auto &[start, end] : lines) {
      g_tessVertex(tessellator, start.x - camPos.x, start.y - camPos.y, start.z - camPos.z);
      g_tessVertex(tessellator, end.x - camPos.x, end.y - camPos.y, end.z - camPos.z);
    }
    g_meshRenderImmediately(tessellator, screenContext, &g_matSelection);
  };

  ScopedShaderColor scopedColor(screenContext);
  const float eps = 0.004f;

  if (hasPos1) {
    std::vector<std::pair<Vec3, Vec3>> pos1Lines;
    appendBoxLines(pos1Lines,
                   static_cast<float>(p1.x) - eps, static_cast<float>(p1.y) - eps, static_cast<float>(p1.z) - eps,
                   static_cast<float>(p1.x + 1) + eps, static_cast<float>(p1.y + 1) + eps, static_cast<float>(p1.z + 1) + eps);
    drawLines(pos1Lines, p1Col);
  }

  if (hasPos2) {
    std::vector<std::pair<Vec3, Vec3>> pos2Lines;
    appendBoxLines(pos2Lines,
                   static_cast<float>(p2.x) - eps, static_cast<float>(p2.y) - eps, static_cast<float>(p2.z) - eps,
                   static_cast<float>(p2.x + 1) + eps, static_cast<float>(p2.y + 1) + eps, static_cast<float>(p2.z + 1) + eps);
    drawLines(pos2Lines, p2Col);
  }

  if (hasPos1 && hasPos2) {
    const float minX = static_cast<float>(std::min(p1.x, p2.x)) - eps;
    const float minY = static_cast<float>(std::min(p1.y, p2.y)) - eps;
    const float minZ = static_cast<float>(std::min(p1.z, p2.z)) - eps;
    const float maxX = static_cast<float>(std::max(p1.x, p2.x) + 1) + eps;
    const float maxY = static_cast<float>(std::max(p1.y, p2.y) + 1) + eps;
    const float maxZ = static_cast<float>(std::max(p1.z, p2.z) + 1) + eps;

    std::vector<std::pair<Vec3, Vec3>> boxLines;
    appendBoxLines(boxLines, minX, minY, minZ, maxX, maxY, maxZ);

    const int sizeX = std::abs(p2.x - p1.x) + 1;
    const int sizeY = std::abs(p2.y - p1.y) + 1;
    const int sizeZ = std::abs(p2.z - p1.z) + 1;

    if (sizeX <= 32 && sizeY <= 32 && sizeZ <= 32) {
      for (int x = 1; x < sizeX; ++x) {
        float fx = minX + static_cast<float>(x);
        boxLines.push_back({{fx, minY, minZ}, {fx, maxY, minZ}});
        boxLines.push_back({{fx, minY, maxZ}, {fx, maxY, maxZ}});
        boxLines.push_back({{fx, minY, minZ}, {fx, minY, maxZ}});
        boxLines.push_back({{fx, maxY, minZ}, {fx, maxY, maxZ}});
      }
      for (int z = 1; z < sizeZ; ++z) {
        float fz = minZ + static_cast<float>(z);
        boxLines.push_back({{minX, minY, fz}, {minX, maxY, fz}});
        boxLines.push_back({{maxX, minY, fz}, {maxX, maxY, fz}});
        boxLines.push_back({{minX, minY, fz}, {maxX, minY, fz}});
        boxLines.push_back({{minX, maxY, fz}, {maxX, maxY, fz}});
      }
    }

    drawLines(boxLines, boxCol);
  }
}

void setSelectionPos(int index, const BlockPos &pos) {
  std::lock_guard<std::mutex> lock(g_boxMutex);
  if (index == 1) {
    g_pos1 = pos;
    g_hasPos1 = true;
  } else if (index == 2) {
    g_pos2 = pos;
    g_hasPos2 = true;
  }
}

void clearSelectionPos() {
  std::lock_guard<std::mutex> lock(g_boxMutex);
  g_hasPos1 = false;
  g_hasPos2 = false;
}

struct CommandResult {
  bool handled = false;
  std::string replyMessage;
};

CommandResult handleSemicolonCommand(const std::string &rawMessage, const BlockPos &playerPos) {
  if (rawMessage.empty() || rawMessage[0] != ';') {
    return {false, ""};
  }

  std::istringstream iss(rawMessage.substr(1));
  std::string cmd;
  iss >> cmd;
  for (char &c : cmd) {
    c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
  }

  if (cmd == "pos1" || cmd == "1") {
    setSelectionPos(1, playerPos);
    return {true, "§a[Box3D] Pos1 definida em (" + std::to_string(playerPos.x) + ", " +
                  std::to_string(playerPos.y) + ", " + std::to_string(playerPos.z) + ")"};
  }

  if (cmd == "pos2" || cmd == "2") {
    setSelectionPos(2, playerPos);
    return {true, "§b[Box3D] Pos2 definida em (" + std::to_string(playerPos.x) + ", " +
                  std::to_string(playerPos.y) + ", " + std::to_string(playerPos.z) + ")"};
  }

  if (cmd == "clear" || cmd == "desel") {
    clearSelectionPos();
    return {true, "§e[Box3D] Selecao limpa."};
  }

  if (cmd == "box") {
    std::string mode;
    if (iss >> mode) {
      for (char &c : mode)
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
      if (mode == "on" || mode == "true" || mode == "1") {
        g_boxEnabled.store(true);
        saveBoxConfig();
        return {true, "§a[Box3D] Caixa 3D ativada."};
      }
      if (mode == "off" || mode == "false" || mode == "0") {
        g_boxEnabled.store(false);
        saveBoxConfig();
        return {true, "§c[Box3D] Caixa 3D desativada."};
      }
    }
    bool nextState = !g_boxEnabled.load();
    g_boxEnabled.store(nextState);
    saveBoxConfig();
    return {true, std::string("§e[Box3D] Caixa 3D ") + (nextState ? "ativada." : "desativada.")};
  }

  if (cmd == "boxcolor" || cmd == "color") {
    std::string arg1;
    if (!(iss >> arg1)) {
      return {true, "§e[Box3D] Uso: ;boxcolor <gold|cyan|green|red|purple|white|R G B>"};
    }
    if (!setBoxColorByNameOrRgb(arg1, iss)) {
      return {true, "§c[Box3D] Cor invalida. Use nome ou RGB (ex: ;boxcolor 255 120 0)"};
    }
    return {true, "§a[Box3D] Cor da caixa atualizada e salva!"};
  }

  if (cmd == "help") {
    return {true, "§e[Box3D] Comandos: ;pos1, ;pos2, ;clear, ;box [on|off], ;boxcolor <cor|R G B>"};
  }

  return {true, "§c[Box3D] Comando desconhecido: ;" + cmd + " (;help)"};
}

bool installSelectionBoxHook() {
  if (!g_tessBegin)
    g_tessBegin = reinterpret_cast<TessellatorBeginFn>(findByPattern(TESSELLATOR_BEGIN_PATTERN));
  if (!g_tessVertex)
    g_tessVertex = reinterpret_cast<TessellatorVertexFn>(findByPattern(TESSELLATOR_VERTEX_PATTERN));
  if (!g_tessColor)
    g_tessColor = reinterpret_cast<TessellatorColorFn>(findByPattern(TESSELLATOR_COLOR_PATTERN));

  if (!g_renderLevelTarget || !g_tessBegin || !g_tessVertex || !g_tessColor) {
    return false;
  }

  g_boxRenderHook = pl::memory::HookHandle(
      g_renderLevelTarget,
      reinterpret_cast<void *>(&RenderLevelHook),
      reinterpret_cast<void **>(&g_renderLevelOriginal),
      pl::memory::HookPriority::Normal);

  return g_boxRenderHook.installed();
}

void removeSelectionBoxHook() {
  g_boxRenderHook.reset();
  g_renderLevelOriginal = nullptr;
}

void onToggle(std::string_view id, bool enabled) {
  if (id == kModuleId) {
    for (int i = 0; i < 3; ++i)
      gFrozen[i].store(enabled);
    saveState(enabled);
  } else if (id == kBoxModuleId) {
    g_boxEnabled.store(enabled);
    saveBoxConfig();
  } else if (id == kBoxColorPresetId) {
    g_boxCyanPreset.store(enabled);
    applyColorPreset(enabled);
    saveBoxConfig();
  }
}

} // namespace

class NoUpdatesMod {
public:
  static NoUpdatesMod &instance() {
    static NoUpdatesMod mod;
    return mod;
  }

  NoUpdatesMod() : mSelf(*ll::mod::NativeMod::current()) {}

  bool load() { return true; }

  bool enable() {
    auto &log = mSelf.getLogger();
    uintptr_t base = findBase();
    if (!base) {
      log.info("libminecraftpe.so not found");
      return false;
    }
    gBase = base;

    const bool savedOn = loadState();
    for (int i = 0; i < 3; ++i)
      gFrozen[i].store(savedOn);

    loadBoxConfig();
    applyColorPreset(g_boxCyanPreset.load());

    static const auto detours = makeDetours(std::make_index_sequence<kCount>{});
    int ok = 0, bad = 0, kept = 0;
    for (size_t i = 0; i < kCount; ++i) {
      if (!kTargets[i].on) {
        ++kept;
        continue;
      }
      auto *addr = reinterpret_cast<void *>(base + kTargets[i].rva);
      if (std::memcmp(addr, kExpected, sizeof(kExpected)) != 0) {
        ++bad;
        continue;
      }
      mHooks[i] = pl::memory::HookHandle(
          addr, detours[i], reinterpret_cast<void **>(&gOrig[i]),
          pl::memory::HookPriority::Normal);
      if (mHooks[i].installed())
        ++ok;
      else
        ++bad;
    }

    log.info("{} hooks installed, {} failed verification, {} kept untouched "
             "by design (of {})",
             ok, bad, kept, static_cast<int>(kCount));
    if (ok == 0)
      return false;

    const bool boxHookOk = installSelectionBoxHook();
    log.info("Selection Box 3D hook installed: {}", boxHookOk ? "yes" : "pending target");

    bool mainReg = pl::modmenu::ModuleBuilder(kModuleId, "No Updates")
                       .modId(mSelf.getId())
                       .description("Freezes block updates: sand, gravel, water, "
                                    "lava, redstone, plants, fire, ladders...")
                       .defaultEnabled(savedOn)
                       .onToggle(onToggle)
                       .registerModule();

    bool boxReg = pl::modmenu::ModuleBuilder(kBoxModuleId, "Selection Box 3D")
                      .modId(mSelf.getId())
                      .description("Toggles 3D selection box rendering (;box on/off, ;boxcolor)")
                      .defaultEnabled(g_boxEnabled.load())
                      .onToggle(onToggle)
                      .registerModule();

    bool presetReg = pl::modmenu::ModuleBuilder(kBoxColorPresetId, "Box Color: Cyan / Gold")
                         .modId(mSelf.getId())
                         .description("Switches box color between Gold (OFF) and Cyan (ON)")
                         .defaultEnabled(g_boxCyanPreset.load())
                         .onToggle(onToggle)
                         .registerModule();

    return mainReg && boxReg && presetReg;
  }

  bool disable() {
    for (int i = 0; i < 3; ++i)
      gFrozen[i].store(false);
    removeSelectionBoxHook();
    pl::modmenu::unregisterModule(kBoxColorPresetId);
    pl::modmenu::unregisterModule(kBoxModuleId);
    pl::modmenu::unregisterModule(kModuleId);
    for (auto &h : mHooks)
      h.reset();
    return true;
  }

  bool unload() { return true; }

private:
  ll::mod::NativeMod &mSelf;
  std::array<pl::memory::HookHandle, kCount> mHooks;
};

PL_REGISTER_MOD(NoUpdatesMod, NoUpdatesMod::instance())