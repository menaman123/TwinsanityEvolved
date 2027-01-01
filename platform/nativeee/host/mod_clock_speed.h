#pragma once
// mod_clock_speed.h -- the one code change of the mod AnTime Agony: its executable carries a function of its own at 0x002D6B8C
// (FUN_002d6b8c: G_ClockSpeedScales[command->sense] = command->weight) and points script command 137's Execute at it. The port runs
// its own code, so the runner looks for exactly those words in the executable it loads and the game's command does the same then.
#include <cstdint>
#include <vector>

namespace te::mods {
constexpr uint32_t kClockSpeedFunction = 0x002D6B8Cu;
constexpr uint32_t kClockSpeedWords = 9;
// The words at kClockSpeedFunction of the executable the disc boots; true when they are the mod's function
bool DetectClockSpeedFunction(const std::vector<uint32_t>& words);
}  // namespace te::mods
