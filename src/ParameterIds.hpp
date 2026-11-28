#pragma once
#include <array>
#include <cstddef>
namespace g3x {
enum ParamIndex : std::size_t {
  mode = 0,
  rateHz = 1,
  sync = 2,
  division = 3,
  depth = 4,
  feedback = 5,
  width = 6,
  mix = 7,
  outputDb = 8,
  bypass = 9,
  paramCount = 10
};
inline constexpr std::array<const char*, paramCount> paramIds{"mode", "rateHz", "sync", "division", "depth", "feedback", "width", "mix", "outputDb", "bypass"};
}
