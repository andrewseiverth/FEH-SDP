#include <FEHLCD.h>
#include <FEHUtility.h>
#include <FEHKeyboard.h>
#include <Menu.h>

using namespace std;

const int screenX = 320, xCenter = 159, yCenter = 119;

class Character {
    public:
        Character(int, int);
        void moveRight();
        void moveLeft();
        void nextImageRight();
        void nextImageLeft();
        bool canMoveRight();
        bool canMoveLeft();
        bool isCentered();
        void Draw();
        void closeSprite();

    private:
        FEHImage sprite[8];
        float imageIndex;
        int width, height;
        int xPosition, yPosition;
        int stepSize = 4;
};


class Backdrop {
    public:
        Backdrop();
        void moveRight();
        void moveLeft();
        bool canMoveRight();
        bool canMoveLeft();
        void Draw();
        void closeImages();

    private:
        FEHImage foreground;
        int fx, fWidth;
        FEHImage midground;
        int mx, mWidth;
        FEHImage background;
        int bx, bWidth;
        FEHImage farBackground;
        int fbx, fbWidth;

        const int fStep = 4, mStep = 2, bStep = 1;
};

void move(Backdrop *, Character *);

int main(void)
{
    Menu mainMenu;
    Backdrop Scenery = Backdrop();
    Character player = Character(xCenter, yCenter);
    
    while(mainMenu.run())
    {
        // pre game loop stuff
        while(true)
        {
            LCD.Clear();
            Scenery.Draw();
            player.Draw();
            LCD.Update();
            Sleep(.01);
            move(&Scenery, &player);
        }
    }
    Scenery.closeImages();
    return 0;
}

Character::Character(int x, int y) {
    sprite[0].Open("assets/fisherman/forward/row/1.png");
    sprite[1].Open("assets/fisherman/forward/row/2.png");
    sprite[2].Open("assets/fisherman/forward/row/3.png");
    sprite[3].Open("assets/fisherman/forward/row/4.png");
    sprite[4].Open("assets/fisherman/reverse/row/1.png");
    sprite[5].Open("assets/fisherman/reverse/row/2.png");
    sprite[6].Open("assets/fisherman/reverse/row/3.png");
    sprite[7].Open("assets/fisherman/reverse/row/4.png");

    imageIndex = 0;
    xPosition = x;
    yPosition = y;
    width = 15;
    height = 40;
}

void Character::Draw() {
    sprite[(int)imageIndex].Draw(xPosition, yPosition);
}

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
void Character::nextImageRight() {
    if (imageIndex < 3) {
       imageIndex += 0.5;
    } else {
        imageIndex = 0;
    }
}
void Character::nextImageLeft() {
    if (imageIndex >= 4 && imageIndex < 7) {
       imageIndex += 0.5;
    } else {
        imageIndex = 4;
    }
}


/**
 * Move one step of the specified size in direction according to arrow keys or WASD
 * @author P. Duncan
 * @param background
 *      The object containing the foreground, middleground, and background images to be moved
 */
void move(Backdrop *background, Character *player) {
    if (Keyboard.isPressed(KEY_RIGHT) || Keyboard.isPressed(KEY_D)) {
        if (player->isCentered() && background->canMoveRight()) {
            background->moveRight();
            player->nextImageRight();
        } else if (player->canMoveRight()) {
            player->moveRight();
            player->nextImageRight();
        }
    } else if (Keyboard.isPressed(KEY_LEFT) || Keyboard.isPressed(KEY_A)) {
        if (player->isCentered() && background->canMoveLeft()) {
            background->moveLeft();
            player->nextImageLeft();
        } else if (player->canMoveLeft()) {
            player->moveLeft();
            player->nextImageLeft();
        }
    }
    Sleep(10);
}

Backdrop::Backdrop() {
    foreground.Open("assets/landscapes/water.png");
    fx = 0;
    fWidth = 1024;
    midground.Open("assets/landscapes/trees.png");
    mx = 0;
    mWidth = 1024;
    background.Open("assets/landscapes/mountains.png");
    bx = 0;
    bWidth = 1024;
    farBackground.Open("assets/landscapes/sky.png");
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