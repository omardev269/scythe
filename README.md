# scythe

The runtime calls `start_game`, `update_game`, and `end_game` directly.
`update_game` returns false to end the game. The minimal implementation is
currently in `runtime\src\game.cpp` and checks the window for close requests.
Game code can access the runtime window, graphics device, and frame delta through
`common\runtime\exposition.h`.
The demo lights a stationary cube with an orbiting point light, represented by
a smaller unlit cube. HLSL++ transforms the small cube's vertices before they
are uploaded to the scene.

## Free-fly camera

The demo uses `scythe::FreeflyCamera`: move with WASD, move vertically with
Space/Left Shift, and look around with the mouse. Escape toggles mouse capture.
The camera and its vendored HLSL++ dependency come from the historical
`3f6117a` ("fix major shading issue") commit. The HLSL++ license is in
`outsider\hlsl++\LICENSE`.

## Dear ImGui

Dear ImGui is enabled by default through `SC_ALLOW_IMGUI` in
`common\graphics\graphicsCore.h`. Build the Windows engine projects normally,
for example:

```powershell
msbuild .\scythe.slnx /p:Configuration=Debug /p:Platform=x64
```

The Windows projects compile the vendored ImGui core and SDL3/DX11 backends.
The DX11 backend requires feature level 10.0 or higher and the Direct3D shader
compiler runtime.
The sources are in `outsider\imgui` and appear in the graphics shared project's
`ImGui` filter, with the DX11 and SDL3 backends in `win32` and `SDL3` subfilters.

The demo displays a camera/FPS overlay. Press Escape to release the mouse for
UI interaction, and press it again to return to mouse-look. The overlay can
also open the Dear ImGui demo window. Game code may use
ImGui between the graphics device's `BeginFrame` and `EndFrame`; SDL events and
backend initialization, rendering, and teardown are handled by the engine.
The ImGui snapshot is from Falx commit `f4e17c9f0dadfb94bbde3c53ab5b732e4c1e1938`;
its license is in `outsider\imgui\LICENSE.txt`.
