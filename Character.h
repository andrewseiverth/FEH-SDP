#pragma once
#include <FEHImages.h>

class Character {
    public:
        Character(int, int);
        void moveRight();
        void moveLeft();
        void nextImageRight();
        void nextImageLeft();
        void nextImageFish();
        bool canMoveRight();
        bool canMoveLeft();
        bool isCentered();
        void Draw();
        void closeSprite();

    private:
        FEHImage sprite[20];
        float imageIndex;
        int width, height;
        int xPosition, yPosition;
        int stepSize = 4;
        const int xCenter = 159;
        const int screenX = 320;
};