#ifndef SCENE_FACTORY_H
#define SCENE_FACTORY_H

#include "ColorsAndMatrix.h"

#include "Palette.h"
#include "PaletteResolver.h"
#include "Sticks.h"
#include "Rectangle.h"
#include "RectangleGroup.h"
#include "RainDrops.h"
#include "Arrows.h"
#include "FlashingSign.h"
#include "MovingSign.h"
#include "SquareDrops.h"
#include "RandomYMNK.h"
#include "BigYMNK.h"
#include "BigVu.h"
#include "AutoVu.h"
#include "Kaomojis.h"
#include "Osc.h"
#include "PixNoise.h"
#include "Turnstile.h"
#include "Vortex.h"
#include "StarTour.h"
#include "Circles.h"
#include "Gfx.h"
#include "Intro.h"
#include "Explode.h"
#include "Plasma.h"
#include "Lasers.h"
#include "Spiral.h"

static inline Palette* bluePalette(byte size = 8) {
  return new Palette(size, 0, 0, 7);
}

static inline Palette* redPalette(byte size = 8) {
  return new Palette(size, 7, 0, 0);
}

// Creates the scene of a MIDI program, or nullptr when the program has no scene of its own.
static inline Scene* createProgramScene(byte program, PaletteResolver& palette) {
  switch (program) {

    case 0:
      return new SquareDrops(palette.resolve(new RainbowPalette()), SquareDrops::randomOnce);

    //Brighter Beat
    case 2:
      return new BigVu(palette.resolve(new VuPalette()), 60, 4, BigVu::vertical);

    case 4:
      return new Spiral();

    //Say : Brighter
    case 5:
      return new FlashingSign(palette.resolve(new Palette(COLOR(0, 0, 7), COLOR(0, 7, 7), COLOR(7, 7, 7))), FlashingSign::brighter, 3);

    //End Brighter // Expect the Unexpected
    case 6:
      return new SquareDrops(palette.resolve(bluePalette()), SquareDrops::randDrops);

    //Plasma
    case 7:
      return new Plasma();

    //Lasers
    case 8:
      return new Lasers();

    case 9:
      return new Gfx(palette.resolve(new Palette(COLOR(7, 4, 0))), GfxEnum::gfx_smiley, Gfx::EGfxMode::gfxMode_normal, Gfx::EYmove::noMove, false, true);

    //Expect the Unexpected, + drums
    case 10:
      return new RandomYMNK(palette.resolve(new RainbowPalette()));

    //Pers intro
    case 15:
      return new Sticks(palette.resolve(redPalette()));  //Weird but okay!

    //Pers Kick
    case 16:
      return new BigVu(palette.resolve(new Palette(COLOR(7, 0, 0))), 36, 1, BigVu::Mode::horizontal, true);

    //Pers Drop
    case 17:
      return new RectangleGroup(palette.resolve(bluePalette(4)));

    //Pers End
    case 18:
      return new Kaomojis(palette.resolve(new RainbowPalette()));

    case 19:
      return new PixNoise();

    case 20:
      return new SquareDrops(palette.resolve(new Palette(7, 7, 0, 7)), SquareDrops::wash);

    //Hopes
    //intro
    case 22:
      return new RainDrops(palette.resolve(bluePalette()));

    //toms
    case 23:
      return new BigVu(palette.resolve(new Palette(COLOR(0, 0, 7))), 48, 4, BigVu::Mode::vertical, true);

    //Water
    case 24:
      return new Osc(palette.resolve(new Palette(COLOR(0, 7, 7))));

    case 25:
      return new Turnstile();

    case 26:
      return new Osc(palette.resolve(new Palette(COLOR(0, 0, 7), COLOR(0, 7, 7), COLOR(7, 7, 7))));

    //Animaux intro
    case 27:
      return new SquareDrops(palette.resolve(redPalette()), SquareDrops::trail);

    //Animaux kick
    case 28:
      return new Arrows();

    //Animaux end
    case 29:
      return new BigYMNK(palette.resolve(new RainbowPalette()));

    //FANTASY
    case 30:
      return new MovingSign(palette.resolve(new Palette(COLOR(0, 0, 7))), MovingSign::fantasy);

    case 31:
      return new MovingSign(palette.resolve(new RainbowPalette()), MovingSign::fantasy);

    case 32:
      return new MovingSign(palette.resolve(new RainbowPalette()), MovingSign::fantasy, true, true);

    // BiBimBap
    case 35:
      return new BigVu(palette.resolve(new Palette(COLOR(0, 7, 0))), 36, 2, BigVu::Mode::horizontal, true);

    case 36:
      return new Vortex();

    //Raindrops Rainbow
    case 40:
      return new RainDrops(palette.resolve(new RainbowPalette()));

    //Tir3d of Technology
    case 42:
      return new StarTour();

    //Friendship & Bravery
    case 43:
      return new AutoVu(palette.resolve(new Palette(COLOR(0, 0, 7))));

    case 44:
      return new Circles(palette.resolve(bluePalette()));

    case 45:
      return new AutoVu(palette.resolve(new VuPalette2()));

    case 46:
      return new FlashingSign(palette.resolve(new Palette(COLOR(7, 7, 7))), FlashingSign::friendship, 1);

    case 47:
      return new FlashingSign(palette.resolve(new RainbowPalette()), FlashingSign::friendship, 1);

    //test hearth
    case 50:
      return new Gfx(palette.resolve(new Palette(COLOR(7, 0, 0))), GfxEnum::gfx_hearth);

    case 51:
      return new Gfx(palette.resolve(new RainbowPalette()), GfxEnum::gfx_hearth, Gfx::EGfxMode::gfxMode_plainWithContour, Gfx::EYmove::noMove, true);

    case 52:
      return new Intro();

    //Fill outside
    case 53:
      return new BigYMNK(palette.resolve(new RainbowPalette()), true);

    case 54:
      return new FlashingSign(palette.resolve(new Palette(COLOR(7, 7, 7))), FlashingSign::version, 0);

    case 59:
      return new Explode();

    case 64:
      return new BigVu(palette.resolve(new VuPalette()), 36, 4, BigVu::vertical);

    case 65:
      return new Sticks(palette.resolve(new RainbowPalette()), 2, 3, 1);

    //L'amour
    case 67:
      return new SquareDrops(palette.resolve(new RainbowPalette()), SquareDrops::wash);

    case 68:
      return new Gfx(palette.resolve(new RainbowPalette()), GfxEnum::gfx_star, Gfx::EGfxMode::gfxMode_normal, Gfx::EYmove::bipolar, true, true);

    case 70:
      return new Gfx(palette.resolve(new Palette(COLOR(7, 0, 0))), GfxEnum::gfx_tear, Gfx::EGfxMode::gfxMode_plain, Gfx::EYmove::diagonalFall);

    case 71:
      return new Gfx(palette.resolve(new Palette(COLOR(7, 0, 0))), GfxEnum::gfx_tear, Gfx::EGfxMode::gfxMode_plain, Gfx::EYmove::falling);

    case 80:
      return new MovingSign(palette.resolve(new Palette(COLOR(0, 0, 7))), MovingSign::delaurentis, false, false, false);

    case 81:
      return new BigYMNK(palette.resolve(new RainbowPalette()));

    case 82:
      return new MovingSign(palette.resolve(new Palette(7, 0, 7, 7)), MovingSign::douran, false, false, false);

    case 83:
      return new FlashingSign(palette.resolve(new Palette(COLOR(0, 0, 7), COLOR(0, 7, 7), COLOR(7, 7, 7))), FlashingSign::deadChic, 3);

    case 84:
      return new FlashingSign(palette.resolve(new Palette(COLOR(7, 0, 0))), FlashingSign::vss, 1, true);

    case 85:
      return new MovingSign(palette.resolve(new Palette(COLOR(0, 7, 0))), MovingSign::bv3, false, false, false);

    case 86:
      return new FlashingSign(palette.resolve(new Palette(COLOR(0, 0, 4), COLOR(0, 0, 7), COLOR(0, 4, 7))), FlashingSign::elvett, 3);

    case 87:
      return new MovingSign(palette.resolve(new Palette(COLOR(0, 0, 7))), MovingSign::nouvelleVague, false, false, false);

    case 88:
      return new MovingSign(palette.resolve(new Palette(COLOR(7, 0, 0))), MovingSign::prettyInside, false, false, false);

    case 89:
      return new FlashingSign(palette.resolve(new RainbowPalette()), FlashingSign::sonia, 2, true);

    case 90:
      return new FlashingSign(palette.resolve(new Palette(COLOR(0, 7, 0))), FlashingSign::ilEstVilaine, 1, true);

    default:
      return nullptr;
  }
}

// Creates the scene of a MIDI program, falling back to the default scene.
// When a palette override is given, it replaces the default palette of the scene (and is deleted if the scene has none).
static inline Scene* createScene(byte program, Palette* paletteOverride = nullptr) {
  PaletteResolver palette(paletteOverride);

  Scene* scene = createProgramScene(program, palette);
  if (scene == nullptr) {
    scene = new SquareDrops(palette.resolve(new RainbowPalette()), SquareDrops::randomOnce);
  }
  return scene;
}

static inline bool isProgramDefined(byte program) {
  PaletteResolver palette(nullptr);

  Scene* scene = createProgramScene(program, palette);
  delete scene;
  return scene != nullptr;
}

#endif  //SCENE_FACTORY_H
