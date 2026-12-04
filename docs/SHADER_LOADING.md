# Shader loading status

This feature reports real compilation activity while a game is loading. It does
not preload unknown shaders or fix a game's compatibility issues.

When compilation or GPU pipeline creation is active, a small noninteractive panel
appears in the top-left of the game window. It shows:

- Completed shader modules, broken down into VS, PS, CS, GS, LS, HS and TES.
- Active shader and driver pipeline jobs, completed pipelines and elapsed busy time.
- The latest shader hash observed, which may differ from another concurrent job.
- Restored cache modules and completed/total warm-up pipelines when the cache job
  count is known. Fresh compilation has no percentage because the game's eventual
  shader count is unknown.

The game window title also reports shader activity. Its SDL-thread update does not
need a new guest frame, so there is a fallback status when game presentation is
stalled. The panel requests timed overlay refreshes while activity is visible and
fades out by disappearing 1.5 seconds after the last tracked job. It cannot promise
to animate if the graphics driver or host presentation itself is blocked.

Compiler and presentation threads share only a small status mutex; status sampling
does not take the renderer's pipeline/cache locks. Only successfully completed jobs
increase completion counts. Failed/abandoned job scopes release their active count.
This feature does not enable shader-store warm-up or change compilation settings.

Regression tests cover nested jobs, abandoned work, visibility expiry, restored
cache modules and concurrent warm-up updates. Run on a C++20 toolchain:

```sh
g++ -std=c++20 -Wall -Wextra -Werror -pthread -Isrc tests/ShaderLoadingTests.cpp -o shader-loading-tests
./shader-loading-tests
```

Visual validation on a real loading game is still required before treating this
as a finished release feature. A busy indicator is not proof of eventual gameplay;
a loader can complete and still hit a separate emulation or graphics error.
