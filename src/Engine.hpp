#pragma once
#include <array>
#include <cstddef>
#include <vector>
#include "ParameterIds.hpp"
namespace g3x {
class Engine {
public:
 void prepare(double sampleRate,int maxBlockSize,int channels);
 void reset() noexcept;
 void setParameters(const std::array<float,paramCount>& v) noexcept { params_=v; }
 void setTempo(double bpm) noexcept;
 void process(float* const* channels,int count,int samples) noexcept;
 int latencySamples() const noexcept { return 0; }
private:
 float read(int ch,double delay) const noexcept;
 std::array<float,paramCount> params_{};
 std::array<std::vector<float>,2> ring_;
 std::array<float,2> feedbackState_{};
 std::array<std::array<float,4>,2> apInput_{},apOutput_{};
 std::size_t cursor_{};
 int currentMode_{-1}, previousMode_{}, modeFadeRemaining_{}, modeFadeLength_{};
 double rate_{48000},bpm_{120},phase_{};
};
}
