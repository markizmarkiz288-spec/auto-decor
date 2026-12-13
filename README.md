# Auto Deco (Geode 6 / GD 2.2091)

Rewrite of rayjazz's Auto Deco for Geometry Dash 2.2091 and Geode 6.0.0.

## Build

Locally (needs Geode CLI 4+ and the Geode SDK):

    geode sdk install   # once
    geode build

Or push this folder to GitHub: the workflow in `.github/workflows/build.yml`
builds Windows / macOS / Android / iOS and uploads a combined `.geode` as an artifact.

Put the resulting `rayjazz.auto-deco.geode` into `Geometry Dash/geode/mods`.
