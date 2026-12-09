// Multithreaded stress test for space-time-stack: many threads emit regions,
// kernels and allocations concurrently.
#include "../../profiling/space-time-stack/kp_space_time_stack.cpp"
#include <thread>
#include <vector>

namespace S = KokkosTools::SpaceTimeStack;

int main() {
  const int nthreads = 8, iters = 2000;
  S::kokkosp_init_library(0, 0, 0, nullptr);
  std::vector<std::thread> ts;
  for (int t = 0; t < nthreads; ++t)
    ts.emplace_back([=] {
      SpaceHandle h{};
      std::strcpy(h.name, "Host");
      for (int i = 0; i < iters; ++i) {
        S::kokkosp_push_profile_region("outer");
        std::uint64_t id;
        S::kokkosp_begin_parallel_for("kern", 0, &id);
        auto* p = reinterpret_cast<const void*>(
            std::uintptr_t(0x1000 + (t * iters + i) * 16));
        S::kokkosp_allocate_data(h, "buf", p, 64);
        S::kokkosp_deallocate_data(h, "buf", p, 64);
        S::kokkosp_end_parallel_for(id);
        S::kokkosp_pop_profile_region();
      }
    });
  for (auto& th : ts) th.join();
  S::kokkosp_finalize_library();
}
