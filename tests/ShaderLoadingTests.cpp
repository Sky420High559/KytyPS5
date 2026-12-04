#include "common/shaderLoading.h"

#include <atomic>
#include <iostream>
#include <thread>
#include <vector>

using namespace Common::ShaderLoading;

static void Check(bool condition, const char *message) {
  if (!condition)
    throw message;
}

int main() {
  try {
    Check(!Read().Visible(NowMs()), "No status before compilation");
    {
      Activity shader(false, 3, 0x1234);
      Check(Read().shaders_active == 1 && Read().latest_hash == 0x1234,
            "Active shader visible");
      {
        Activity pipeline(true);
        Check(Read().pipelines_active == 1 && Read().shaders_active == 1,
              "Nested work retained");
        pipeline.Complete();
      }
      Check(Read().pipelines_active == 0 && Read().pipelines_completed == 1,
            "Pipeline completed independently");
      shader.Complete();
    }
    Check(Read().shaders_active == 0 && Read().modules[3] == 1,
          "Successful shader counted");
    try {
      Activity failed(false, 2);
      throw 42;
    } catch (int) {
    }
    Check(Read().shaders_active == 0 && Read().modules[2] == 0,
          "Failed shader releases activity without success");
    const auto finished = Read();
    Check(finished.Visible(finished.last_activity_ms + 1499),
          "Completion remains briefly visible");
    Check(!finished.Visible(finished.last_activity_ms + 1500),
          "Completion status expires");
    {
      Warmup warmup(0);
      Check(Read().warming_up && Read().warmup_total == 0,
            "Cache parsing has no fabricated total");
      warmup.SetTotal(400);
      ModuleRestored();
      std::vector<std::thread> workers;
      for (int worker = 0; worker < 4; ++worker) {
        workers.emplace_back([&] {
          for (int job = 0; job < 100; ++job) {
            {
              Activity pipeline(true);
              pipeline.Complete();
            }
            warmup.JobCompleted();
            const auto snapshot = Read();
            if (snapshot.warmup_done > snapshot.warmup_total)
              std::terminate();
          }
        });
      }
      for (auto &worker : workers)
        worker.join();
      Check(Read().warmup_done == 400 && Read().pipelines_completed == 401,
            "Concurrent jobs counted exactly once");
      Check(Read().pipelines_active == 0 && Read().modules_restored == 1,
            "No stale activities after workers finish");
    }
    Check(!Read().warming_up, "Warmup scope clears status");
    std::cout << "PASS: shader status lifecycle, failure cleanup, visibility "
                 "and concurrent warmup\n";
    return 0;
  } catch (const char *message) {
    std::cerr << message << '\n';
    return 1;
  }
}
