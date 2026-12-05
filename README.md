# Custom Combo Mapper – UEVR plugin

VR controllers have fewer buttons than a gamepad – there is no D-pad, for example. This plugin for [UEVR](https://github.com/praydog/UEVR) lets two controller buttons pressed together trigger another gamepad button, keyboard key or mouse button.

<img src="images/menu.png" width="480" alt="The Custom Combo Mapper page in the UEVR menu">

- Combos for every gamepad button (D-pad, Back, Menu, A/B/X/Y, LB/RB, LT/RT, L3/R3)
- Combos for keyboard keys and mouse buttons
- Ready-made example: left grip + right stick = D-pad
- On/off switch and reset; settings are saved per game

## Install

1. Download `UEVR-Custom-Combo-Mapper-<version>.zip` from the [latest release](https://github.com/eiseneuter/uevr-custom-combo-mapper/releases/latest).
2. Extract it into the UEVR profile folder of the game, `%APPDATA%\UnrealVRMod\<GameExe>`. The zip contains `plugins\UEVRCustomComboMapperPlugin.dll` and `scripts\custom_combo_mapper.lua` + `scripts\custom_combo_config.cfg`.
3. Start the game and inject UEVR. In the UEVR menu, turn on *Show Advanced Options*, open *LuaLoader → Script UI* and tick *Enable* on the Custom Combo Mapper page. The plugin is off by default.

The DLL does the work; the Lua script only draws the settings page. Settings live in `scripts\custom_combo_config.cfg` of the profile.

## Building

Requirements: Visual Studio 2022 or newer with the C++ workload, CMake 3.20+. From a *x64 Native Tools* prompt:

```
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

The result is `build\UEVRCustomComboMapperPlugin.dll`. The UEVR plugin headers are bundled in `external/uevr`; set `-DUEVR_SDK_DIR=<path>` to use another copy.

## More plugins

[Input Mapper](https://github.com/eiseneuter/uevr-input-mapper) · [UEVR Option Switcher](https://github.com/eiseneuter/uevr-option-switcher) · [VR Crosshair](https://github.com/eiseneuter/uevr-vr-crosshair)

## Credits

UEVR and its plugin headers (`external/uevr`, MIT) by [praydog](https://github.com/praydog/UEVR). This plugin is not affiliated with UEVR. More: [eisenvibe.vercel.app](https://eisenvibe.vercel.app/#uevr-plugins) · [youtube.com/@VR.Injektor](https://www.youtube.com/@VR.Injektor)

## License

[MIT](LICENSE) © 2026 Eisen
