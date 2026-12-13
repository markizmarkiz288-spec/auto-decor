# Auto Deco

Finished the layout but not sure how to decorate the level?

**Auto Deco** adds an **Auto Deco** button to the editor pause menu. Pick a theme -
Hell, Futuristic, Neon, Heaven, Void, Retro, Toxic or Sunset - and the mod writes in the
background colours, a repeating background pulse, a screen shake where it fits, and a swaying
move trigger for whatever decoration you had selected.

Every effect is a normal Geometry Dash trigger, so it saves with the level and works for
anyone who plays it, with or without the mod.

- Eight themes, all defined in `src/Themes.hpp` so they are easy to tweak or extend
- Settings for colour fade-in, pulse density, shake and drift distance
- Triggers are created with undo enabled, so `Ctrl+Z` works
