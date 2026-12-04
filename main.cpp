#include <FEHLCD.h>
#include <FEHUtility.h>
#include <FEHImages.h>
#include <FEHKeyboard.h>
#include <Menu.h>
#include <MenuBar.h>

using namespace std;

// prototypes
void darkenScreen(FEHImage darken);
void openShop(int *bait_value, int *coins);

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
    // run once
    // load assets
    Menu mainMenu;

    FEHImage dark;
    dark.Open("assets/darken.png");
    dark.Close();

    MenuBar menubar; // load menubar

    Backdrop Scenery = Backdrop();
    Character player = Character(xCenter, yCenter);

    // variables for shop implementation, merge with fishing values
    int bait_value = 0;
    int coins = 100000;

    int x, y;
    
    while(mainMenu.run())
    {
        // pre game loop stuff, run once
        Sleep(.1); // debounce
        LCD.Clear();

        while(1)
        {
            // game logic

            LCD.Clear();

            // draw stuff to screen
            Scenery.Draw();
            menubar.drawMenuBar();
            player.Draw();
            LCD.Update();
            Sleep(.01);

            move(&Scenery, &player);

            // check to see if any of the top menu buttons are interacted with
            int buttonClicked = menubar.clicked();
            if (buttonClicked == 1) // quit button clicked
            {
                break;
            }
            else if (buttonClicked == 2)
            {
                // save

                // TODO: save the game
            }
            else if (buttonClicked == 3)
            {
                // open fish log
                darkenScreen(dark);

                // wait until closed (probably in individual function)
                while(!LCD.Touch(&x, &y)); // wait until the screen is touched
                Sleep(.1); // debounce
            }
            else if (buttonClicked == 4)
            {
                // open stats
                darkenScreen(dark);

                // wait until closed (probably in individual function)
                while(!LCD.Touch(&x, &y)); // wait until the screen is touched
                Sleep(.1); // debounce
            }
            else if (buttonClicked == 5)
            {
                // open shop
                darkenScreen(dark);
                openShop(&bait_value, &coins);
            }
        }
    }
    
    // close files and do stuff before game closes
    Scenery.closeImages();
    return 0;
}

// darkens the screen
void darkenScreen(FEHImage darken)
{
    darken.Draw(0, 0);
    Sleep(.1); // debounce
}

// shop implementation
void openShop(int *bait_value, int *coins)
{
    const int bait_values[] = {0, 100, 5000, 10000}; // what each bait is worth (int terms of fishing mechanics, not price). change bait values here
    const int bait_price[] = {0, 500, 5000, 50000};
    int level; // what difficulty level (or really stage of the shop the user is at)

    // load shop gui
    FEHImage gui[4];
    string file_name;
    for (int i = 0; i<4; i++)
    {
        file_name = "assets/shop/gui" + to_string(i+1) + ".png";
        gui[i].Open(file_name.c_str());
    }
    int width = 200;
    int height = 200;

    while(true)
    {
        // determine what fishing difficulty level/stage of the shop the user is at
        for (int i = 0; i < 4; i++)
        {
            if (*bait_value == bait_values[i])
            {
                level = i;
                break;
            }
        }
        int guiStartX = xCenter - width/2;
        int guiStartY = yCenter - height/2;
        gui[level].Draw(guiStartX, guiStartY); // shop the appropriate shop menu
        LCD.SetFontScale(.5);
        string to_write = "Coins: " + to_string(*coins);
        LCD.WriteAt(to_write, guiStartX + 26, guiStartY + 26); // write coin balance to screen

        // wait until closed (probably in individual function)
        int x, y;
        while(!LCD.Touch(&x, &y)); // wait until the screen is touched and determine where it is touched
        if (x >= guiStartX + 133 && x <= guiStartX + 176)
        {
            if (y >= guiStartY + 68 && y <= guiStartY + 91) // uncommon bait
            {
                // make sure it isn't unlocked
                if (level == 0)
                {
                    if (*coins >= bait_price[level+1])
                    {
                        // buy
                        *coins -= bait_price[level+1];
                        *bait_value = bait_values[level+1];
                    }
                    else
                    {
                        // not enough coins
                    }
                }
            }
            else if (y >= guiStartY + 104 && y <= guiStartY + 127) // rare bait
            {
               // make sure it isn't unlocked
                if (level == 1)
                {
                    if (*coins >= bait_price[level+1])
                    {
                        // buy
                        *coins -= bait_price[level+1];
                        *bait_value = bait_values[level+1];
                    }
                    else
                    {
                        // not enough coins
                    }
                } 
            }
            else if (y >= guiStartY + 141 && y <= guiStartY + 164) // master bait
            {
                // make sure it isn't unlocked
                if (level == 2)
                {
                    if (*coins >= bait_price[level+1])
                    {
                        // buy
                        *coins -= bait_price[level+1];
                        *bait_value = bait_values[level+1];
                    }
                    else
                    {
                        // not enough coins
                    }
                }
            }
            
        }
        // close shop
        else if (x >= guiStartX + 61 && x <= guiStartX + 135 && y >= guiStartY + 179 && y <= guiStartY + 192)
            break;
    }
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