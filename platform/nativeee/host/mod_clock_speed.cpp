// mod_clock_speed.cpp -- see mod_clock_speed.h. Off unless the loaded executable carries the function.
#include "mod_clock_speed.h"

#include <cstdio>

#include "ps2e_seam.h"
#include "te_services.h"

namespace te::mods {
namespace {
bool g_script_sets_clock_speed = false;
// lui v0,0x2e / addiu v0,v0,0x7340 / lw at,16(a0) / mtc1 at,f0 / lw v1,12(a0) / sll v1,v1,2 / addu v0,v0,v1 / swc1 f0,0(v0) / jr ra
constexpr uint32_t kFunction[kClockSpeedWords] = {0x3C02002Eu, 0x24427340u, 0x8C810010u, 0x44810000u, 0x8C83000Cu,
                                                  0x00031880u, 0x00431020u, 0xE4400000u, 0x03E00008u};
}  // namespace

bool DetectClockSpeedFunction(const std::vector<uint32_t>& words) {
    bool same = words.size() == kClockSpeedWords;
    for (uint32_t i = 0; same && i < kClockSpeedWords; ++i) same = words[i] == kFunction[i];
    g_script_sets_clock_speed = same;
    if (same) std::fprintf(stderr, "[twinsanityevolved] mods: the executable's clock speed function (0x%08X) is supported: script command 137 sets a game clock's speed\n", kClockSpeedFunction);
    return same;
}
}  // namespace te::mods

// Platform::System::ScriptSetsClockSpeed (include/platform/system.h): asked when script command 137 runs
extern "C" ps2e_s32 ps2e_system_script_sets_clock_speed(void) {
    if (!te::mods::g_script_sets_clock_speed) return 0;
    static unsigned runs = 0;
    if (++runs <= 200)
        std::fprintf(stderr, "[twinsanityevolved] mods: a script sets a clock's speed @ boundary %llu (%u so far)\n",
                     (unsigned long long)te::Services::Get().clock().BoundaryCount(), runs);
    return 1;
}
