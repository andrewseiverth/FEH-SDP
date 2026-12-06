#include <FEHLCD.h>
#include <FEHUtility.h>
#include <FEHImages.h>
#include <FEHKeyboard.h>
#include <FEHRandom.h>
#include <Menu.h>
#include <MenuBar.h>
#include <Character.h>
#include <Backdrop.h>
#include <Button.h>
#include <time.h>

using namespace std;

const int screenX = 320, screenY = 240, xCenter = 159, yCenter = 119, numChances = 60, numTiers = 8;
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

// prototypes
void darkenScreen(FEHImage darken);
void move(Backdrop *, Character *, int *);
int fish();
int dispFish(int);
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

    bool isCasting = false;
    int fishNum, x, y;

    while(mainMenu.run())
    {
        /*
         * pre game loop stuff, run once
         */
        //Make new character and background each run to start at the correct position
        Character player = Character(xCenter, yCenter);
        Backdrop scenery = Backdrop();
        Button catchButton = Button();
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
                darkenScreen(dark);
                fishNum = -1;
                if (catchButton.fishGame()) {
                    fishNum = fish();
                }
                /*
                 * KEEP TRACK OF FISH FOR LOG
                 */

                Sleep(0.1);
                //Run this six times to go through all 6 images of the hook animation (first is already drawn)
                for (int i = 2; i <= 6; i++) {
                    player.nextImageFish();
                    refresh(&scenery, &player, &menubar);
                    Sleep(0.05);
                }
                if (fishNum > 0) {
                    currentStats[0]++;
                }
                darkenScreen(dark);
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

                // close files and do stuff before round ends
                scenery.closeImages();
                player.closeSprite();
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
                darkenScreen(dark);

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
            }
            else if (buttonClicked == 5) //Open Shop
            {
                currentStats[2] += time(NULL) - startTime;  //Add the current elapsed time to the stats array
                darkenScreen(dark);

                // wait until closed (probably in individual function)
                while(!LCD.Touch(&x, &y)); // wait until the screen is touched
                Sleep(.1); // debounce
                startTime = time(NULL); //Restart start time
            }
        }
        player.closeSprite();
        scenery.closeImages();
        catchButton.close();
    }
    return 0;
}

// darkens the screen
void darkenScreen(FEHImage darken)
{
    darken.Draw(0, 0);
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