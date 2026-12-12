#include "SceneLoader.h"

#include "ColorsAndMatrix.h"
#include "Palette.h"

#include "scene/Arrows.h"
#include "scene/AutoVu.h"
#include "scene/BigVu.h"
#include "scene/BigYMNK.h"
#include "scene/Circles.h"
#include "scene/Explode.h"
#include "scene/FlashingSign.h"
#include "scene/Gfx.h"
#include "scene/Intro.h"
#include "scene/Kaomojis.h"
#include "scene/Lasers.h"
#include "scene/MovingSign.h"
#include "scene/Osc.h"
#include "scene/PixNoise.h"
#include "scene/Plasma.h"
#include "scene/RainDrops.h"
#include "scene/RandomYMNK.h"
#include "scene/RectangleGroup.h"
#include "scene/Spiral.h"
#include "scene/SquareDrops.h"
#include "scene/StarTour.h"
#include "scene/Sticks.h"
#include "scene/Turnstile.h"
#include "scene/Vortex.h"

namespace {

Palette* bluePalette(byte size = 8) {
  return new Palette(size, 0, 0, 7);
}

Palette* redPalette(byte size = 8) {
  return new Palette(size, 7, 0, 0);
}

}  // namespace

bool isMappedScene(byte sceneNumber) {
  switch (sceneNumber) {
    case 2:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
    case 30:
    case 31:
    case 32:
    case 35:
    case 36:
    case 40:
    case 42:
    case 43:
    case 44:
    case 45:
    case 46:
    case 47:
    case 50:
    case 51:
    case 52:
    case 53:
    case 54:
    case 59:
    case 64:
    case 65:
    case 67:
    case 68:
    case 70:
    case 71:
    case 80:
    case 81:
    case 82:
    case 83:
    case 84:
    case 85:
    case 86:
    case 87:
    case 88:
    case 89:
    case 90:
      return true;
    default:
      return false;
  }
}

Scene* loadScene(byte sceneNumber) {
  switch (sceneNumber) {

    case 2:
      return new BigVu(new VuPalette(), 60, 4, BigVu::vertical);

    case 4:
      return new Spiral();

    case 5:
      return new FlashingSign(new Palette(COLOR(0, 0, 7), COLOR(0, 7, 7), COLOR(7, 7, 7)),
                              FlashingSign::brighter, 3);

    case 6:
      return new SquareDrops(bluePalette(), SquareDrops::randDrops);

    case 7:
      return new Plasma();

    case 8:
      return new Lasers();

    case 9:
      return new Gfx(new Palette(COLOR(7, 4, 0)), GfxEnum::gfx_smiley, Gfx::EGfxMode::gfxMode_normal,
                     Gfx::EYmove::noMove, false, true);

    case 10:
      return new RandomYMNK(new RainbowPalette());

    case 15:
      return new Sticks(redPalette());

    case 16:
      return new BigVu(new Palette(COLOR(7, 0, 0)), 36, 1, BigVu::Mode::horizontal, true);

    case 17:
      return new RectangleGroup(bluePalette(4));

    case 18:
      return new Kaomojis(new RainbowPalette());

    case 19:
      return new PixNoise();

    case 20:
      return new SquareDrops(new Palette(7, 7, 0, 7), SquareDrops::wash);

    case 22:
      return new RainDrops(bluePalette());

    case 23:
      return new BigVu(new Palette(COLOR(0, 0, 7)), 48, 4, BigVu::Mode::vertical, true);

    case 24:
      return new Osc(new Palette(COLOR(0, 7, 7)));

    case 25:
      return new Turnstile();

    case 26:
      return new Osc(new Palette(COLOR(0, 0, 7), COLOR(0, 7, 7), COLOR(7, 7, 7)));

    case 27:
      return new SquareDrops(redPalette(), SquareDrops::trail);

    case 28:
      return new Arrows();

    case 29:
      return new BigYMNK(new RainbowPalette());

    case 30:
      return new MovingSign(new Palette(COLOR(0, 0, 7)), MovingSign::fantasy);

    case 31:
      return new MovingSign(new RainbowPalette(), MovingSign::fantasy);

    case 32:
      return new MovingSign(new RainbowPalette(), MovingSign::fantasy, true, true);

    case 35:
      return new BigVu(new Palette(COLOR(0, 7, 0)), 36, 2, BigVu::Mode::horizontal, true);

    case 36:
      return new Vortex();

    case 40:
      return new RainDrops(new RainbowPalette());

    case 42:
      return new StarTour();

    case 43:
      return new AutoVu(new Palette(COLOR(0, 0, 7)));

    case 44:
      return new Circles(bluePalette());

    case 45:
      return new AutoVu(new VuPalette2());

    case 46:
      return new FlashingSign(new Palette(COLOR(7, 7, 7)), FlashingSign::friendship, 1);

    case 47:
      return new FlashingSign(new RainbowPalette(), FlashingSign::friendship, 1);

    case 50:
      return new Gfx(new Palette(COLOR(7, 0, 0)), GfxEnum::gfx_hearth);

    case 51:
      return new Gfx(new RainbowPalette(), GfxEnum::gfx_hearth, Gfx::EGfxMode::gfxMode_plainWithContour,
                     Gfx::EYmove::noMove, true);

    case 52:
      return new Intro();

    case 53:
      return new BigYMNK(new RainbowPalette(), true);

    case 54:
      return new FlashingSign(new Palette(COLOR(7, 7, 7)), FlashingSign::version, 0);

    case 59:
      return new Explode();

    case 64:
      return new BigVu(new VuPalette(), 36, 4, BigVu::vertical);

    case 65:
      return new Sticks(new RainbowPalette(), 2, 3, 1);

    case 67:
      return new SquareDrops(new RainbowPalette(), SquareDrops::wash);

    case 68:
      return new Gfx(new RainbowPalette(), GfxEnum::gfx_star, Gfx::EGfxMode::gfxMode_normal,
                     Gfx::EYmove::bipolar, true, true);

    case 70:
      return new Gfx(new Palette(COLOR(7, 0, 0)), GfxEnum::gfx_tear, Gfx::EGfxMode::gfxMode_plain,
                     Gfx::EYmove::diagonalFall);

    case 71:
      return new Gfx(new Palette(COLOR(7, 0, 0)), GfxEnum::gfx_tear, Gfx::EGfxMode::gfxMode_plain,
                     Gfx::EYmove::falling);

    case 80:
      return new MovingSign(new Palette(COLOR(0, 0, 7)), MovingSign::delaurentis, false, false, false);

    case 81:
      return new BigYMNK(new RainbowPalette());

    case 82:
      return new MovingSign(new Palette(7, 0, 7, 7), MovingSign::douran, false, false, false);

    case 83:
      return new FlashingSign(new Palette(COLOR(0, 0, 7), COLOR(0, 7, 7), COLOR(7, 7, 7)),
                              FlashingSign::deadChic, 3);

    case 84:
      return new FlashingSign(new Palette(COLOR(7, 0, 0)), FlashingSign::vss, 1, true);

    case 85:
      return new MovingSign(new Palette(COLOR(0, 7, 0)), MovingSign::bv3, false, false, false);

    case 86:
      return new FlashingSign(new Palette(COLOR(0, 0, 4), COLOR(0, 0, 7), COLOR(0, 4, 7)), FlashingSign::elvett, 3);

    case 87:
      return new MovingSign(new Palette(COLOR(0, 0, 7)), MovingSign::nouvelleVague, false, false, false);

    case 88:
      return new MovingSign(new Palette(COLOR(7, 0, 0)), MovingSign::prettyInside, false, false, false);

    case 89:
      return new FlashingSign(new RainbowPalette(), FlashingSign::sonia, 2, true);

    case 90:
      return new FlashingSign(new Palette(COLOR(0, 7, 0)), FlashingSign::ilEstVilaine, 1, true);

    default:
      return nullptr;
  }
}