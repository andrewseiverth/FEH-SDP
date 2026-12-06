#include <FEHLCD.h>
#include <FEHUtility.h>
#include <FEHImages.h>
#include <FEHKeyboard.h>
#include <FEHRandom.h>
#include <Menu.h>
#include <MenuBar.h>
#include <time.h>

using namespace std;

const int screenX = 320, xCenter = 159, yCenter = 119, numChances = 60, numTiers = 8;
//All fish arrays ordered from rarest to least rare
const string fishRarity[] = {"Mid", "Common", "Uncommon", "Rare", "Unique", "Epic", "Exotic", "Mythic"};
const int fishAtTier[] = {18, 31, 40, 47, 52, 56, 59, 60};  //Minimum fish number to qualify for each corresponding tier above
const string fishNames[] =
{"Bluefish", "Sea Bream", "Sunfish", "Bass", "Bluegill", "Panfish", "Greengill", "Treefish", "Perch", "Bass", "Perch", "Perch", "Perch", "Rock Bass", "Roach", "Roach", "Carp", "Common Rudd",
    "Rudd", "Barbel", "Carp", "Mud Carp", "Shiner", "Mooneye", "Bream", "Herring", "Minnow", "Chub", "Grass Carp", "Steed", "Tench",
    "Whitefish", "Shad", "Smelt", "Sardine", "Sucker Fish", "Trout", "Bass", "Brook Trout", "Pikehead",
    "Pike", "Pike Fish", "Carp", "River Minnow", "Common Carp", "Goldfish", "Bigmouth",
    "Gibel Carp", "Bass", "Drum", "Goldfish", "Buffalo Fish",
    "Carpsucker", "Sunfish", "Flounder", "Red Snapper",
    "Sturgeon", "Sturgeon", "Eel",
    "Catfish"
};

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
void move(Backdrop *, Character *, int *);
int fish();
int dispFish(int);
void refresh(Backdrop *, Character *, MenuBar *);
void darkenScreen();
void openShop(int *bait_value, int *coins);

int main(void)
{
    // run once
    // load assets
    Menu mainMenu; // load main menu

    MenuBar menubar; // load menubar

    bool isCasting = false;
    int fishNum, x, y;

    // variables for shop implementation, merge with fishing values
    int bait_value = 0;
    int coins = 100000; // test value
    
    // keep running the full game until quit on main menu is clicked
    while(mainMenu.run())
    {
        /*
         * pre game loop stuff, run once
         */
        // Make new character and background each run to start at the correct position
        Character player(xCenter, yCenter);
        Backdrop scenery;
        Sleep(.1); // debounce
        LCD.Clear();

        //Reset current stats for new run
        ofstream writeCurrentStats;
        writeCurrentStats.open("CurrentStatistics.txt");
        for (int i = 0; i < 4; i++) {
            writeCurrentStats << "0" << "\n";
        }
        writeCurrentStats.close();

        //Read in data from all stats and current stats
        ifstream readAllStats, readCurrentStats;
        readAllStats.open("AllTimeStatistics.txt");
        readCurrentStats.open("CurrentStatistics.txt");
        //Statistics - time in seconds, distance in meters
        //All Time Stats are from all runs before the current run
        int allTimeStats[6]; //allFishCaught, allCoins, avgTime, numRuns, mostDistance, leastDistance
        int currentStats[4]; //fishCaught, coins, timeTaken, distance
        for (int i = 0; i < 6; i++) {
            readAllStats >> allTimeStats[i];
        }
        for (int i = 0; i < 4; i++) {
            readCurrentStats >> currentStats[i];
        }
        readAllStats.close();
        readCurrentStats.close();
        
        int startTime = time(NULL);
        while(1)
        {
            // game logic
            refresh(&scenery, &player, &menubar);

            if (Keyboard.isPressed(KEY_C)) {
                isCasting = true;
            }
            if (isCasting) {
                //Set the sprite to the first fishing image in the correct direction
                player.nextImageFish();
                refresh(&scenery, &player, &menubar);
                fishNum = fish();

                /*
                 * KEEP TRACK OF FISH FOR LOG
                 */

                //Run this six times to go through all 6 images of the hook animation (first is already drawn)
                for (int i = 2; i <= 6; i++) {
                    player.nextImageFish();
                    refresh(&scenery, &player, &menubar);
                    Sleep(0.01);
                }
                darkenScreen(dark);
                if (fishNum > 0) {
                    currentStats[0]++;
                }
                int coins = dispFish(fishNum);
                if (coins > 0) {
                    //If the returned index is greater then one, the fish is worth the 19 minus the size of the category
                    coins = 19 - (fishAtTier[coins] - fishAtTier[coins - 1]);
                    currentStats[1] += coins;
                } else if (coins == 0) {
                    //If the returned index is 0, the width is 18
                    coins = 19 - 18;
                    currentStats[1] += coins;
                }
                //Once user clicks out of fish display, return the image to rowing
                player.nextImageFish();
                refresh(&scenery, &player, &menubar);
                isCasting = false;
            //Don't bother calling function if no movement keys are pressed
            } else if (Keyboard.isPressed(KEY_RIGHT) || Keyboard.isPressed(KEY_D) || Keyboard.isPressed(KEY_LEFT) || Keyboard.isPressed(KEY_A)){
                move(&scenery, &player, &currentStats[3]);
            }
            LCD.Clear();

            // draw stuff to screen
            Scenery.Draw();
            menubar.draw();
            player.Draw();
            LCD.Update();
            Sleep(.01);

            move(&Scenery, &player);

            // check to see if any of the top menu buttons are interacted with
            int buttonClicked = menubar.clicked();
            if (buttonClicked == 1) //Quit button clicked, return to menu
            {
                //Save------------------------------------
                currentStats[2] += time(NULL) - startTime;
                ofstream writeCurrentStats;
                //Divide the distance by 10 to get a real-feeling value, then restore value in array
                int remainder = currentStats[3]%10;
                currentStats[3] /= 10;
                writeCurrentStats.open("CurrentStatistics.txt");
                for (int stat : currentStats) {
                    writeCurrentStats << stat << "\n";
                }
                currentStats[3] *= 10;
                currentStats[3] += remainder;
                writeCurrentStats.close();
                //Save------------------------------------

                break;
            }
            else if (buttonClicked == 2) //Save button clicked, update current stats
            {
                currentStats[2] += time(NULL) - startTime;
                ofstream writeCurrentStats;
                //Divide the distance by 10 to get a real-feeling value, then restore value in array
                int remainder = currentStats[3]%10;
                currentStats[3] /= 10;
                writeCurrentStats.open("CurrentStatistics.txt");
                for (int stat : currentStats) {
                    writeCurrentStats << stat << "\n";
                }
                currentStats[3] *= 10;
                currentStats[3] += remainder;
                writeCurrentStats.close();
            }
            else if (buttonClicked == 3) //Open Fish log
            {
                currentStats[2] += time(NULL) - startTime;  //Add the current elapsed time to the stats array
                // open fish log
                darkenScreen();

                // wait until closed (probably in individual function)
                while(!LCD.Touch(&x, &y)); // wait until the screen is touched
                Sleep(.1); // debounce
                startTime = time(NULL); //Restart start time
            }
            else if (buttonClicked == 4) //Display Stats
            {
                //Save------------------------------------
                currentStats[2] += time(NULL) - startTime;  //Add the current elapsed time to the stats array
                ofstream writeCurrentStats;
                writeCurrentStats.open("CurrentStatistics.txt");
                int remainder = currentStats[3]%10;
                currentStats[3] /= 10;
                for (int stat : currentStats) {
                    writeCurrentStats << stat << "\n";
                }
                currentStats[3] *= 10;
                currentStats[3] += remainder;
                writeCurrentStats.close();
                //Save------------------------------------

                mainMenu.showStats();

                startTime = time(NULL); //Restart start time
                // open stats
                darkenScreen();

                // wait until closed (probably in individual function)
                while(!LCD.Touch(&x, &y)); // wait until the screen is touched
                Sleep(.1); // debounce
            }
            else if (buttonClicked == 5) //Open Shop
            {
                currentStats[2] += time(NULL) - startTime;  //Add the current elapsed time to the stats array
                darkenScreen(dark);

                // wait until closed (probably in individual function)
                while(!LCD.Touch(&x, &y)); // wait until the screen is touched
                Sleep(.1); // debounce
                startTime = time(NULL); //Restart start time
                // open shop
                darkenScreen();
                openShop(&bait_value, &coins);
            }
        }
    }
    
    // close files and do stuff before game closes
    return 0;
}

/**
 * Darkens the screen
 * @author A. Seiverth
 */
void darkenScreen()
{
    FEHImage dark;
    dark.Open("assets/darken.png");
    dark.Close();
    dark.Draw(0, 0);
    Sleep(.1); // debounce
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
 * Move one step of the specified size in direction according to arrow keys or WASD
 * @author P. Duncan
 * @param background
 *      The object containing the foreground, middleground, and background images to be moved
 */
void move(Backdrop *background, Character *player, int *distance) {
    if (Keyboard.isPressed(KEY_RIGHT) || Keyboard.isPressed(KEY_D)) {
        if (player->isCentered() && background->canMoveRight()) {
            background->moveRight();
            player->nextImageRight();
            (*distance)++;
        } else if (player->canMoveRight()) {
            player->moveRight();
            player->nextImageRight();
            (*distance)++;
        }
    } else if (Keyboard.isPressed(KEY_LEFT) || Keyboard.isPressed(KEY_A)) {
        if (player->isCentered() && background->canMoveLeft()) {
            background->moveLeft();
            player->nextImageLeft();
            (*distance)++;
        } else if (player->canMoveLeft()) {
            player->moveLeft();
            player->nextImageLeft();
            (*distance)++;
        }
    }
}

/**
 * Go fishing and wait until a fish is caught. 
 */
int fish () {
    int randNum, maxNum = 32767, fishNum = -1;
    float chance;
    randNum = Random.RandInt(); //Random int [0, 32767]
    for (int i = 1; i <= numChances && fishNum < 0; i++) {
        chance = 95.0*i/numChances/100;  //Let chance <numChances> evenly spaced decimals from 0 to 95. 5% chance of catching nothing
        if (randNum <= maxNum*chance) {
            fishNum = i;
        }
        Sleep(0.05);
    }
    return fishNum;
}

/**
 * Display the "You caught a fish message"
 */
int dispFish(int fishNum) {
    FEHImage message;
    int trash, maxNum = 32767;
    message.Open("assets/DisplayMessage.png");
    message.Draw(56, 40);
    LCD.SetFontScale(0.5);
    LCD.SetFontColor(WHITE);
    int rarityIndex = 0;
    
    if (fishNum > 0) {
        FEHImage fishPic;
        string fishSprite = "assets/fish/Pixel River Fish/Content/fish_" + to_string(fishNum) + ".png";
        fishPic.Open(fishSprite.c_str());
        

        //Convert floats of length and weight to only have 3 digits and a decimal point
        //Length: [10, 45]      Weight: [1.5, 15]
        string length = to_string(Random.RandInt()/(maxNum/35.0) + 10), weight = to_string(Random.RandInt()/(maxNum/13.5) + 1.5);
        length = length.substr(0, 4);
        weight = weight.substr(0, 4);

        //Increment rarityIndex until it is the index for the rarest category the fish number satisfies
        while (rarityIndex < numTiers && fishNum > fishAtTier[rarityIndex]) {
            rarityIndex++;
        }

        fishPic.Draw(35, 67);
        LCD.WriteAt(fishNames[fishNum-1], 175, 83);
        LCD.WriteAt(length, 205, 106);
        LCD.WriteAt(weight, 205, 122);
        LCD.WriteAt(fishRarity[rarityIndex], 205, 137);
    } else {
        LCD.WriteAt("Nothing!", 183, 83);
        LCD.WriteAt("0.00", 205, 106);
        LCD.WriteAt("0.00", 205, 122);
        LCD.WriteAt("Chud", 205, 137);

    }
    LCD.WriteAt("Click anywhere to return to game", 62, 180);
    LCD.Update();
    while (!LCD.Touch(&trash, &trash)) {}
    return rarityIndex;
}

//Construct Character at the given coordinate with all images
 * Opens the shop gui and completes purchases
 * @author A. Seiverth
 * @param int *
 *      A pointer to the int containing the value of the bait factor
 * @param int *
 *      A pointer to the int containing the coin wallet of the player
 */
void openShop(int *bait_value, int *coins)
{
    const int bait_values[] = {0, 100, 5000, 10000}; // what each bait is worth (int terms of fishing mechanics, not price). change bait values here
    const int bait_price[] = {0, 500, 5000, 50000};
    int level; // what difficulty level (or really stage of the shop the user is at)
    int to_buy; // temp var

    // load shop gui
    FEHImage gui[4];
    string file_name;
    for (int i = 0; i<4; i++)
    {
        file_name = "assets/shop/gui" + to_string(i+1) + ".png";
        gui[i].Open(file_name.c_str());
        gui[i].Close();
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
        LCD.WriteAt(*coins, guiStartX + 42, guiStartY + 27); // write coin balance to screen
        LCD.SetFontScale(1);

        // wait until closed (probably in individual function)
        int x, y;
        while(!LCD.Touch(&x, &y)); // wait until the screen is touched and determine where it is touched
        if (x >= guiStartX + 133 && x <= guiStartX + 176)
        {
            if (y >= guiStartY + 68 && y <= guiStartY + 91) // uncommon bait
                to_buy = 1;
            else if (y >= guiStartY + 104 && y <= guiStartY + 127) // rare bait
               to_buy = 2;
            else if (y >= guiStartY + 141 && y <= guiStartY + 164) // master bait
                to_buy = 3;
            else // if none of the buttons clicked, skip the purchase logic
                continue;

            // make sure it isn't unlocked, then do purchase
            if (level <= to_buy - 1)
            {
                if (*coins >= bait_price[to_buy])
                {
                    // buy
                    *coins -= bait_price[to_buy];
                    *bait_value = bait_values[to_buy];
                }
                else
                {
                    // not enough coins
                }
            } 
        }
        // close shop
        else if (x >= guiStartX + 61 && x <= guiStartX + 135 && y >= guiStartY + 179 && y <= guiStartY + 192)
            break;
    }
}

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

//Draw the character at its current sprite image at its current position
void Character::Draw() {
    sprite[(int)imageIndex].Draw(xPosition, yPosition);
}

//Close all images that make up the character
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
//Cycle through images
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
    //If the character was in right position or at the end of right fishing cycle
    if (imageIndex <= 3) {
        imageIndex = 8;
    //If the character was in left position or at the end of left fishing cycle
    } else if ((4 <= imageIndex && imageIndex <= 7)) {
        imageIndex = 14;
    //If character is already in fishing cycle, keep going through cycle
    } else if (imageIndex != 13 && imageIndex != 19) {
        imageIndex++;
    //If character is at end of either fishing cycle, return them to rowing in that direction
    } else if (imageIndex == 13) {
        imageIndex = 0;
    } else if (imageIndex == 19) {
        imageIndex = 4;
    }
}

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