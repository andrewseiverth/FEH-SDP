#include <Background.h>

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
    fbWidth = 1024;
}

void Backdrop::moveRight() {
    fx -= fStep;
    mx -= mStep;
    bx -= bStep;
}

void Backdrop::moveLeft() {
    fx += fStep;
    mx += mStep;
    bx += bStep;
}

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

void Backdrop::Draw() {
    farBackground.Draw(fbx, 0);
    background.Draw(bx, 0);
    midground.Draw(mx, 0);
    foreground.Draw(fx, 0);
}

void Backdrop::closeImages() {
    foreground.Close();
    midground.Close();
    background.Close();
    farBackground.Close();
}