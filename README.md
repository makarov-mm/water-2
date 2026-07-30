# Realtime Water

[![GitHub Sponsors](https://img.shields.io/github/sponsors/makarov-mm?style=flat&logo=github)](https://github.com/sponsors/makarov-mm)
[![License](https://img.shields.io/badge/license-MIT-blue)](LICENSE)
[![C++26](https://img.shields.io/badge/dialect-C%2B%2B26-blue)](https://en.cppreference.com/w/cpp/26)
![OpenGL](https://img.shields.io/badge/OpenGL-5586A4?logo=opengl&logoColor=white)
![Windows](https://img.shields.io/badge/Windows-0078D6?logo=windows&logoColor=white)
[![LinkedIn](https://img.shields.io/badge/LinkedIn-0A66C2?logo=linkedin&logoColor=white)](https://www.linkedin.com/in/makarov-mm/)
[![Threads](https://img.shields.io/badge/Threads-000000?logo=threads&logoColor=white)](https://www.threads.net/@m.m.makarov)
[![Instagram](https://img.shields.io/badge/Instagram-E4405F?logo=instagram&logoColor=white)](https://www.instagram.com/m.m.makarov/)

Interactive water on a checkerboard table, rendered with native OpenGL 4.5.
The surface rests still until you touch it: press and drag the left mouse
button to dip the surface and send out waves. They propagate, reflect off the
table edges, interfere and slowly fade.

## Screenshot

![Screenshot](screenshot1.png)

Everything runs in compute and fragment shaders. There is no CPU side physics
and no external asset. The table, the water shading and the waves are all
procedural.

## How it works

The frame is a small pipeline.

1. Wave step (compute). The classic 2D wave equation with damping on a 512
   grid. The state is a ping pong pair of RG32F textures holding the current
   and previous height, which is all the leapfrog integration needs. Clamped
   sampling at the borders acts as a reflective wall. Mouse input splats a
   Gaussian dip into the current height, and displacing the surface without
   touching the previous height is what gives a drop its outward ring.

2. Table pass. A checkerboard quad on the ground plane is rendered with a
   perspective camera into the HDR target, then snapshotted so the water can
   refract it.

3. Water mesh pass. A grid mesh spanning the table is displaced by the wave
   height in the vertex shader. The fragment shader builds normals from the
   height gradient, refracts the table snapshot in screen space with depth
   absorption (crests tint the board, troughs clear it), blends a dark sky
   gradient by Fresnel and adds a GGX highlight. A very subtle ambient ripple
   keeps the highlight alive on still water.

4. Bloom and composite. A mild bloom on the brightest highlights, ACES
   tonemap, gamma.

### Obstacles

Solid boxes can be placed on the table. An R32F mask marks solid cells, and
the wave step treats them as a Neumann boundary: a solid cell never updates,
and a fluid cell whose neighbor is solid substitutes its own height for that
neighbor, which zeroes the gradient across the face. Waves therefore reflect
off obstacles and diffract around their edges instead of being absorbed. The
default scene is a double slit wall across the middle of the table. Drop a
splash on the near side and the two arcs emerging from the slits interfere on
the far side, the classic ripple tank experiment. The boxes are drawn as real
geometry before the table snapshot, so the water refracts them, and the water
mesh is clipped against the same mask so the surface never pokes through a
box.

## Build

This is a self contained Visual Studio 2026 solution. There are no external
dependencies, no package manager and nothing to download. The window and the
GL 4.5 core context are created with Win32 and WGL, and the modern GL entry
points are resolved by a small loader in `external`.

1. Open `RealtimeWater.sln` in Visual Studio 2026.
2. Pick the `Release` or `Debug` configuration, platform `x64`.
3. Build and run with F5.

Requirements: the v145 toolset (Visual Studio 2026) and the Windows 10 SDK,
both part of the Desktop development with C++ workload. The code targets C++26
and is compiled with /std:c++latest, since MSVC does not offer a dedicated
/std:c++26 switch yet. A GPU and driver that expose OpenGL 4.5 are needed at
runtime.

The app links only `opengl32.lib`, `gdi32.lib` and `user32.lib`. The build uses
the Console subsystem on purpose, so shader compile logs and the loader report
show up in a console window next to the render window.

Shaders are loaded at runtime from the `shaders` folder. Running from Visual
Studio works because the debugger working directory is the project folder. A
post build step also copies `shaders` next to the executable so the built
binary runs standalone from its output directory.

## Controls

- Left mouse press: dip the surface, making a ring.
- Left mouse drag: pull a wake across the water. Speed matters.
- Escape: quit.

## Tuning

- Wave speed and decay: kWaveCoeff and kDamping in
  `src/sim/WaveSimulation.hpp`. The stability limit for the coefficient is
  0.5. Higher damping values (closer to 1) keep waves alive longer.
- Touch strength and radius: the addDrop calls in `src/Application.cpp`.
- Water depth look: the absorption vector and thickness mapping in
  `shaders/render/water_mesh.frag`.
- Ambient micro ripple: rippleStrength in the same file, zero for glass.
- Wave relief height: kHeightScale in `src/Application.hpp`, rest level
  kBaseHeight next to it.
- Camera: the constants at the top of `src/Application.cpp`.
- Grid resolution: kGridSize in `src/Application.hpp`.
- Obstacle layout: createObstacles in `src/Application.cpp`. Boxes are given
  in world coordinates and stamped into the simulation mask at startup. Keep
  features at least 6 to 8 cells wide on the 512 grid, thinner walls start to
  show staircase artifacts on the reflected front.

## Notes and possible next steps

- The camera is fixed. Orbit controls would be a small addition in
  Application.cpp, the matrices are already there.
- Mouse input is unprojected onto the water rest plane, so the waves start
  exactly under the cursor.
- The GGX highlight can alias on busy wave fields. A filtered normal
  distribution such as Toksvig or LEAN mapping would keep it clean in motion.
- Reflection is a cheap gradient. Screen space reflections or an environment
  probe would deepen the surface.

## Layout

```
src/gl        OpenGL object wrappers (shader, compute, texture, framebuffer)
src/math      Vec3 and Mat4 camera math
src/sim       WaveSimulation, the wave equation solver
src/render    TableRenderer, WaterMesh and BloomPass
src/platform  Win32Window, the window and WGL context
external      the minimal GL 4.5 loader that replaces glad
shaders/compute  the wave and splat passes
shaders/render   the table, water and post chain
```

## License

MIT License

Copyright (c) 2026 Mykhailo Makarov

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.

## Support

If you found this project interesting or useful, you can support my work:

[![GitHub Sponsors](https://img.shields.io/github/sponsors/makarov-mm?style=flat&logo=github)](https://github.com/sponsors/makarov-mm)
