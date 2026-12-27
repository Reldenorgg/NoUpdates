// No Updates for Levi Launcher - Minecraft Bedrock 1.26.71.1 (arm64)
// Freezes block events (ticks, redstone, onPlace handlers...).
// Handlers with their own gameplay function (double chest, bed, banner, skull,
// portals, golem pumpkins, block entities...) are listed with on=false and are
// NOT hooked, so placing them never breaks.
// Same handler list as 1.26.66.01, addresses re-mapped for 1.26.71.1 and
// verified against expected bytes at load time.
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
  bool on = true; // false = handler kept untouched (has its own function)
};

constexpr Target kTargets[] = {
    {0x08873aa8,2}, // BlockRandomTick CopperBlock
    {0x08873c50,2}, // BlockRandomTick CopperBlock
    {0x08873df8,2}, // BlockRandomTick CopperBlock
    {0x08875524,2}, // BlockRandomTick CopperBlock
    {0x088756cc,2}, // BlockRandomTick CopperBlock
    {0x08875970,2}, // BlockRandomTick CopperBlock
    {0x0e5702ac,0,false}, // BlockPlace ?
    {0x102028c8,0}, // BlockPlace SeagrassBlock
    {0x10202a98,2}, // BlockQueuedTick SeagrassBlock
    {0x10202ba8,2}, // BlockQueuedTick ShelfBlock
    {0x10202d78,1}, // BlockRedstoneUpdate ShelfBlock
    {0x102033e8,0,false}, // BlockPlace BlockComponentEventSubscriber
    {0x1020353c,2}, // BlockQueuedTick SignBlock
    {0x102167fc,0}, // BlockPlace RedstoneTorchBlock
    {0x10216884,2}, // BlockQueuedTick TorchBlock
    {0x1021690c,1}, // BlockRedstoneUpdate RedstoneTorchBlock
    {0x10216c68,0}, // BlockPlace RepeaterBlock
    {0x10216cf0,2}, // BlockQueuedTick RepeaterBlock
    {0x10216e00,1}, // BlockRedstoneUpdate RepeaterBlock
    {0x10217b30,1}, // BlockStateChange RepeaterBlock
    {0x10217bb8,0,false}, // BlockPlace RespawnAnchorBlock
    {0x10217f18,2}, // BlockRandomTick SaplingBlock
    {0x10218138,0}, // BlockPlace ScaffoldingBlock
    {0x102181c0,2}, // BlockQueuedTick ScaffoldingBlock
    {0x102182e8,2}, // BlockQueuedTick SculkCatalystBlock
    {0x10218370,0,false}, // BlockPlace SculkSensorBlock
    {0x102183f8,2}, // BlockQueuedTick SculkSensorBlock
    {0x10218684,2}, // BlockQueuedTick SculkShriekerBlock
    {0x1021906c,0}, // BlockPlace SeaPickleBlock
    {0x102190f4,2}, // BlockQueuedTick SeaPickleBlock
    {0x1021917c,2}, // BlockRandomTick SeaPickleBlock
    {0x1022a628,2}, // BlockQueuedTick PistonArmBlock
    {0x1022a6b0,0}, // BlockPlace PistonBlock
    {0x1022a738,2}, // BlockQueuedTick PistonBlock
    {0x1022a7c0,1,false}, // BlockStateChange PistonBlock
    {0x1022a848,2}, // BlockRandomTick PitcherCropBlock
    {0x1022a8d0,0,false}, // BlockPlace PortalBlock
    {0x1022a958,2}, // BlockQueuedTick PortalBlock
    {0x1022a9e0,2}, // BlockRandomTick PortalBlock
    {0x1022aa68,0,false}, // BlockPlace PotentSulfurBlock
    {0x1022aaf0,2}, // BlockQueuedTick PotentSulfurBlock
    {0x1022ad40,0,false}, // BlockPlace PumpkinBlock
    {0x1022ae50,2}, // BlockRandomTick RedStoneOreBlock
    {0x1022aed8,0}, // BlockPlace RedStoneWireBlock
    {0x1022af60,2}, // BlockQueuedTick RedStoneWireBlock
    {0x1022afe8,1}, // BlockRedstoneUpdate RedStoneWireBlock
    {0x1022b070,2}, // BlockQueuedTick RedstoneLampBlock
    {0x1022b0f8,1}, // BlockRedstoneUpdate RedstoneLampBlock
    {0x1023b620,2}, // BlockRandomTick MudBlock
    {0x1023b6a8,2}, // BlockQueuedTick MultifaceBlock
    {0x1023c2f0,2}, // BlockRandomTick MushroomBlock
    {0x1023c378,2}, // BlockRandomTick MyceliumBlock
    {0x1023c400,2}, // BlockQueuedTick NetherFungusBlock
    {0x1023c488,2}, // BlockQueuedTick NetherSproutsBlock
    {0x1023c510,2}, // BlockRandomTick NetherWartBlock
    {0x1023c620,1}, // BlockRedstoneUpdate NoteBlock
    {0x1023c6a8,2}, // BlockRandomTick NyliumBlock
    {0x1023c730,0}, // BlockPlace ObserverBlock
    {0x1023c7b8,2}, // BlockQueuedTick ObserverBlock
    {0x1023c840,1}, // BlockStateChange ObserverBlock
    {0x1023c8c8,0}, // BlockPlace PaleHangingMossBlock
    {0x1023c950,2}, // BlockQueuedTick PaleHangingMossBlock
    {0x1023c9d8,2}, // BlockQueuedTick PaleMossCarpetBlock
    {0x1023ca60,2}, // BlockQueuedTick PathBlock
    {0x1024d3f0,2}, // BlockQueuedTick LanternBlock
    {0x1024d478,2}, // BlockRandomTick LeavesBlock
    {0x1024d500,0,false}, // BlockPlace LecternBlock
    {0x1024d588,2}, // BlockQueuedTick LecternBlock
    {0x1024d8ec,2}, // BlockQueuedTick LeverBlock
    {0x1024da84,0}, // BlockPlace LightningRodBlock
    {0x1024db0c,2}, // BlockQueuedTick LightningRodBlock
    {0x1024dcac,2}, // BlockRandomTick CopperBlock
    {0x1024dd34,0}, // BlockQueuedTick LiquidBlock
    {0x1024ddbc,0}, // BlockRandomTick LiquidBlock
    {0x1024df0c,0}, // BlockPlace LiquidBlockBase
    {0x1024dff8,0}, // BlockPlace LiquidBlockDynamic
    {0x1024e080,0}, // BlockQueuedTick LiquidBlockDynamic
    {0x1024ed0c,2}, // BlockQueuedTick MagmaBlock
    {0x1024ed94,2}, // BlockRandomTick MagmaBlock
    {0x1024ee1c,2}, // BlockRandomTick MangrovePropaguleBlock
    {0x1025f798,2}, // BlockRandomTick GrassBlockBase
    {0x1025f820,2}, // BlockQueuedTick GrindstoneBlock
    {0x1025f930,2}, // BlockQueuedTick HangingRootsBlock
    {0x1025fb50,1}, // BlockRedstoneUpdate HopperBlock
    {0x1025fbd8,2}, // BlockRandomTick IceBlock
    {0x1026004c,0,false}, // BlockPlace ItemFrameBlock
    {0x102600d4,2}, // BlockQueuedTick ItemFrameBlock
    {0x1026026c,0,false}, // BlockPlace JukeboxBlock
    {0x1026037c,0}, // BlockPlace KelpBlock
    {0x1026048c,2}, // BlockQueuedTick KelpBlock
    {0x10260514,2}, // BlockQueuedTick LadderBlock
    {0x1027273c,2}, // BlockQueuedTick EyeblossomBlock
    {0x102727c4,2}, // BlockRandomTick EyeblossomBlock
    {0x10272b28,0}, // BlockPlace FallingBlock
    {0x10272bb0,0}, // BlockQueuedTick FallingBlock
    {0x10272c38,2}, // BlockQueuedTick FarmBlock
    {0x10272cc0,2}, // BlockRandomTick FarmBlock
    {0x10272d48,0}, // BlockPlace FenceGateBlock
    {0x10272e58,2}, // BlockQueuedTick FenceGateBlock
    {0x10272ee0,1}, // BlockRedstoneUpdate FenceGateBlock
    {0x10272f68,0,false}, // BlockPlace FireBlock
    {0x10272ff0,2}, // BlockQueuedTick FireBlock
    {0x10273260,2}, // BlockQueuedTick FlowerBedBlock
    {0x10273370,2}, // BlockQueuedTick FlowerPotBlock
    {0x10273480,2}, // BlockRandomTick FlowerPotBlock
    {0x10273680,2}, // BlockQueuedTick FoliageBlock
    {0x10273708,0}, // BlockPlace FrogSpawnBlock
    {0x10273790,2}, // BlockQueuedTick FrogSpawnBlock
    {0x10273818,0}, // BlockPlace CrackingIceBlock
    {0x102738a0,2}, // BlockQueuedTick CrackingIceBlock
    {0x10285604,0,false}, // BlockPlace DaylightDetectorBlock
    {0x1028579c,2}, // BlockQueuedTick DetectorRailBlock
    {0x10285824,1}, // BlockRedstoneUpdate DetectorRailBlock
    {0x10285a44,2}, // BlockQueuedTick DispenserBlock
    {0x10285acc,1}, // BlockRedstoneUpdate DispenserBlock
    {0x10285b54,2}, // BlockQueuedTick DoorBlock
    {0x10285c64,1}, // BlockRedstoneUpdate DoorBlock
    {0x10285cec,0,false}, // BlockPlace DoublePlantBaseBlock
    {0x102864ac,2}, // BlockRandomTick DoubleSaplingBlock
    {0x102865bc,2}, // BlockQueuedTick DriedGhastBlock
    {0x10286644,0}, // BlockPlace DriedGhastBlock
    {0x10294f58,2}, // BlockQueuedTick CopperBulbBlock
    {0x10294fe0,1}, // BlockRedstoneUpdate CopperBulbBlock
    {0x102954ac,2}, // BlockRandomTick CopperBlock
    {0x102955bc,2}, // BlockRandomTick CopperChestBlock
    {0x10295858,2}, // BlockRandomTick CopperBlock
    {0x10295a14,2}, // BlockRandomTick CopperBlock
    {0x10296a64,2}, // BlockRandomTick CopperBlock
    {0x10296aec,0}, // BlockPlace CoralBlock
    {0x10296b74,2}, // BlockQueuedTick CoralBlock
    {0x10296bfc,0}, // BlockPlace CoralFan
    {0x10296c84,0}, // BlockPlace CoralFanHang
    {0x10296d94,2}, // BlockRandomTick CropBlock
    {0x10296ea4,2}, // BlockQueuedTick CrafterBlock
    {0x10296f2c,1}, // BlockRedstoneUpdate CrafterBlock
    {0x10297588,0,false}, // BlockPlace CreakingHeartBlock
    {0x10297610,2}, // BlockQueuedTick CreakingHeartBlock
    {0x1029789c,0}, // BlockPlace CoralPlantBlock
    {0x10297924,2}, // BlockQueuedTick CoralPlantBlock
    {0x102979ac,2}, // BlockQueuedTick CrystalClusterBlock
    {0x102b1c6c,0,false}, // BlockPlace CauldronBlock
    {0x102b1cf4,2}, // BlockQueuedTick CauldronBlock
    {0x102b1e8c,0}, // BlockPlace CaveVinesBlock
    {0x102b1f14,2}, // BlockQueuedTick CaveVinesBlock
    {0x102b2024,2}, // BlockRandomTick CaveVinesBlock
    {0x102b2134,0,false}, // BlockPlace ChemicalHeatBlock
    {0x102b21bc,2}, // BlockQueuedTick ChemicalHeatBlock
    {0x102b2244,2}, // BlockRandomTick ChemicalHeatBlock
    {0x102b2354,0,false}, // BlockPlace ChestBlock
    {0x102b24ec,2}, // BlockQueuedTick ChorusFlowerBlock
    {0x102b2574,2}, // BlockRandomTick ChorusFlowerBlock
    {0x102b25fc,2}, // BlockQueuedTick ChorusPlantBlock
    {0x102b2684,2}, // BlockQueuedTick CocoaBlock
    {0x102b270c,2}, // BlockRandomTick CocoaBlock
    {0x102b2794,2}, // BlockQueuedTick CommandBlock
    {0x102b28a4,1}, // BlockRedstoneUpdate CommandBlock
    {0x102b292c,0}, // BlockPlace ComparatorBlock
    {0x102b29b4,2}, // BlockQueuedTick ComparatorBlock
    {0x102b2ac4,1}, // BlockRedstoneUpdate ComparatorBlock
    {0x102b2b4c,1}, // BlockStateChange ComparatorBlock
    {0x102b2bd4,0,false}, // BlockPlace ComposterBlock
    {0x102b2ce4,2}, // BlockQueuedTick ComposterBlock
    {0x102b3298,0}, // BlockPlace ConcretePowderBlock
    {0x102b3320,0}, // BlockQueuedTick ConcretePowderBlock
    {0x102cd1ac,0,false}, // BlockPlace BorderBlock
    {0x102cd234,2}, // BlockQueuedTick WallBlock
    {0x102cd344,2}, // BlockQueuedTick BrushableBlock
    {0x102cd3cc,0}, // BlockPlace BubbleColumnBlock
    {0x102cd454,2}, // BlockQueuedTick BubbleColumnBlock
    {0x102cd4dc,2}, // BlockRandomTick BuddingAmethystBlock
    {0x102cd564,0}, // BlockPlace ButtonBlock
    {0x102cd674,2}, // BlockQueuedTick ButtonBlock
    {0x102cd6fc,2}, // BlockQueuedTick CactusBlock
    {0x102cd784,2}, // BlockRandomTick CactusBlock
    {0x102cd80c,2}, // BlockQueuedTick CakeBlock
    {0x102cd91c,0,false}, // BlockPlace CampfireBlock
    {0x102cdb3c,2}, // BlockQueuedTick CarpetBlock
    {0x103bd1d0,2}, // BlockQueuedTick BasePressurePlateBlock
    {0x103bd2b4,0}, // BlockPlace BaseRailBlock
    {0x103bd33c,2}, // BlockQueuedTick BaseRailBlock
    {0x103bd3c4,1}, // BlockRedstoneUpdate BaseRailBlock
    {0x103bd44c,1}, // BlockStateChange BaseRailBlock
    {0x103bd5e4,0,false}, // BlockPlace BedBlock
    {0x103bd804,2}, // BlockQueuedTick BellBlock
    {0x103bd914,0}, // BlockPlace BigDripleafBlock
    {0x103bd99c,2}, // BlockQueuedTick BigDripleafBlock
    {0x103bda24,1}, // BlockRedstoneUpdate BigDripleafBlock
    {0x103cc834,2}, // BlockQueuedTick AbstractCandleBlock
    {0x103cc944,2}, // BlockRandomTick BambooSaplingBlock
    {0x103cc9cc,0}, // BlockPlace BambooStalkBlock
    {0x103cca54,2}, // BlockQueuedTick BambooStalkBlock
    {0x103ccadc,2}, // BlockRandomTick BambooStalkBlock
    {0x103ccb64,0,false}, // BlockPlace BannerBlock
    {0x103ccbec,2}, // BlockQueuedTick BannerBlock
    {0x108e6920,0}, // BlockPlace TrapDoorBlock
    {0x108e69a8,1}, // BlockRedstoneUpdate TrapDoorBlock
    {0x108e6a30,0}, // BlockPlace TripWireBlock
    {0x108e6ab8,2}, // BlockQueuedTick TripWireBlock
    {0x108e6b40,0}, // BlockPlace TripWireHookBlock
    {0x108e6bc8,2}, // BlockQueuedTick TripWireHookBlock
    {0x108e6c50,0}, // BlockPlace TurtleEggBlock
    {0x108e6cd8,2}, // BlockQueuedTick TurtleEggBlock
    {0x108e6de8,0}, // BlockPlace TwistingVinesBlock
    {0x108e6e70,2}, // BlockQueuedTick TwistingVinesBlock
    {0x108ee1d8,2}, // BlockQueuedTick VineBlock
    {0x108ee260,2}, // BlockRandomTick VineBlock
    {0x108ee824,0,false}, // BlockPlace WallBlock
    {0x108ee934,0}, // BlockPlace WeepingVinesBlock
    {0x108ee9bc,2}, // BlockQueuedTick WeepingVinesBlock
    {0x1091898c,0,false}, // BlockPlace StrawBed
    {0x10918b24,1}, // BlockRedstoneUpdate StructureBlock
    {0x10918bac,2}, // BlockQueuedTick SugarCaneBlock
    {0x10918c34,2}, // BlockRandomTick SugarCaneBlock
    {0x10918dcc,2}, // BlockRandomTick SweetBerryBushBlock
    {0x10918e54,0}, // BlockPlace TargetBlock
    {0x10918edc,2}, // BlockQueuedTick TargetBlock
    {0x1091a30c,1}, // BlockRedstoneUpdate TntBlock
    {0x1091a394,0}, // BlockPlace TopSnowBlock
    {0x1091a41c,2}, // BlockQueuedTick TopSnowBlock
    {0x1091a4a4,2}, // BlockRandomTick TopSnowBlock
    {0x1091a52c,0}, // BlockPlace TorchBlock
    {0x1092e314,0,false}, // BlockPlace SkullBlock
    {0x1092e434,0}, // BlockPlace SmallDripleafBlock
    {0x1092e4bc,2}, // BlockQueuedTick SmallDripleafBlock
    {0x1092e654,0}, // BlockPlace SnifferEggBlock
    {0x1092e6dc,2}, // BlockQueuedTick SnifferEggBlock
    {0x1092e764,0,false}, // BlockPlace SoulFireBlock
    {0x1092e7ec,2}, // BlockQueuedTick SoulFireBlock
    {0x1092e874,0}, // BlockPlace SoulSandBlock
    {0x1092e8fc,2}, // BlockQueuedTick SoulSandBlock
    {0x1092e984,2}, // BlockRandomTick SoulSandBlock
    {0x1092f144,2}, // BlockQueuedTick SpeleothemBlock
    {0x1092f1cc,2}, // BlockRandomTick SpeleothemBlock
    {0x1092f2dc,0}, // BlockPlace SpongeBlock
    {0x1092f364,2}, // BlockQueuedTick SpongeBlock
    {0x1092f3ec,2}, // BlockQueuedTick SporeBlossomBlock
    {0x1092f5a4,2}, // BlockRandomTick StemBlock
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

// Cushions are entities: UpdateCushionSurvivalSystem removes them when their
// support is gone. Both of its entry points are skipped while frozen.
struct CushionTarget {
  uintptr_t rva;
  unsigned char expected[16];
};
constexpr CushionTarget kCushion[] = {
    {0x0c524020, {0xff, 0x43, 0x02, 0xd1, 0xfd, 0x7b, 0x06, 0xa9, 0xf5, 0x3b, 0x00, 0xf9, 0xf4, 0x4f, 0x08, 0xa9}},
    {0x0c5241c8, {0xff, 0xc3, 0x01, 0xd1, 0xfd, 0x7b, 0x04, 0xa9, 0xf6, 0x57, 0x05, 0xa9, 0xf4, 0x4f, 0x06, 0xa9}},
};
Fn gCushionOrig[2]{};

template <size_t I>
uintptr_t cushionDetour(void *a, void *b, void *c, void *d, void *e, void *f,
                        void *g, void *h) {
  if (gFrozen[0].load(std::memory_order_relaxed))
    return 0;
  return gCushionOrig[I](a, b, c, d, e, f, g, h);
}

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
    void *cushionDetours[] = {reinterpret_cast<void *>(&cushionDetour<0>),
                              reinterpret_cast<void *>(&cushionDetour<1>)};
    int cushion = 0;
    for (size_t i = 0; i < 2; ++i) {
      auto *addr = reinterpret_cast<void *>(base + kCushion[i].rva);
      if (std::memcmp(addr, kCushion[i].expected, 16) != 0)
        continue;
      mCushionHooks[i] = pl::memory::HookHandle(
          addr, cushionDetours[i],
          reinterpret_cast<void **>(&gCushionOrig[i]),
          pl::memory::HookPriority::Normal);
      if (mCushionHooks[i].installed())
        ++cushion;
    }
    log.info("cushion hooks installed: {} of 2", cushion);
    log.info("{} hooks installed, {} failed verification, {} kept untouched "
             "by design (of {})",
             ok, bad, kept, static_cast<int>(kCount));
    if (ok == 0)
      return false;
    return pl::modmenu::ModuleBuilder(kModuleId, "No Updates")
        .modId(mSelf.getId())
        .description("Freezes block updates: sand, gravel, water, lava, "
                     "redstone, plants, fire, ladders, cushions...")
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
    for (auto &h : mCushionHooks)
      h.reset();
    return true;
  }

  bool unload() { return true; }

private:
  ll::mod::NativeMod &mSelf;
  std::array<pl::memory::HookHandle, kCount> mHooks;
  std::array<pl::memory::HookHandle, 2> mCushionHooks;
};

PL_REGISTER_MOD(NoUpdatesMod, NoUpdatesMod::instance())
