#include <Character.h>

Character::Character(int x, int y) {
    // open images
    sprite[0].Open("assets/fisherman/forward/row/1.png");
    sprite[1].Open("assets/fisherman/forward/row/2.png");
    sprite[2].Open("assets/fisherman/forward/row/3.png");
    sprite[3].Open("assets/fisherman/forward/row/4.png");

    sprite[4].Open("assets/fisherman/reverse/row/1.png");
    sprite[5].Open("assets/fisherman/reverse/row/2.png");
    sprite[6].Open("assets/fisherman/reverse/row/3.png");
    sprite[7].Open("assets/fisherman/reverse/row/4.png");

    sprite[8].Open("assets/fisherman/forward/hook/1.png");
    sprite[9].Open("assets/fisherman/forward/hook/2.png");
    sprite[10].Open("assets/fisherman/forward/hook/3.png");
    sprite[11].Open("assets/fisherman/forward/hook/4.png");
    sprite[12].Open("assets/fisherman/forward/hook/5.png");
    sprite[13].Open("assets/fisherman/forward/hook/6.png");

    sprite[14].Open("assets/fisherman/reverse/hook/1.png");
    sprite[15].Open("assets/fisherman/reverse/hook/2.png");
    sprite[16].Open("assets/fisherman/reverse/hook/3.png");
    sprite[17].Open("assets/fisherman/reverse/hook/4.png");
    sprite[18].Open("assets/fisherman/reverse/hook/5.png");
    sprite[19].Open("assets/fisherman/reverse/hook/6.png");

    // close images after loaded into memory
    for (int i = 0; i<=19; i++)
    {
        sprite[i].Close();
    }

    imageIndex = 0;
    xPosition = x;
    yPosition = y;
    width = 15;
    height = 40;
}

// Draw the character at its current sprite image at its current position
void Character::Draw() {
    sprite[(int)imageIndex].Draw(xPosition, yPosition);
}

// Close all images that make up the character
void Character::closeSprite() {
    for (FEHImage image : sprite) {
        image.Close();
    }
}

void Character::moveRight() {
    xPosition += stepSize;
}
void Character::moveLeft() {
    xPosition -= stepSize;
}
bool Character::canMoveRight() {
    return xPosition + width + stepSize <= screenX;
}
bool Character::canMoveLeft() {
    return xPosition - stepSize >= 0;
}
bool Character::isCentered() {
    return xPosition == xCenter;
}
// Cycle through images
void Character::nextImageRight() {
    if (imageIndex <= 2) {
       imageIndex += 0.5;
    } else {
        imageIndex = 0;
    }
}
void Character::nextImageLeft() {
    if (4 <= imageIndex && imageIndex <= 6) {
       imageIndex += 0.5;
    } else {
        imageIndex = 4;
    }
}
void Character::nextImageFish() {
    // If the character was in right position or at the end of right fishing cycle
    if (imageIndex <= 3) {
        imageIndex = 8;
    // If the character was in left position or at the end of left fishing cycle
    } else if ((4 <= imageIndex && imageIndex <= 7)) {
        imageIndex = 14;
    // If character is already in fishing cycle, keep going through cycle
    } else if (imageIndex != 13 && imageIndex != 19) {
        imageIndex++;
    // If character is at end of either fishing cycle, return them to rowing in that direction
    } else if (imageIndex == 13) {
        imageIndex = 0;
    } else if (imageIndex == 19) {
        imageIndex = 4;
    }
}
