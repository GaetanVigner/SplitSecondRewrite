// Where a frame's time goes around the present, written to the log when --splitsecond_frame_trace is set (off by
// default): for the two functions that end in the swap (sub_887FD910, the engine's present through its device's
// table, and sub_888E8A28) and the swap's own call (sub_888EB588), every 5 s: calls, the median and largest time
// between two calls, and the median and largest time inside the call. A frame wait inside the present shows as time
// inside; one elsewhere in the loop shows as time between calls only. For the frame-rate option (--any360_frame_rate):
// the wait has to be found before it is wired.
#include <algorithm>
#include <chrono>
#include <cstdint>
#include <mutex>
#include <vector>

#include <rex/cvar.h>
#include <rex/logging.h>
#include <rex/ppc.h>

REXCVAR_DEFINE_BOOL(splitsecond_frame_trace, false, "Kernel",
                    "Log, every 5 s, the time between and inside the present's calls (finding the frame wait)");

namespace {

using Clock = std::chrono::steady_clock;

struct Site {
  const char* name;
  std::mutex mutex;
  Clock::time_point last{}, window{};
  std::vector<float> between, inside;  // ms
};

Site g_present{"present 887FD910"}, g_swap_caller{"swap caller 888E8A28"}, g_swap{"swap 888EB588"};

float Median(std::vector<float>& v) {
  if (v.empty()) return 0;
  std::nth_element(v.begin(), v.begin() + v.size() / 2, v.end());
  return v[v.size() / 2];
}

void Record(Site& site, Clock::time_point enter, Clock::time_point leave) {
  std::lock_guard lock(site.mutex);
  if (site.last != Clock::time_point{})
    site.between.push_back(std::chrono::duration<float, std::milli>(enter - site.last).count());
  site.inside.push_back(std::chrono::duration<float, std::milli>(leave - enter).count());
  site.last = enter;
  if (site.window == Clock::time_point{}) site.window = enter;
  if (leave - site.window < std::chrono::seconds(5)) return;
  const size_t calls = site.inside.size();
  const float between_max = site.between.empty() ? 0 : *std::max_element(site.between.begin(), site.between.end());
  const float inside_max = *std::max_element(site.inside.begin(), site.inside.end());
  const float between_median = Median(site.between), inside_median = Median(site.inside);
  REXLOG_INFO("Split/Second frame trace: {}: {} calls in 5 s; between calls median {:.2f} ms, most {:.2f} ms; inside "
              "median {:.2f} ms, most {:.2f} ms",
              site.name, calls, between_median, between_max, inside_median, inside_max);
  site.between.clear();
  site.inside.clear();
  site.window = leave;
}

template <void (*Original)(PPCContext&, uint8_t*)>
void Traced(Site& site, PPCContext& __restrict ctx, uint8_t* base) {
  if (!REXCVAR_GET(splitsecond_frame_trace)) return Original(ctx, base);
  const Clock::time_point enter = Clock::now();
  Original(ctx, base);
  Record(site, enter, Clock::now());
}

}  // namespace

extern "C" void __imp__sub_887FD910(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_887FD910(PPCContext& __restrict ctx, uint8_t* base) {
  Traced<__imp__sub_887FD910>(g_present, ctx, base);
}
extern "C" void __imp__sub_888E8A28(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_888E8A28(PPCContext& __restrict ctx, uint8_t* base) {
  Traced<__imp__sub_888E8A28>(g_swap_caller, ctx, base);
}
extern "C" void __imp__sub_888EB588(PPCContext& __restrict ctx, uint8_t* base);
extern "C" void sub_888EB588(PPCContext& __restrict ctx, uint8_t* base) {
  Traced<__imp__sub_888EB588>(g_swap, ctx, base);
}
