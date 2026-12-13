
#ifndef KAOMOJIS_H
#define KAOMOJIS_H

#include "MessageScene.h"

class Kaomojis : public MessageScene {
    
public:
    Kaomojis(Palette* palette) : MessageScene(palette) {
    }
    
    virtual void draw() override {
        clearScreen();
        matrix.setTextSize(2);
        matrix.setTextColor(palette->colors[colorIndex]);
        
        byte randomStringIndex = getRandom() % 9;
        const char* toDraw = "U=x=U";
        
        switch (randomStringIndex) {
            case 0: toDraw = "(*^o^)"; break;
            case 1: toDraw = "(>m<)"; break;
            case 2: toDraw = "(*'o')"; break;
            case 3: toDraw = "=^..^="; break;
            case 4: toDraw = "(;-_-)"; break;
            case 5: toDraw = "(o_O)"; break;
            case 6: toDraw = "(>_<~)"; break;
            case 7: toDraw = "(T^T)"; break;
            case 8: toDraw = "(^_^*)"; break;
            default: toDraw = "U=x=U"; break;
        }
        
        drawCentreString(toDraw, 1);
    }
};

#endif //KAOMOJIS_H
