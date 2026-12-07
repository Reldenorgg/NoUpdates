// No Updates (freeze only) for Levi Launcher - Minecraft Bedrock 1.26.66.01 (arm64)
// Freezes block events (queued ticks, random ticks, redstone updates, block
// place handlers). SEL / DEL / FILL / HUD were removed.
// kTargets: the 165 handlers of 26.52.3 were remapped to 26.66 by RTTI type
// name (FrostedIceBlock was renamed CrackingIceBlock). Each address is still
// verified against kExpected at load time.
#include <pl/Mod.hpp>
#include <pl/ModMenu.hpp>
#include <pl/memory/Hook.hpp>

#include <array>
#include <atomic>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <string>
#include <string_view>
#include <utility>

namespace {

struct Target {
  uintptr_t rva; // operator() thunk of a block event handler
  int group;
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
};
constexpr size_t kCount = sizeof(kTargets) / sizeof(kTargets[0]);

constexpr unsigned char kExpected[16] = {0x02, 0x20, 0x41, 0xa9, 0x09, 0x04,
                                         0x40, 0xf9, 0x20, 0x05, 0x88, 0x8b,
                                         0x68, 0x00, 0x00, 0x36};

constexpr const char *kModuleId = "no_updates.main";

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
std::string gLogPath = "/dev/null";

void logLine(const std::string &line) {
  std::ofstream f(gLogPath, std::ios::app);
  if (f.good())
    f << line << "\n";
}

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

void onToggle(std::string_view id, bool enabled) {
  if (id == kModuleId) {
    for (int i = 0; i < 3; ++i)
      gFrozen[i].store(enabled);
    saveState(enabled);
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
    gLogPath = "/dev/null";

    const bool savedOn = loadState();
    for (int i = 0; i < 3; ++i)
      gFrozen[i].store(savedOn);

    static const auto detours = makeDetours(std::make_index_sequence<kCount>{});
    int ok = 0, bad = 0;
    for (size_t i = 0; i < kCount; ++i) {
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
    log.info("{}/{} hooks installed ({} skipped)", ok, static_cast<int>(kCount),
             bad);
    if (ok == 0)
      return false;

    return pl::modmenu::ModuleBuilder(kModuleId, "No Updates")
        .modId(mSelf.getId())
        .description("Freezes block updates: sand, gravel, water, "
                     "lava, redstone, plants, fire, ladders...")
        .defaultEnabled(savedOn)
        .onToggle(onToggle)
        .registerModule();
  }

  bool disable() {
    for (int i = 0; i < 3; ++i)
      gFrozen[i].store(false);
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
