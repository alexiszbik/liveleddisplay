#include "ProgramLoader.h"

#include "ColorsAndMatrix.h"
#include "Palette.h"

#include "Arrows.h"
#include "AutoVu.h"
#include "BigVu.h"
#include "BigYMNK.h"
#include "Circles.h"
#include "Explode.h"
#include "FlashingSign.h"
#include "Gfx.h"
#include "Intro.h"
#include "Kaomojis.h"
#include "Lasers.h"
#include "MovingSign.h"
#include "Osc.h"
#include "PixNoise.h"
#include "Plasma.h"
#include "RainDrops.h"
#include "RandomYMNK.h"
#include "RectangleGroup.h"
#include "Spiral.h"
#include "SquareDrops.h"
#include "StarTour.h"
#include "Sticks.h"
#include "Turnstile.h"
#include "Vortex.h"

namespace {

Palette* bluePalette(byte size = 8) {
  return new Palette(size, 0, 0, 7);
}

Palette* redPalette(byte size = 8) {
  return new Palette(size, 7, 0, 0);
}

}  // namespace

Scene* loadSceneForProgram(byte program) {
  switch (program) {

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