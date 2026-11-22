# Menu Music Volume

A Geometry Dash (Geode) mod that adds a slider for the main menu music volume.

## Build it

1. Install the Geode SDK and CLI: https://docs.geode-sdk.org/getting-started/
2. Set the `GEODE_SDK` environment variable to your SDK folder.
3. In this folder, run:

```
geode build
```

4. The finished `.geode` file ends up in the `build` folder. Drop it into your
   Geometry Dash `geode/mods` folder (or run `geode package install <file>`).
5. In game: Geode button > Menu Music Volume > settings, then move the slider.

## Before you share it

Change `yourname` in `mod.json` (both `id` and `developer`) to your own name.

## Notes

- The volume is applied when the main menu loads and live while you drag the slider.
- This changes the game's background music volume while you're in the menu. If you
  notice other music sounding quieter afterwards, tell me and I'll add a
  restore-on-exit step.
