#include <FEHLCD.h>
#include <FEHUtility.h>
#include <FEHImages.h>
#include <FEHKeyboard.h>
#include <FEHRandom.h>
#include <Menu.h>
#include <MenuBar.h>

using namespace std;

const int screenX = 320, xCenter = 159, yCenter = 119, numChances = 4;
//All fish arrays ordered from rarest to least rare
const float chanceCatches[] = {0.25, 0.33, 0.5, 0.65}, fishLengths[] = {25, 18, 23, 15}, fishWeights[] = {0.37, 0.13, 0.24, 0.08};
const string fishRarity[] = {"Epic", "Rare", "Common", "Mid"}, fishNames[] = {"Guppy", "Trout", "Flounder", "Clownfish"};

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
// prototypes
void darkenScreen(FEHImage darken);
void move(Backdrop *, Character *);
int fish(Character *);
void dispFish(int);
void refresh(Backdrop *, Character *, MenuBar *);


int main(void)
{
    // run once
    // load assets
    Menu mainMenu;

    FEHImage dark;
    dark.Open("assets/darken.png");
    dark.Close();

    MenuBar menubar;

    Backdrop Scenery = Backdrop();
    Character player = Character(xCenter, yCenter);
    bool isCasting = false;
    int fishNum, x, y;
    
    while(mainMenu.run())
    {
        // pre game loop stuff, run once
        Sleep(.1); // debounce
        LCD.Clear();

        while(1)
        {
            // game logic
            refresh(&Scenery, &player, &menubar);

            Sleep(.01);
            if (Keyboard.isPressed(KEY_C)) {
                isCasting = true;
            }
            if (isCasting) {
                fishNum = fish(&player);
                dispFish(fishNum);
                isCasting = false;
            } else {
                move(&Scenery, &player);
            }


            // check to see if any of the top menu buttons are interacted with
            int buttonClicked = menubar.clicked();
            // quit button clicked
            if (buttonClicked == 1) {
                break;
            } else if (buttonClicked == 2) {
                // save

                // TODO: save the game
            } else if (buttonClicked == 3) {
                // open fish log
                darkenScreen(dark);

                // wait until closed (probably in individual function)
                while(!LCD.Touch(&x, &y)); // wait until the screen is touched
                Sleep(.1); // debounce
            } else if (buttonClicked == 4) {
                // open stats
                darkenScreen(dark);

                // wait until closed (probably in individual function)
                while(!LCD.Touch(&x, &y)); // wait until the screen is touched
                Sleep(.1); // debounce
            } else if (buttonClicked == 5) {
                darkenScreen(dark);

                // wait until closed (probably in individual function)
                while(!LCD.Touch(&x, &y)); // wait until the screen is touched
                Sleep(.1); // debounce
            }
        }
    }
    
    // close files and do stuff before game closes
    Scenery.closeImages();
    return 0;
}

/**
 * Clear screen and redraw background, character, and menubar
 */
void refresh(Backdrop *background, Character *player, MenuBar *menubar) {
    LCD.Clear();
    background->Draw();
    player->Draw();
    menubar->drawMenuBar();
    LCD.Update();
}

/**
 * Fish waiting until a fish is caught. There is a defined chance-per-second to catch each fish type
 */
int fish (Character * player) {
    int randNum, maxNum = 32767, fishNum = -1;
    for (int i = numChances; i > 0 && fishNum < 0; i--) {
        randNum = Random.RandInt(); //Random int [0, 32767]
        Sleep(1.0);
        if (randNum <= maxNum*chanceCatches[i - 1]) {
            fishNum = i;
        }
    }
    return fishNum;
}

/**
 * Display the "You caught a fish message"
 */
void dispFish(int fishNum) {
    FEHImage message, fishPic;
    string fishSprite = "assets/fish/Pixel River Fish/Content/fish_" + to_string(fishNum) + ".png";
    int x, y, trash;
    message.Open("assets/DisplayMessage.png");
    fishPic.Open(fishSprite.c_str());
    
    LCD.Clear();    //TODO: Replace with the grayed out gameplay screen

    string length = to_string(fishLengths[fishNum-1]), weight = to_string(fishWeights[fishNum-1]);
    length = length.substr(0, 4);
    weight = weight.substr(0, 4);

    message.Draw(56, 40);
    fishPic.Draw(35, 67);
    LCD.SetFontScale(0.5);
    LCD.WriteAt(fishNames[fishNum-1], 183, 83);
    LCD.WriteAt(length, 205, 106);
    LCD.WriteAt(weight, 205, 122);
    LCD.WriteAt(fishRarity[fishNum-1], 205, 137);
    LCD.WriteAt("Click anywhere to return to game", 62, 180);
    LCD.Update();
    while (!LCD.Touch(&trash, &trash)) {}
}
// darkens the screen
void darkenScreen(FEHImage darken)
{
    darken.Draw(0, 0);
    Sleep(.1); // debounce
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