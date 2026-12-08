#include <Backdrop.h>
#include <Character.h>
#include <FEHImages.h>
#include <FEHKeyboard.h>
#include <FEHLCD.h>
#include <FEHRandom.h>
#include <FEHSound.h>
#include <FEHUtility.h>
#include <Menu.h>
#include <MenuBar.h>
#include <time.h>
#include <math.h>

using namespace std;

const int screenX = 320, screenY = 240, xCenter = 159, yCenter = 119, numFish = 64, numTiers = 8;
// All fish arrays ordered from least rare to rarest
const string fishRarity[] = {"Common", "Mid", "Uncommon", "Rare", "Unique", "Epic", "Exotic", "Mythic"};
const int fishRarityColors[] = {GRAY, DODGERBLUE, GREEN, FIREBRICK, CORAL, MEDIUMPURPLE, ORCHID, PALETURQUOISE};
const int fishAtTier[] = {7, 17, 29, 40, 49, 56, 61, 64};  // Minimum fish number to qualify for each corresponding tier above
const string fishNames[] =
{
    "Bluegill", "Pumpkinseed Sunfish", "Yellow Perch", "White Sucker", "Black Bullhead", "Creek Chub", "Brook Stickleback",
    "Rock Bass", "Black Crappie", "White Crappie", "Brown Bullhead", "Common Carp", "Longnose Sucker", "Mountain Whitefish", "Lake Whitefish", "Cisco", "Largemouth Bass",
    "Smallmouth Bass", "Rainbow Trout", "Brook Trout", "Brown Trout", "Kokanee Salmon", "Channel Catfish", "Northern Pike", "Walleye", "Sauger", "Freshwater Drum", "Goldeye", "Burbot",
    "Westslope Cutthroat Trout", "Lake Trout", "Chinook Salmon", "Yellowstone Cutthroat Trout", "Bigmouth Buffalo", "Shorthead Redhorse", "Mottled Sculpin", "Trout-perch", "Rainbow Smelt", "Arctic Char", "Johnny Darter",
    "Muskellunge", "Tiger Muskie", "Flathead Catfish", "Bull Trout", "Arctic Grayling", "Inconnu", "Bowfin", "Landlocked Atlantic Salmon", "Longnose Gar",
    "Shovelnose Sturgeon", "Paddlefish", "Pallid Sturgeon", "White Sturgeon", "Lake Sturgeon", "Sea Lamprey", "American Eel",
    "Golden Trout", "Tiger Trout", "Aurora Trout", "Alligator Gar", "Glacial Ghost Fish",
    "Aurora-Glow Pike", "Golden Walleye", "Coelacanth"
};
const int soundtrackRunningTime = 89; // secs

// prototypes
void refresh(Backdrop *, Character *, MenuBar *);
void darkenScreen(FEHImage);
bool continueFromSave(void);
void move(Backdrop *, Character *, int *);
int fish(int bait_value, int *rarityIndex);
void dispFish(int, FEHImage[], int *rarityIndex);
bool fishReel(int *rarityIndex);
void openShop(int *bait_value, int *coins);
void openFishLog(int fish_caught[], FEHImage *fishPics, FEHImage *silhouettes);

int main(void)
{
    /**
     * Run once
     * Load assets
     */
    Menu mainMenu; // load main menu

    MenuBar menubar; // load menubar

    // preload image to darken screen with
    FEHImage dark;
    dark.Open("assets/darken.png");
    dark.Close();

    // preload fishes
    FEHImage fishPics[numFish];
    for (int i = 0; i < numFish; i++)
    {
        string fishSprite = "assets/fish/" + to_string(i+1) + ".png";
        fishPics[i].Open(fishSprite.c_str());
        fishPics[i].Close();
    }

    // preload silhouettes
    FEHImage silhouettes[4]; // four pages of silhouettes 4x4
    for (int i = 0; i < 4; i++)
    {
        string to_open = "assets/fish/silhouette_sheet_" + to_string(i+1) + ".png";
        silhouettes[i].Open(to_open.c_str());
        silhouettes[i].Close();
    }

    // preload sounds
    FEHSound soundtrack("assets/soundtrack.wav");
    FEHSound rowSound("assets/row.wav");
    FEHSound castSound("assets/cast.wav");
    FEHSound reelSound("assets/reel.wav");
    FEHSound failSound("assets/fail.wav");
    int rowSoundStartTime = 0;
    
    // keep running the full game until quit on main menu is clicked
    while(mainMenu.run())
    {
        /*
         * pre game loop stuff, run once each time the game is started
         */

        // Make new character and background each run to start at the correct position
        Character player(xCenter, yCenter);
        Backdrop scenery;
        LCD.Clear();

        int fishNum;
        int bait_value;
        int fish_caught[64];

        // TODO: check for save file. if exists, ask user if they want to play from it
        ifstream readSaveFile ("save.txt");
        if (readSaveFile && continueFromSave())
        {
            cout << "continuing from save file" << endl;
            // Read saved stats from save file and save to current stats
            ofstream writeCurrentStats;
            writeCurrentStats.open("CurrentStatistics.txt");
            int tempStatsArray[4];
            for (int i = 0; i < 4; i++) {
                readSaveFile >> tempStatsArray[i];
            }
            for (int i = 0; i < 4; i++) {
                writeCurrentStats << tempStatsArray[i] << "\n";
            }
            writeCurrentStats.close();

            readSaveFile >> bait_value;
            
            for (int i = 0; i<numFish; i++)
            {
                readSaveFile >> fish_caught[i];
            }
        }
        else
        {
            cout << "starting fresh run" << endl;
            // Reset current stats for new run
            ofstream writeCurrentStats;
            writeCurrentStats.open("CurrentStatistics.txt");
            for (int i = 0; i < 4; i++) {
                writeCurrentStats << "0" << "\n";
            }
            writeCurrentStats.close();

            bait_value = 1; // reset bait value to one
            for (int i = 0; i < numFish; i++)
            {
                fish_caught[i] = 0;
            }
        }
        readSaveFile.close();

        // Read in data from all stats and current stats
        ifstream readAllStats, readCurrentStats;
        readAllStats.open("AllTimeStatistics.txt");
        readCurrentStats.open("CurrentStatistics.txt");
        // Statistics - time in seconds, distance in meters
        // All Time Stats are from all runs before the current run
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

        int distance = currentStats[3];

        // currentStats[1] = 1000; // TEST COIN VALUE

        // TODO: intro cut scene?????

        // start soundtrack
        soundtrack.restart();
        int musicStartTime = time(NULL); // start timer for soundtrack

        // start timer for stats
        int startTime = time(NULL);

        /**
         * !! Main Game Loop !!
         */

        while(1)
        {
            // game logic
            refresh(&scenery, &player, &menubar);

            if (Keyboard.isPressed(KEY_C) || Keyboard.isPressed(KEY_SPACE)) {
                castSound.play();
                //Set the sprite to the first fishing image in the correct direction
                player.nextImageFish();
                refresh(&scenery, &player, &menubar);
                fishNum = -1; // why?
                int rarityIndex = 0;

                fishNum = fish(bait_value, &rarityIndex); // fish first
                darkenScreen(dark);
                if(fishReel(&rarityIndex)) // play game to cast in
                {
                    // fish was caught!
                    reelSound.play(); 
                    fish_caught[fishNum - 1]++; // KEEP TRACK OF FISH FOR LOG

                    // animations
                    Sleep(0.1);
                    // Run this six times to go through all 6 images of the hook animation (first is already drawn)
                    for (int i = 2; i <= 6; i++) 
                    {
                        player.nextImageFish();
                        refresh(&scenery, &player, &menubar);
                        Sleep(0.075);
                    }
                    if (fishNum > 0) 
                    {
                        currentStats[0]++;
                    }
                    
                    // display fish caught
                    darkenScreen(dark);
                    dispFish(fishNum, fishPics, &rarityIndex);

                    // add coins from fish
                    int coins;
                    if (rarityIndex >= 0) 
                    {
                        // Fish is worth 5*2^r coins where r is rarity index
                        coins = 5*pow(2, rarityIndex); // coin price increases exponentially with tier
                        currentStats[1] += coins;
                    }
                    player.nextImageFish();
                }
                else
                {
                    // didn't catch fish
                    failSound.play();
                    player.nextImageRight();
                    Sleep(.2); // debounce
                }
                
                //Once user clicks out of fish display, return the image to rowing
                refresh(&scenery, &player, &menubar);
            }
            //Don't bother calling function if no movement keys are pressed
            else if (Keyboard.isPressed(KEY_RIGHT) || Keyboard.isPressed(KEY_D) || Keyboard.isPressed(KEY_LEFT) || Keyboard.isPressed(KEY_A)){
                if (time(NULL) - rowSoundStartTime > .05)
                {
                    rowSound.play();
                    rowSoundStartTime = time(NULL);
                }
                move(&scenery, &player, &distance);
            }

            // draw stuff to screen
            LCD.Clear();
            scenery.Draw();
            menubar.draw();
            player.Draw();
            LCD.Update();
            Sleep(.01);

            move(&scenery, &player, &distance);

            // check to see if any of the top menu buttons are interacted with
            int buttonClicked = menubar.clicked();
            if (buttonClicked == 2 || buttonClicked == 1 || buttonClicked == 4) // Save button clicked, or button that depends on save, update current stats
            {
                LCD.SetFontScale(.5);
                LCD.SetFontColor(WHITE);
                LCD.WriteAt("saving game...", 10, 220);
                Sleep(.25); // debounce
                currentStats[2] += time(NULL) - startTime;
                ofstream writeCurrentStats;
                //Divide the distance by 10 to get a real-feeling value, then restore value in array
                int remainder = distance%10;
                distance /= 10;
                currentStats[3] = distance;
                writeCurrentStats.open("CurrentStatistics.txt");
                for (int stat : currentStats) {
                    writeCurrentStats << stat << "\n";
                }
                distance *= 10;
                distance += remainder;
                writeCurrentStats.close();

                // save file goes here
                ofstream writeSaveFile("save.txt");
                for (int i = 0; i < 4; i++)
                {
                    writeSaveFile << currentStats[i] << "\n";
                }
                writeSaveFile << bait_value << "\n";
                for (int i = 0; i < 64; i++)
                {
                    writeSaveFile << fish_caught[i] << "\n";
                }
                writeSaveFile.close();
            }
            if (buttonClicked == 1) // Quit button clicked, return to menu
            {
                break;
            }
            if (buttonClicked == 4) // Display Stats
            {
                mainMenu.showStats();

                startTime = time(NULL); // Restart start time
            }
            else if (buttonClicked == 3) // Open Fish log
            {
                currentStats[2] += time(NULL) - startTime;  //Add the current elapsed time to the stats array
                // open fish log
                darkenScreen(dark);

                openFishLog(fish_caught, fishPics, silhouettes);

                startTime = time(NULL); // Restart start time
            }
            else if (buttonClicked == 5) // Open Shop
            {
                currentStats[2] += time(NULL) - startTime;  // Add the current elapsed time to the stats array

                // open shop
                darkenScreen(dark);
                openShop(&bait_value, &currentStats[1]);
                startTime = time(NULL); // Restart start time
            }

            // TODO: check if enough time has elapsed so that music needs to be played again from the start
            if (time(NULL) - musicStartTime > soundtrackRunningTime)
            {
                soundtrack.play();
                musicStartTime = time(NULL);
            }

            // TODO: check if the player beat the game???

            Sleep(.02); // delay
        }
        soundtrack.pause();
    }
    
    // close files and do stuff before game closes
    return 0;
}

/**
 * Darkens the screen
 * @author A. Seiverth
 */
void darkenScreen(FEHImage dark)
{
    dark.Draw(0, 0);
    Sleep(.1); // debounce
}

/**
 * Clear screen and redraw background, character, and menubar
 * @author P. Duncan
 */
void refresh(Backdrop *background, Character *player, MenuBar *menubar) 
{
    LCD.Clear();
    background->Draw();
    player->Draw();
    menubar->draw();
    LCD.Update();
}

/**
 * Asks the user with two buttons if they would like to continue from the last save file
 * @author A. Seiverth
 * @return bool
 *      returns a bool true/false if the user want to continue from save file
 */
bool continueFromSave()
{
    cout << "previous save file detected" << endl;
    LCD.SetFontScale(.5);
    LCD.WriteLine("Previous Save File Detected:");
    LCD.WriteLine(" ");
    LCD.WriteLine("Continue with save file?");
    
    LCD.SetFontScale(1);
    LCD.DrawRectangle(xCenter - 80, 180, 60, 20);
    LCD.WriteAt("Yes", xCenter - 80, 180);

    LCD.DrawRectangle(xCenter + 20, 180, 60, 20);
    LCD.WriteAt("No", xCenter + 20, 180);

    int x, y;
    while (1)
    {
        while(!LCD.Touch(&x, &y)); // wait until the screen is touched and determine where it is touched
        if (y >= 180 && y <= 200)
        {
            if (x >= xCenter - 80 && x <= xCenter - 20)
            {
                return true;
            }
            else if (x >= xCenter + 20 && x <= xCenter + 80)
            {
                return false;
            }
        }
    }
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
 * @author P. Duncan
 * @author A. Seiverth
 * @param int
 *      An int that contains the current bait level
 * @param int*
 *      An pointer to an int representing the rarityIndex of the fish attempting to be caught. Will calculated set in function
 */
int fish (int bait_level, int *rarityIndex) 
{
    const float maxNum = 32767; // max number that random function generates
    int fishNum = -1; // default is no fish caught
    int randNum = Random.RandInt(); // Random int [0, 32767]

    Sleep(randNum/maxNum*10.); // you gotta fish for a little bit before you can catch smth (max 10 secs)

    if (randNum <= .95*(float)maxNum)
    {
        // smth was caught, let's fish
        fishNum = 16 * bait_level * pow((randNum / 32768.0), 2) + 1; // function to return random number of fish
        cout << fishNum << endl;
    }

    // Find rarity index of fish caught
    // Increment rarityIndex until it is the index for the rarest category the fish number satisfies
    while (*rarityIndex < numTiers && fishNum > fishAtTier[*rarityIndex]) 
    {
        (*rarityIndex)++;
    }

    return fishNum;
}

/**
 * Display the "You caught a fish message"
 * @author P. Duncan
 * @author A. Seiverth
 * @param int
 *      An int representing the fish number that can potentially be caught
 * @param FEHImage*
 *      A pointer to array of FEHImage objects that hold the pictures of fish
 * @param int*
 *      An pointer to an int representing the rarityIndex of the fish attempting to be caught
 */
void dispFish(int fishNum, FEHImage *fishPics, int *rarityIndex) 
{
    FEHImage message;
    int trash, maxNum = 32767;
    message.Open("assets/DisplayMessage.png");
    message.Draw(56, 40);
    LCD.SetFontScale(0.5);
    LCD.SetFontColor(WHITE);
    
    if (fishNum > 0) 
    {   
        //Convert floats of length and weight to only have 3 digits and a decimal point
        //Length: [10, 45]      Weight: [1.5, 15]
        string length = to_string(Random.RandInt()/(maxNum/35.0) + 10), weight = to_string(Random.RandInt()/(maxNum/13.5) + 1.5);
        length = length.substr(0, 4);
        weight = weight.substr(0, 4);

        fishPics[fishNum - 1].Draw(89, 88);
        LCD.WriteAt(fishNames[fishNum-1], 175, 83);
        LCD.WriteAt(length, 205, 106);
        LCD.WriteAt(weight, 205, 122);
        LCD.SetFontColor(fishRarityColors[*rarityIndex]);
        LCD.WriteAt(fishRarity[*rarityIndex], 205, 137);
        LCD.SetFontColor(WHITE);
    } 
    else 
    {
        LCD.WriteAt("Nothing!", 183, 83);
        LCD.WriteAt("0.00", 205, 106);
        LCD.WriteAt("0.00", 205, 122);
        LCD.WriteAt("Chud", 205, 137);
    }
    LCD.WriteAt("Click anywhere to return to game", 62, 180);
    LCD.Update();
    while (!(LCD.Touch(&trash, &trash) || Keyboard.isPressed(KEY_SPACE))) {}
}

/**
 * Does a fishing mini game to determine if player catches fish. Difficulty changes based on fish tier
 * @author A. Seiverth
 * @param int*
 *      An pointer to an int representing the rarityIndex of the fish attempting to be caught
 * @return bool
 *      A bool representing if the fish was caught (true for yes, false for no)
 */
bool fishReel(int *rarityIndex)
{
    const int redWidth = 100;
    const int height = 20;
    const int barY = yCenter - height / 2;
    int yellowWidth[] = {60, 50, 36, 24, 12, 10, 6};
    int greenWidth[] = {40, 36, 30, 20, 10, 4, 2};
    int barX = xCenter - redWidth/2;
    
    cout << "rarity index: " << *rarityIndex << endl;

    LCD.SetFontScale(.5);
    LCD.SetFontColor(WHITE);
    LCD.WriteAt("Press Space on Green to Catch", 75, 200);

    for (int i = 0; i < 4; i++) // bar back and forth n/2 times
    {
        if (barX < xCenter) // move right
        {
            while (barX != xCenter + redWidth/2 - 1)
            {
                barX++;

                LCD.SetFontColor(RED);
                LCD.FillRectangle(xCenter - redWidth/2, barY, redWidth, height);
                LCD.SetFontColor(YELLOW);
                LCD.FillRectangle(xCenter - yellowWidth[*rarityIndex]/2, barY, yellowWidth[*rarityIndex], height);
                LCD.SetFontColor(GREEN);
                LCD.FillRectangle(xCenter - greenWidth[*rarityIndex]/2, barY, greenWidth[*rarityIndex], height);
                LCD.SetFontColor(SLATEGRAY);
                LCD.FillRectangle(barX, barY, 1, height);

                if (Keyboard.isPressed(KEY_SPACE))
                {
                    if (barX <= xCenter + greenWidth[*rarityIndex]/2 && barX >= xCenter - greenWidth[*rarityIndex]/2)
                    {
                        // caught
                        return true;
                    }
                    else if (barX <= xCenter + yellowWidth[*rarityIndex]/2 && barX >= xCenter - yellowWidth[*rarityIndex]/2)
                    {
                        // 50-50 chance you catch the fish
                        if (Random.RandInt() > 16383)
                        {
                            return true;
                        }
                        else
                        {
                            return false;
                        }
                    }
                    else
                    {
                        return false;
                    }
                }

                Sleep(.01);
            }
        }
        else if (barX > xCenter) // move left
        {
            while (barX != xCenter - redWidth/2)
            {
                barX--;

                LCD.SetFontColor(RED);
                LCD.FillRectangle(xCenter - redWidth/2, barY, redWidth, height);
                LCD.SetFontColor(YELLOW);
                LCD.FillRectangle(xCenter - yellowWidth[*rarityIndex]/2, barY, yellowWidth[*rarityIndex], height);
                LCD.SetFontColor(GREEN);
                LCD.FillRectangle(xCenter - greenWidth[*rarityIndex]/2, barY, greenWidth[*rarityIndex], height);
                LCD.SetFontColor(SLATEGRAY);
                LCD.FillRectangle(barX, barY, 1, height);

                if (Keyboard.isPressed(KEY_SPACE))
                {
                    if (barX <= xCenter + greenWidth[*rarityIndex]/2 && barX >= xCenter - greenWidth[*rarityIndex]/2)
                    {
                        // caught
                        return true;
                    }
                    else if (barX <= xCenter + yellowWidth[*rarityIndex]/2 && barX >= xCenter - yellowWidth[*rarityIndex]/2)
                    {
                        // 50-50 chance you catch the fish
                        if (Random.RandInt() > 16383)
                        {
                            return true;
                        }
                        else
                        {
                            return false;
                        }
                    }
                    else
                    {
                        return false;
                    }
                }

                Sleep(.01);
            }
        }
    }

    return false;
}

/**
 * Opens the shop gui and completes purchases
 * @author A. Seiverth
 * @param int *
 *      A pointer to the int containing the value of the bait factor
 * @param int *
 *      A pointer to the int containing the coin wallet of the player
 */
void openShop(int *bait_level, int *coins)
{
    const int bait_price[] = {0, 100, 500, 10000};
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
        int guiStartX = xCenter - width/2;
        int guiStartY = yCenter - height/2;
        gui[*bait_level - 1].Draw(guiStartX, guiStartY); // shop the appropriate shop menu
        LCD.SetFontScale(.5);
        LCD.WriteAt(*coins, guiStartX + 42, guiStartY + 27); // write coin balance to screen

        int x, y;
        while(!LCD.Touch(&x, &y)); // wait until the screen is touched and determine where it is touched
        if (x >= guiStartX + 133 && x <= guiStartX + 176)
        {
            if (y >= guiStartY + 68 && y <= guiStartY + 91) // uncommon bait
                to_buy = 2;
            else if (y >= guiStartY + 104 && y <= guiStartY + 127) // rare bait
               to_buy = 3;
            else if (y >= guiStartY + 141 && y <= guiStartY + 164) // master bait
                to_buy = 4;
            else // if none of the buttons clicked, skip the purchase logic
                continue;

            // make sure it isn't unlocked, then do purchase
            if (*bait_level < to_buy)
            {
                if (*coins >= bait_price[to_buy - 1])
                {
                    // buy
                    *coins -= bait_price[to_buy - 1];
                    *bait_level = to_buy;
                }
            } 
        }
        // close shop
        else if (x >= guiStartX + 61 && x <= guiStartX + 135 && y >= guiStartY + 179 && y <= guiStartY + 192)
            break;
    }
}

/**
 * Opens the fish log gui and displays fish caught. allows for browsing between pages
 * @author A. Seiverth
 * @param int []
 *      Array of number of each fish caught
 * @param int *
 *      A pointer to the array of fish image objects
 * @param int *
 *      A pointer to the array of fish silhouettes image objects
 */
void openFishLog(int fish_caught[], FEHImage *fishPics, FEHImage *silhouettes)
{
    int x, y;
    bool touched = false;
    int page = 0;

    const int fishStartX = 40;

    for (int i = 0; i<64; i++)
    {
        if (fish_caught[i] > 0)
        {
            cout << " fish " << i+1 << " has been caught" << endl;
        }
    }

    // run the fish log until exit button(s) clicked
    while(true)
    {
        // draw the page
        silhouettes[page].Draw(0, 0);
        
        // draw the appropriate caught fish
        int fish = page*16;
        for (int row = 0; row < 4; row++)
        {
            for (int column = 0; column < 4; column ++)
            {
                if (fish_caught[fish] > 0)
                    fishPics[fish].Draw(fishStartX + column*60, row*60);
                fish++;
            }
        }

        if (touched) // debounce
        {
            Sleep(.25);
            touched = false;
        }
        // sense button input
        while(!LCD.Touch(&x, &y)); // wait until the screen is touched
        if (y >= 208 && y<=223)
        {
            if (x >= 5 && x <= 34) // left button
            {
                if (page == 0)
                    break;
                else
                    page--;
                touched = true; // enable debounce
            }
            else if (x >= 285 && x <= 314) // right button
            {
                if (page == 3)
                    break;
                else
                    page++;
                touched = true; // enable debounce
            }
        }    
    }    
}
