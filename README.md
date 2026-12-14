# Menu Music Volume

A [Geode](https://geode-sdk.org) mod for Geometry Dash by **Gangstaboy12** that gives the menus their own music volume, separate from your in-level music.

![Menu Music Volume logo](logo.png)

## Features

- A dedicated **Menu Music Volume** slider, from 0 (silent) to 1 (full)
- Applies on the main menu and the other menu screens, such as the garage and level search
- Levels and the level editor always use your normal music volume
- Changes apply live while you move the slider

## Installation

1. Install [Geode](https://geode-sdk.org) for Geometry Dash.
2. Download the `.geode` file for your platform.
3. Put it in the `geode/mods` folder inside your Geometry Dash folder.
   On Steam this is usually `C:\Program Files (x86)\Steam\steamapps\common\Geometry Dash\geode\mods`.
4. Fully close and reopen the game.

## Usage

1. On the main menu, click the **Geode** button.
2. Open **Mods** and select **Menu Music Volume**.
3. Open the mod's **settings** and move the slider.

The default is 0.5 (half volume).

To change your normal level volume, adjust it from the pause menu inside a level. The mod picks up the change and uses it for every level after.

## Notes

- The game's own music slider has no effect on menu screens while this mod is on, because the menu volume takes over there. Use the pause menu inside a level to change your normal volume.
- The music may stay at the menu volume for a moment during the screen fade into a level.

## Compatibility

- Geometry Dash 2.2081
- Geode 5.10.1

## Building from source

The easiest way is the GitHub Actions workflow, which builds the `.geode` files for you. To build locally instead:

1. Install the [Geode SDK and CLI](https://docs.geode-sdk.org/getting-started/).
2. Set the `GEODE_SDK` environment variable to your SDK folder.
3. In this folder, run:

```
geode build
```

The finished `.geode` file ends up in the `build` folder.

## Credits

Made by Gangstaboy12.
