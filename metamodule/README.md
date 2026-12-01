# Stellar for MetaModule

Separate build of the same source (`../src`) as a 4ms MetaModule plugin.
The VCV Rack build (`Makefile`, `.github/workflows/build.yml`) is unchanged.

## Build in CI
Push to GitHub: `.github/workflows/metamodule.yml` builds it and uploads
`Stellar-vX.Y.Z.mmplugin` as an artifact (tag a `v*` release to attach it to the
release). Put the `.mmplugin` in a `metamodule-plugins` folder on the MetaModule's
SD card or USB drive.

## Build locally
Needs cmake >= 3.22, ninja, and `arm-none-eabi-gcc` 12.2/12.3/15.3.

    git clone --recursive https://github.com/4ms/metamodule-plugin-sdk ../metamodule-plugin-sdk
    cmake -S metamodule -B build -G Ninja \
      -DMETAMODULE_SDK_DIR=$(pwd)/../metamodule-plugin-sdk \
      -DINSTALL_DIR=$(pwd)/metamodule-plugins
    cmake --build build

## What differs from the Rack version
Only widgets (see `mm_widgets.hpp`); the module/DSP code is shared. MetaModule draws
knobs/buttons/lights itself, so the custom NanoVG widgets are swapped for ones built
the same way as skyline-mm (proven on hardware): jacks are `app::SvgPort` using a
bundled SVG (`svg/StellarJack.svg`, pre-rendered at device pixel size (mm x 1.868) to `assets/StellarJack.png`),
buttons are `VCVButton` with a separate light, knobs are `SvgKnob` with bundled art (original size, dark body).

Cosmetic differences on device: the oscillator-select buttons are round buttons with a
light (yellow = Voice 1, red = Voice 2) instead of squares that fill brass/maroon, and
the knobs are bundled art at the original size. The panel PNG in `assets/` is rendered from
`res/Stellar.svg` at 240px height (re-render if you change the panel).
