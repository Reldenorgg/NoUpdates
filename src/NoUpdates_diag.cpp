// No Updates (freeze only) + DIAGNOSTIC logging - Minecraft Bedrock 1.26.66.01 (arm64)
// See NoUpdates.cpp for the freeze table. This build also logs which virtual
// functions of PistonBlock / PistonArmBlock / BedBlock run (behaviour unchanged)
// to /sdcard/Download/noupdates_diag.txt
#include <pl/Mod.hpp>
#include <pl/ModMenu.hpp>
#include <pl/memory/Hook.hpp>

#include <array>
#include <chrono>
#include <ctime>
#include <mutex>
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
    // ---- added for 1.26.66: onPlace handlers (65) + new tick/state handlers
    // on=true  -> frozen with the rest. on=false -> left alone on purpose.
    {0x10a20594,0,true}, // BlockPlace BambooStalkBlock: agenda crescimento/queda do bambu
    {0x10a207a4,0,false}, // BlockPlace BannerBlock: cria dados do bloco-entidade (padrao do estandarte)
    {0x10a20b78,0,true}, // BlockPlace BaseRailBlock: conecta/curva trilhos e checa energia
    {0x10a20f98,0,false}, // BlockPlace BedBlock: cria a outra metade da cama (cabeca/pes)
    {0x10a0dcc4,0,true}, // BlockPlace BigDripleafBlock: agenda tick de inclinacao
    {0x10879e74,0,false}, // BlockPlace BlockComponentEventSubscriber: componente generico de blocos de add-on
    {0x109ec2d8,0,false}, // BlockPlace BorderBlock: bloco de borda do mundo
    {0x109180d8,0,true}, // BlockPlace BubbleColumnBlock: agenda tick da coluna de bolhas
    {0x109182e8,0,true}, // BlockPlace ButtonBlock: agenda tick/estado de redstone
    {0x109187b8,0,false}, // BlockPlace CampfireBlock: inicializa bloco-entidade (itens cozinhando)
    {0x10918bd8,0,false}, // BlockPlace CauldronBlock: inicializa bloco-entidade/conteudo do caldeirao
    {0x10918e98,0,true}, // BlockPlace CaveVinesBlock: agenda crescimento das trepadeiras
    {0x10919208,0,false}, // BlockPlace ChemicalHeatBlock: bloco da edicao Educacao; funcao propria
    {0x108fdc38,0,false}, // BlockPlace ChestBlock: une bau duplo (pareamento)
    {0x108fe3c8,0,true}, // BlockPlace ComparatorBlock: recalcula sinal/agenda tick de redstone
    {0x108fe738,0,false}, // BlockPlace ComposterBlock: inicializa nivel do composteiro
    {0x108ffda8,0,true}, // BlockPlace CoralBlock: agenda morte do coral fora d'agua
    {0x108e89a4,0,true}, // BlockPlace CoralFan: agenda morte do leque fora d'agua
    {0x108e8a54,0,true}, // BlockPlace CoralFanHang: agenda morte do leque na parede
    {0x108e8b04,0,true}, // BlockPlace CoralPlantBlock: agenda morte do coral fora d'agua
    {0x108c34d4,0,true}, // BlockPlace CrackingIceBlock: agenda derretimento do gelo
    {0x108e9498,0,false}, // BlockPlace CreakingHeartBlock: coracao do creaking: pode gerar mob
    {0x108ea708,0,false}, // BlockPlace DaylightDetectorBlock: registra bloco-entidade do sensor
    {0x108d8744,0,false}, // BlockPlace DoublePlantBaseBlock: pode criar a metade superior da planta
    {0x108d913c,0,true}, // BlockPlace DriedGhastBlock: agenda hidratacao
    {0x108d981c,0,true}, // BlockPlace FenceGateBlock: atualiza estado aberto/in_wall por redstone
    {0x108c24b4,0,false}, // BlockPlace FireBlock: fogo acende portal do Nether (trySpawnPortal)
    {0x108c3374,0,true}, // BlockPlace FrogSpawnBlock: agenda eclosao
    {0x108b1ec0,0,false}, // BlockPlace ItemFrameBlock: inicializa bloco-entidade do quadro
    {0x108b2180,0,false}, // BlockPlace JukeboxBlock: inicializa bloco-entidade do toca-discos
    {0x108b22e0,0,true}, // BlockPlace KelpBlock: agenda crescimento
    {0x108b2700,0,false}, // BlockPlace LecternBlock: inicializa bloco-entidade do atril
    {0x108b2d74,0,true}, // BlockPlace LightningRodBlock: estado de energia
    {0x1088cae4,0,true}, // BlockPlace ObserverBlock: agenda pulso do observador
    {0x1088ccf4,0,true}, // BlockPlace PaleHangingMossBlock: agenda crescimento
    {0x1088d114,0,true}, // BlockPlace PistonBlock: checa se deve estender (redstone)
    {0x1088d3d4,0,false}, // BlockPlace PortalBlock: portal do Nether: validacao do portal
    {0x1087a470,0,false}, // BlockPlace PotentSulfurBlock: bloco novo da 26.66; funcao desconhecida
    {0x1087a908,0,false}, // BlockPlace PumpkinBlock: monta golem de neve/ferro
    {0x1087ab18,0,true}, // BlockPlace RedStoneWireBlock: recalcula energia/conexoes do fio
    {0x1087afd0,0,true}, // BlockPlace RedstoneTorchBlock: agenda tick e atualiza vizinhos
    {0x1087b4b4,0,true}, // BlockPlace RepeaterBlock: agenda tick de redstone
    {0x110187a8,0,false}, // BlockPlace RespawnAnchorBlock: ancora de respawn: estado/carga
    {0x11018a68,0,true}, // BlockPlace ScaffoldingBlock: agenda checagem de queda
    {0xe75e620,0,false}, // BlockPlace ScriptBlockCustomComponentsRegistry: blocos de add-on (scripts proprios)
    {0x11018d40,0,false}, // BlockPlace SculkSensorBlock: registra ouvinte de vibracao
    {0x11019afc,0,true}, // BlockPlace SeaPickleBlock: agenda checagem de agua
    {0x11019d0c,0,true}, // BlockPlace SeagrassBlock: agenda checagem de agua
    {0x11005dd4,0,false}, // BlockPlace SkullBlock: bloco-entidade da cabeca; wither/golem
    {0x11005f44,0,true}, // BlockPlace SmallDripleafBlock: agenda tick
    {0x11006204,0,true}, // BlockPlace SnifferEggBlock: agenda eclosao
    {0x11006364,0,false}, // BlockPlace SoulFireBlock: derivado do fogo (portal/placa de queima)
    {0x110064c4,0,true}, // BlockPlace SoulSandBlock: agenda coluna de bolhas
    {0x1100701c,0,true}, // BlockPlace SpongeBlock: absorve agua ao colocar
    {0x10fece5c,0,false}, // BlockPlace StrawBed: bloco novo da 26.66; funcao desconhecida
    {0x10fed48c,0,true}, // BlockPlace TargetBlock: estado de energia
    {0x10feeb28,0,true}, // BlockPlace TopSnowBlock: agenda checagem de neve
    {0x10fb90e4,0,true}, // BlockPlace TorchBlock: agenda checagem de suporte
    {0x10fb9194,0,true}, // BlockPlace TrapDoorBlock: atualiza estado aberto por redstone
    {0x10fb92f4,0,true}, // BlockPlace TripWireBlock: atualiza estado do fio
    {0x10fb9454,0,true}, // BlockPlace TripWireHookBlock: atualiza estado do gancho
    {0x10fb95b4,0,true}, // BlockPlace TurtleEggBlock: agenda eclosao
    {0x10fb97c4,0,true}, // BlockPlace TwistingVinesBlock: agenda crescimento
    {0x10fc1f50,0,false}, // BlockPlace WallBlock: conexoes visuais do muro
    {0x10f88ac0,0,true}, // BlockPlace WeepingVinesBlock: agenda crescimento
    {0x11006e0c,2,true}, // BlockQueuedTick SpeleothemBlock: estalactite/estalagmite: queda e crescimento
    {0x108d8f2c,2,true}, // BlockRandomTick DoubleSaplingBlock: crescimento de muda dupla
    {0x10a20d88,1,true}, // BlockStateChange BaseRailBlock: propagacao de energia nos trilhos
    {0x108fe688,1,true}, // BlockStateChange ComparatorBlock: propagacao do comparador
    {0x1088cc44,1,true}, // BlockStateChange ObserverBlock: propagacao do observador
    {0x1088d274,1,false}, // BlockStateChange PistonBlock: pode sincronizar o braco do piston
    {0x1087c41c,1,true}, // BlockStateChange RepeaterBlock: propagacao do repetidor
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
    logLine(std::string("==== TOGGLE ") + (enabled ? "ON" : "OFF") + " ====");
    for (int i = 0; i < 3; ++i)
      gFrozen[i].store(enabled);
    saveState(enabled);
  }
}

} // namespace


// ===================================================================
// DIAGNOSTIC: pass-through logging hooks on the virtual functions that
// PistonBlock / PistonArmBlock / BedBlock override. They never change
// behaviour: every register (x0-x8, q0-q7, lr) is preserved and the call
// continues into the original function. Log: /sdcard/Download/noupdates_diag.txt
// ===================================================================
constexpr size_t kDiagSlots = 24;

struct DiagTarget {
  uintptr_t rva;
  const char *label;
  unsigned char head[16];
};

constexpr DiagTarget kDiag[] = {
    {0x10887184, "Piston#45", {0xfd,0x7b,0xbe,0xa9,0xf3,0x0b,0x00,0xf9,0xfd,0x03,0x00,0x91,0x28,0x00,0x40,0xf9}},
    {0x10886a68, "Piston#56", {0xff,0x43,0x01,0xd1,0xfd,0x7b,0x01,0xa9,0xf8,0x5f,0x02,0xa9,0xf6,0x57,0x03,0xa9}},
    {0x10886eac, "Piston#75", {0xfd,0x7b,0xbd,0xa9,0xf6,0x57,0x01,0xa9,0xf4,0x4f,0x02,0xa9,0xfd,0x03,0x00,0x91}},
    {0x10887020, "Piston#76", {0xfd,0x7b,0xbd,0xa9,0xf6,0x57,0x01,0xa9,0xf4,0x4f,0x02,0xa9,0xfd,0x03,0x00,0x91}},
    {0x1088696c, "Piston#80", {0xfd,0x7b,0xbd,0xa9,0xf5,0x0b,0x00,0xf9,0xf4,0x4f,0x02,0xa9,0xfd,0x03,0x00,0x91}},
    {0x108867b8, "Piston#107", {0xfd,0x7b,0xbe,0xa9,0xf3,0x0b,0x00,0xf9,0xfd,0x03,0x00,0x91,0x40,0x34,0x40,0xf9}},
    {0x10886cf4, "Piston#122", {0xff,0x43,0x01,0xd1,0xfd,0x7b,0x02,0xa9,0xf5,0x1b,0x00,0xf9,0xf4,0x4f,0x04,0xa9}},
    {0x10884c54, "PistonArm#75", {0xfd,0x7b,0xbe,0xa9,0xf4,0x4f,0x01,0xa9,0xfd,0x03,0x00,0x91,0x08,0x00,0x40,0xf9}},
    {0x10885fb4, "PistonArm#76", {0xfd,0x7b,0xbe,0xa9,0xf4,0x4f,0x01,0xa9,0xfd,0x03,0x00,0x91,0x28,0x00,0x40,0xf9}},
    {0x10885d84, "PistonArm#77", {0xff,0x83,0x02,0xd1,0xfd,0x7b,0x06,0xa9,0xf8,0x5f,0x07,0xa9,0xf6,0x57,0x08,0xa9}},
    {0x10885f60, "PistonArm#78", {0xfd,0x7b,0xbe,0xa9,0xf4,0x4f,0x01,0xa9,0xfd,0x03,0x00,0x91,0x14,0xa8,0x43,0xb9}},
    {0x108849ec, "PistonArm#122", {0xff,0x83,0x01,0xd1,0xfd,0x7b,0x02,0xa9,0xf8,0x5f,0x03,0xa9,0xf6,0x57,0x04,0xa9}},
    {0x10a1ed40, "Bed#40", {0xff,0x43,0x01,0xd1,0xfd,0x7b,0x02,0xa9,0xf6,0x57,0x03,0xa9,0xf4,0x4f,0x04,0xa9}},
    {0x10a1ee00, "Bed#41", {0xfd,0x7b,0xbe,0xa9,0xf4,0x4f,0x01,0xa9,0xfd,0x03,0x00,0x91,0x34,0x34,0x40,0xf9}},
    {0x10a1ef90, "Bed#42", {0x01,0x00,0x00,0x14,0xff,0x43,0x02,0xd1,0xfd,0x7b,0x06,0xa9,0xf6,0x57,0x07,0xa9}},
    {0x10a1f138, "Bed#48", {0xff,0x43,0x02,0xd1,0xfd,0x7b,0x04,0xa9,0xf9,0x2b,0x00,0xf9,0xf8,0x5f,0x06,0xa9}},
    {0x10a1e2b8, "Bed#75", {0xe8,0x03,0x00,0xaa,0xe0,0x03,0x01,0xaa,0xe1,0x03,0x08,0xaa,0x01,0x00,0x00,0x14}},
    {0x10a1ecf4, "Bed#76", {0xfd,0x7b,0xbe,0xa9,0xf4,0x4f,0x01,0xa9,0xfd,0x03,0x00,0x91,0x28,0x00,0x40,0xf9}},
    {0x10a1e1a0, "Bed#77", {0xff,0x83,0x01,0xd1,0xfd,0x7b,0x02,0xa9,0xf7,0x1b,0x00,0xf9,0xf6,0x57,0x04,0xa9}},
    {0x10a1e9e4, "Bed#78", {0xfd,0x7b,0xbe,0xa9,0xf4,0x4f,0x01,0xa9,0xfd,0x03,0x00,0x91,0xf3,0x03,0x08,0xaa}},
    {0x10a1f0e0, "Bed#103", {0xfd,0x7b,0xbe,0xa9,0xf3,0x0b,0x00,0xf9,0xfd,0x03,0x00,0x91,0xe0,0x03,0x01,0xaa}},
    {0x10a1dec4, "Bed#104", {0xfd,0x7b,0xbf,0xa9,0xfd,0x03,0x00,0x91,0x20,0x34,0x40,0xf9,0xe8,0x03,0x01,0xaa}},
    {0x10a1df60, "Bed#107", {0x3f,0x1c,0x00,0x72,0xc0,0x05,0x00,0x54,0xfd,0x7b,0xbe,0xa9,0xf4,0x4f,0x01,0xa9}},
    {0x10a1f260, "Bed#130", {0xe8,0x0f,0x1d,0xfc,0xfd,0x7b,0x01,0xa9,0xf4,0x4f,0x02,0xa9,0xfd,0x43,0x00,0x91}},
};
static_assert(sizeof(kDiag) / sizeof(kDiag[0]) == kDiagSlots, "diag table size");

extern "C" {
__attribute__((used, visibility("hidden"))) void *gDiagOrig[kDiagSlots];
__attribute__((used, visibility("hidden"))) void diag_log(int id);
void diag_tramp_0();
void diag_tramp_1();
void diag_tramp_2();
void diag_tramp_3();
void diag_tramp_4();
void diag_tramp_5();
void diag_tramp_6();
void diag_tramp_7();
void diag_tramp_8();
void diag_tramp_9();
void diag_tramp_10();
void diag_tramp_11();
void diag_tramp_12();
void diag_tramp_13();
void diag_tramp_14();
void diag_tramp_15();
void diag_tramp_16();
void diag_tramp_17();
void diag_tramp_18();
void diag_tramp_19();
void diag_tramp_20();
void diag_tramp_21();
void diag_tramp_22();
void diag_tramp_23();
}

#if defined(__aarch64__)
asm(R"ASM(
.text
.macro DIAG_TRAMP idx
.p2align 2
.globl diag_tramp_\idx
.hidden diag_tramp_\idx
.type diag_tramp_\idx, %function
diag_tramp_\idx:
    hint #38
    stp x29, x30, [sp, #-224]!
    mov x29, sp
    stp x0, x1, [sp, #16]
    stp x2, x3, [sp, #32]
    stp x4, x5, [sp, #48]
    stp x6, x7, [sp, #64]
    str x8, [sp, #80]
    stp q0, q1, [sp, #96]
    stp q2, q3, [sp, #128]
    stp q4, q5, [sp, #160]
    stp q6, q7, [sp, #192]
    mov w0, #\idx
    bl diag_log
    ldp q6, q7, [sp, #192]
    ldp q4, q5, [sp, #160]
    ldp q2, q3, [sp, #128]
    ldp q0, q1, [sp, #96]
    ldr x8, [sp, #80]
    ldp x6, x7, [sp, #64]
    ldp x4, x5, [sp, #48]
    ldp x2, x3, [sp, #32]
    ldp x0, x1, [sp, #16]
    ldp x29, x30, [sp], #224
    adrp x16, gDiagOrig
    add x16, x16, :lo12:gDiagOrig
    ldr x16, [x16, #(\idx * 8)]
    br x16
.size diag_tramp_\idx, . - diag_tramp_\idx
.endm
DIAG_TRAMP 0
DIAG_TRAMP 1
DIAG_TRAMP 2
DIAG_TRAMP 3
DIAG_TRAMP 4
DIAG_TRAMP 5
DIAG_TRAMP 6
DIAG_TRAMP 7
DIAG_TRAMP 8
DIAG_TRAMP 9
DIAG_TRAMP 10
DIAG_TRAMP 11
DIAG_TRAMP 12
DIAG_TRAMP 13
DIAG_TRAMP 14
DIAG_TRAMP 15
DIAG_TRAMP 16
DIAG_TRAMP 17
DIAG_TRAMP 18
DIAG_TRAMP 19
DIAG_TRAMP 20
DIAG_TRAMP 21
DIAG_TRAMP 22
DIAG_TRAMP 23
)ASM");
#endif

namespace {
void (*const kTramps[kDiagSlots])() = {
    diag_tramp_0,
    diag_tramp_1,
    diag_tramp_2,
    diag_tramp_3,
    diag_tramp_4,
    diag_tramp_5,
    diag_tramp_6,
    diag_tramp_7,
    diag_tramp_8,
    diag_tramp_9,
    diag_tramp_10,
    diag_tramp_11,
    diag_tramp_12,
    diag_tramp_13,
    diag_tramp_14,
    diag_tramp_15,
    diag_tramp_16,
    diag_tramp_17,
    diag_tramp_18,
    diag_tramp_19,
    diag_tramp_20,
    diag_tramp_21,
    diag_tramp_22,
    diag_tramp_23
};

std::string diagStamp() {
  using namespace std::chrono;
  auto now = system_clock::now();
  std::time_t t = system_clock::to_time_t(now);
  int ms = static_cast<int>(
      duration_cast<milliseconds>(now.time_since_epoch()).count() % 1000);
  std::tm tm{};
  localtime_r(&t, &tm);
  char b[32];
  std::snprintf(b, sizeof b, "%02d:%02d:%02d.%03d", tm.tm_hour, tm.tm_min,
                tm.tm_sec, ms);
  return b;
}

std::mutex gDiagMu;
std::atomic<long long> gDiagLast[kDiagSlots];
std::atomic<unsigned> gDiagSupp[kDiagSlots];
} // namespace

extern "C" void diag_log(int id) {
  if (id < 0 || id >= static_cast<int>(kDiagSlots))
    return;
  long long nowMs = std::chrono::duration_cast<std::chrono::milliseconds>(
                        std::chrono::steady_clock::now().time_since_epoch())
                        .count();
  long long prev = gDiagLast[id].load(std::memory_order_relaxed);
  if (nowMs - prev < 250) { // rate limit: 1 line / 250 ms per function
    gDiagSupp[id].fetch_add(1, std::memory_order_relaxed);
    return;
  }
  gDiagLast[id].store(nowMs, std::memory_order_relaxed);
  unsigned s = gDiagSupp[id].exchange(0, std::memory_order_relaxed);
  char buf[160];
  std::snprintf(buf, sizeof buf, "[%s] %-12s hit (+%u merged) frozen=%d",
                diagStamp().c_str(), kDiag[id].label, s,
                gFrozen[0].load() ? 1 : 0);
  std::lock_guard<std::mutex> lk(gDiagMu);
  logLine(buf);
}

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
    {
      const char *cands[] = {"/sdcard/Download/noupdates_diag.txt",
                             "/sdcard/noupdates_diag.txt"};
      gLogPath.clear();
      for (const char *c : cands) {
        std::ofstream t(c, std::ios::app);
        if (t.good()) {
          gLogPath = c;
          break;
        }
      }
      if (gLogPath.empty()) {
        std::string d = filesDir();
        gLogPath = d.empty() ? "/dev/null" : d + "noupdates_diag.txt";
      }
      logLine("--- no_updates diag start (1.26.66) --- path=" + gLogPath);
    }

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
    log.info("{} hooks installed, {} failed verification, {} kept untouched "
             "by design (of {})",
             ok, bad, kept, static_cast<int>(kCount));
    for (size_t i = 0; i < kDiagSlots; ++i) {
      auto *addr = reinterpret_cast<void *>(base + kDiag[i].rva);
      if (std::memcmp(addr, kDiag[i].head, 16) != 0) {
        logLine(std::string("diag SKIP (bytes differ) ") + kDiag[i].label);
        continue;
      }
      mDiagHooks[i] = pl::memory::HookHandle(
          addr, reinterpret_cast<void *>(kTramps[i]),
          reinterpret_cast<void **>(&gDiagOrig[i]),
          pl::memory::HookPriority::Normal);
      logLine(std::string(mDiagHooks[i].installed() ? "diag hook OK   "
                                                     : "diag hook FAIL ") +
              kDiag[i].label);
    }
    logLine("freeze hooks: " + std::to_string(ok) + " ok, " +
            std::to_string(bad) + " failed, " + std::to_string(kept) + " kept");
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
    for (auto &h : mDiagHooks)
      h.reset();
    return true;
  }

  bool unload() { return true; }

private:
  ll::mod::NativeMod &mSelf;
  std::array<pl::memory::HookHandle, kCount> mHooks;
  std::array<pl::memory::HookHandle, kDiagSlots> mDiagHooks;
};

PL_REGISTER_MOD(NoUpdatesMod, NoUpdatesMod::instance())
