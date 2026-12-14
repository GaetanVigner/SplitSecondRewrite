# Split/Second bench, Any360 0.1.728 (00e03d25), 2026-12-13

- Machine: Windows 11, NVIDIA GPU, game on cores 0-7 (`--any360_cpu_affinity=0xFF`), lane A of the machine lock.
- Build: `out\build\splitsecond.exe` on Any360 0.1.728, fresh-build check passed (Assert-FreshBuild).
- Route: `race_route.rec`, the recorded controller from boot through the menus into the first race (input replay).
- Settings: `--any360_gpu=true --any360_gpu_scale=2 --any360_sys_groups=all --any360_gpu_vblank_hz=1000`,
  `ANY360_PRESENT_MODE=immediate`: 2560x1344 render (2x the game's 1280x672), frame rate uncapped, minimized window.
- Launches: 12, 150 s each. 7 reached the race (runs 2, 5, 6, 7, 8, 9, 12, listed in `runs_race.txt`). The other 5
  stayed in the menus: uncapped, the menus run at a few hundred FPS and the time-based input replay falls out of step
  with them. Only race launches are counted.
- Figures: `python tools/frame_lows.py runs_race.txt .` (Any360), output in `frame_lows.txt`.

| | Race, 7 launches, 10 steady periods |
|---|---|
| Average FPS | 23.6 |
| Median FPS | 26.0 |
| 10% low | 18.2 FPS |
| 1% low | 11.1 FPS |
| CPU | 303% of one core (38% of the 8 allowed) |
| GPU | 80% busy |
| Private memory | 7.1 GB (max 7.4) |

Each launch also has one dip (1% low about 2 FPS, slowest frame 0.5-0.7 s): the race's start.
Known issue at this version: the 3D scenes are drawn with posterized colour (reported to Any360's gfx).
