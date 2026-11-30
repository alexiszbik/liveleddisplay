#ifndef PALETTE_RESOLVER_H
#define PALETTE_RESOLVER_H

#include "Palette.h"

// Picks the palette of a scene : the override when there is one, the default palette of the scene otherwise.
// Scenes own their palette, so the palette which is not picked is deleted here.
class PaletteResolver {
public:
  PaletteResolver(Palette* overridePalette) : overridePalette(overridePalette) {
  }

  ~PaletteResolver() {
    delete overridePalette;  //the scene did not use any palette
  }

  Palette* resolve(Palette* fallback) {
    if (overridePalette == nullptr) {
      return fallback;
    }
    delete fallback;

    Palette* resolved = overridePalette;
    overridePalette = nullptr;
    return resolved;
  }

private:
  Palette* overridePalette;
};

#endif  //PALETTE_RESOLVER_H
