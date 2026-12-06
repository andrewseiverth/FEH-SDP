/**
 * Class to handle the playable character
 * @author P. Duncan
 */

#include "Character.h"

// screen size is 320 x 240
// X coordinate for center of the screen
const int screenX = 320, xCenter = 159;

/**
 * Constructor Function
 * Initializes the character, loads the images, sets its position to (x, y)
 * @param x
 *      The x-coordinate where the Character is to start
 * @param y
 *      The y-coordinate where the Character is to start
 * @author P.Duncan
 */
Character::Character(int x, int y) {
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

    imageIndex = 0;
    xPosition = x;
    yPosition = y;
    width = 48;
    height = 48;
}

/**
 * Draws the character at its current frame and position
 * @author P.Duncan
 */
void Character::Draw() {
    sprite[(int)imageIndex].Draw(xPosition, yPosition);
}

/**
 * Closes all opened images
 * @author P.Duncan
 */
void Character::closeSprite() {
    for (FEHImage image : sprite) {
        image.Close();
    }
}

/**
 * Move the character right by its predefined step size
 * @author P.Duncan
 */
void Character::moveRight() {
    xPosition += stepSize;
}

/**
 * Move the character left by its predefined step size
 * @author P.Duncan
 */
void Character::moveLeft() {
    xPosition -= stepSize;
}

/**
 * Determine if the character can move right without passing the edge of the screen
 * @return true iff the right edge of the character is at least one step away from the screen edge
 * @author P.Duncan
 */
bool Character::canMoveRight() {
    return xPosition + width + stepSize <= screenX;
}

/**
 * Determine if the character can move right without passing the edge of the screen
 * @return true iff the right edge of the character is at least one step away from the screen edge
 * @author P.Duncan
 */
bool Character::canMoveLeft() {
    return xPosition - stepSize >= 0;
}

/**
 * Determine if the character is at the center of the screen. Character never moves in y-axis, so y = yCenter is always true
 * @return true iff the character is at (xCenter, yCenter)
 * @author P.Duncan
 */
bool Character::isCentered() {
    return xPosition == xCenter;
}

/**
 * Moves the character to the next frame in its forward row sequence, or starts the forward row sequence if not already in it
 * @author P.Duncan
 */
void Character::nextImageRight() {
    if (imageIndex <= 2) {
       imageIndex += 0.5;
    } else {
        imageIndex = 0;
    }
}

/**
 * Moves the character to the next frame in its reverse row sequence, or starts the reverse row sequence if not already in it
 * @author P.Duncan
 */
void Character::nextImageLeft() {
    if (4 <= imageIndex && imageIndex <= 6) {
       imageIndex += 0.5;
    } else {
        imageIndex = 4;
    }
}

/**
 * Moves the character to the next from in its hook sequence, choosing forward hook or reverse hook
 * depending on if the character was immediately previously in its forward or reverse sequence
 */
void Character::nextImageFish() {
    //If character was rowing right, start forward hook sequence
    if (imageIndex <= 3) {
        imageIndex = 8;
    //If character was rowing left, start reverse hook sequence
    } else if ((4 <= imageIndex && imageIndex <= 7)) {
        imageIndex = 14;
    //If character is already in forward or reverse hook sequence, but not at the final image of the sequence, go to the next image
    } else if (imageIndex != 13 && imageIndex != 19) {
        imageIndex++;
    //If character is at the end of forward hook sequence, go to first image in rowing right
    } else if (imageIndex == 13) {
        imageIndex = 0;
    //If character is at the end of reverse hook sequence, go to first image in rowing left
    } else if (imageIndex == 19) {
        imageIndex = 4;
    }
}