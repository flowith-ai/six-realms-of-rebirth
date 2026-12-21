# Native film renderer

This is the Objective-C++ and Metal source for **Six Realms of Rebirth**. Use the [film kit](../README.md) to customize the finished film. Rebuilding the 3D scene requires your own prepared assets.

## Build

On macOS with Xcode Command Line Tools, run these commands from the repository root.

```sh
cd engine
bash build.sh
```

This builds `.build/flight`. The host assembles and compiles the Metal shaders at runtime. It uses Metal hardware, Core Text, Songti SC and Baskerville.

## Follow one frame

1. [The camera](../camera/path.h) and [the descent](../camera/descent.h) define the looping flight and the dive over Mount Meru.
2. [realms.h](realms.h) populates the route. [meru.h](meru.h) shapes the falls, [rahu.h](rahu.h) sculpts Rahu, and [keeper.h](keeper.h) opens the wheel.
3. [flight.mm](flight.mm) drives the depth, reflection and color passes. [rain.metal](rain.metal) combines [water](lake.metal), [lighting](studio.metal), [surface detail](craft.metal) and the [animated inscriptions](titles.metal).

## Supply your own assets

Run from `engine/`. The native loaders expect **trusted, preprocessed binary files** in `assets/`. The asset pack and its conversion tools are excluded. Renaming ordinary model files will not work.

- **Relief:** `wheel.jpg` and `stele.bin` with two uint32 dimensions (1300 × 1570) followed by float32 XYZ points.
- **Geometry:** [world.h](world.h) reads repeated meshes and prototypes from `*.bin`. [dressing.h](dressing.h) reads `face.geo`, `fish.geo`, `skull.geo`, named `*.piece` meshes, a text `bindings` table of mesh names and layer offsets, and optional `*.shadow` weights.
- **Textures:** [layers.h](layers.h) reads headerless arrays. Supply RGBA8 `surfaces.raw` (1024² × 20), `hide.raw` (1024² × 3) and `pbr.raw` (768² per layer), RGBA16F `env.raw` (2048 × 1024 × 3), RG8 `embers.raw` (512 × 320 × 320) and R8 `clouds.raw` (256 × 128 × 96).

With compatible assets, `FILM_LANG=zh` or `FILM_LANG=en` selects the title atlas. The host takes width, height, first frame and exclusive end frame. It writes raw RGBA8 pixels to standard output. The original pass used 3072 × 1287, frames 0 through 1799 at 30 fps. Downsampling, encoding and audio were separate steps. See [credits](../CREDITS.md) for media rights.
