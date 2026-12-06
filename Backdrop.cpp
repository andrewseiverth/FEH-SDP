/**
 * Class to handle the dynamic background
 * @author P. Duncan
 */

#include "Backdrop.h"

// screen size is 320 x 240
const int screenX = 320;

/**
 * Constructor Function
 * Initializes the backdrop, loads the images, draws all images at (0,0), sets the width of each image
 * @author P.Duncan
 */
Backdrop::Backdrop() {
    foreground.Open("assets/landscapes/water.png");
    foreground.Close();
    fx = 0;
    fWidth = 1024;
    midground.Open("assets/landscapes/trees.png");
    midground.Close();
    mx = 0;
    mWidth = 1024;
    background.Open("assets/landscapes/mountains.png");
    background.Close();
    bx = 0;
    bWidth = 1024;
    farBackground.Open("assets/landscapes/sky.png");
    farBackground.Close();
    fbx = 0;
}

/**
 * Perceptually move the character right by moving the background to the left.
 * Moves different layers of background at different speeds to achieve parallax effect.
 * @author P.Duncan
 */
void Backdrop::moveRight() {
    fx -= fStep;
    mx -= mStep;
    bx -= bStep;
}

/**
 * Perceptually move the character left by moving the background to the right.
 * Moves different layers of background at different speeds to achieve parallax effect.
 * @author P.Duncan
 */
void Backdrop::moveLeft() {
    fx += fStep;
    mx += mStep;
    bx += bStep;
}

/**
 * Determine if the right side of all backdrop images are at least one step away from the right side of the screen.
 * @return true iff calling moveRight() would not move any image partially offscreen
 * @author P.Duncan
 */
bool Backdrop::canMoveRight() {
    bool result = false;
    if (fx + fWidth > screenX + fStep) {
        if (mx + mWidth > screenX + mStep) {
            if (bx + bWidth > screenX -bStep) {
                result = true;
            }
        }
    }
    return result;
}

/**
 * Determine if the left side of all backdrop images are at least one step away from the left side of the screen.
 * @return true iff calling moveLeft() would not move any image partially offscreen
 * @author P.Duncan
 */
bool Backdrop::canMoveLeft() {
    bool result = false;
    if (fx + fStep < 0) {
        if (mx + mStep < 0) {
            if (bx + bStep < 0) {
                result = true;
            }
        }
    }
    return result;
}

/**
 * Draw all four images at their current x-value. All y-values stay the same as initialization (y=0)
 * @author P.Duncan
 */
void Backdrop::Draw() {
    farBackground.Draw(fbx, 0);
    background.Draw(bx, 0);
    midground.Draw(mx, 0);
    foreground.Draw(fx, 0);
}

/**
 * Close all images that make up the Backdrop
 * @author P.Duncan
 */
void Backdrop::closeImages() {
    foreground.Close();
    midground.Close();
    background.Close();
    farBackground.Close();
}