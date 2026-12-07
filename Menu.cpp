/**
 * Class to handle main menu of game
 * @author A. Seiverth
 * SDP Documentation Referenced
 */

#include "Menu.h"
#include <FEHLCD.h>
#include <FEHImages.h>
#include <FEHSound.h>

using namespace std;

// screen size is 320 x 240
// coordinates for center of the screen
const int xCenter = 159;
const int yCenter = 119;

FEHSound interactSound("assets/interact.wav");

/**
 * Constructor Function
 * Loads image files that will be used in menu
 * @author A. Seiverth
 */
Menu::Menu()
{
    // pre load images
    background.Open("assets/menu/background.png");
    background.Close();     // Close the image

    logo.Open("assets/menu/logo.png");
    logo.Close();     // Close the image

    buttons.Open("assets/menu/buttons.png");
    buttons.Close();     // Close the image
}

/**
 * Handles the logic and control of the menu.
 * @author A. Seiverth
 * @return Returns bool. True if game is to continue, false if it should end.
 */
bool Menu::run()
{
    int buttonPressed;
    
    // play background music
    FEHSound backgroundMusic("assets/menu/music.wav");
    backgroundMusic.play();

    int allTimeStats[6]; //allFishCaught, allCoins, avgTime, numRuns, mostDistance, leastDistance
    int currentStats[4]; //fishCaught, coins, timeTaken, distance
    ifstream readAllStats, readCurrentStats;
    readAllStats.open("AllTimeStatistics.txt");
    readCurrentStats.open("CurrentStatistics.txt");
    //Get the values from the stats files and store them in the arrays
    for (int i = 0; i < 6; i++) {
        readAllStats >> allTimeStats[i];
    }
    for (int i = 0; i < 4; i++) {
        readCurrentStats >> currentStats[i];
    }
    readAllStats.close();
    readCurrentStats.close();

    allTimeStats[0] += currentStats[0];
    allTimeStats[1] += currentStats[1];

    if (allTimeStats[3] > -1) {
        allTimeStats[2] = (allTimeStats[2]*(allTimeStats[3]) + currentStats[2])/(allTimeStats[3]+1);
    }

    allTimeStats[3]++;
    if (currentStats[3] > allTimeStats[4]) {
        allTimeStats[4] = currentStats[3];
    }
    if (currentStats[3] < allTimeStats[5] || allTimeStats[5] == 0) {
        allTimeStats[5] = currentStats[3];
    }

    cout << "\nNew All Stats:\n";
    for (int stat : allTimeStats) {
        cout << stat << "\n";
    }

    ofstream writeAllTimeStats, writeCurrentStats;
    writeAllTimeStats.open("AllTimeStatistics.txt");
    writeCurrentStats.open("CurrentStatistics.txt");
    for (int stat : allTimeStats) {
        writeAllTimeStats << stat << "\n";
    }
    for (int stat : currentStats) {
        writeCurrentStats << 0 << "\n";
    }
    writeCurrentStats.close();
    writeAllTimeStats.close();

    while(1) // keep redrawing menu until exit out
    {
        LCD.SetBackgroundColor(BLACK);
        LCD.SetFontColor(WHITE);
        LCD.SetFontScale(1.0);
        showMain(); // show 
        buttonPressed = senseInput(); // wait for a button to be pressed
        interactSound.play(); // play little sound effect after button is pressed

        cout << "Button " << buttonPressed << " was pressed." << endl;

        // do what the button says
        if (buttonPressed == 1)
        {
            // play game
            return true;
        }
        else if (buttonPressed == 2)
        {
            showStats();
        }
        else if (buttonPressed == 3)
        {
            // controls menu
            showInstructions();
        }
        else if (buttonPressed == 4)
        {
            // credits menu
            showCredits();
        }
        else if (buttonPressed == 5) // quit game. Update All Time Stats using Current Stats
        {
            return false;
        }

        LCD.Clear(); // clear screen before menu is redrawn
    }
}

/**
 * Displays the background, logo, and buttons of the main menu
 * @author A. Seiverth
 */

void Menu::showMain()
{
    buttonStartX = xCenter - buttonWidth/2;
    // draw the background
    background.Draw(0, 0);

    // draw logo
    logo.Draw(xCenter - 60, 10);

    // draw buttons w/ text
    buttons.Draw(buttonStartX, 90);
}

/**
 * Waits until a button is pressed and determines which one is pressed
 * @author A. Seiverth
 * @return Returns an int 1-5 for which button is clicked (1 is highest on screen/play, 5 lowest/quit)
 */
int Menu::senseInput()
{
    int x, y;

    while(true) // don't just stop at the first click if it doesn't touch a button
    {
        while(!LCD.Touch(&x, &y)); // wait until the screen is touched

        // where as it touched?
        if (x >= buttonStartX && x <= buttonStartX + buttonWidth)
        {
            if (y >= 90 && y <= 115)
            {
                return 1;
            }
            else if (y >= 119 && y <= 140)
            {
                return 2;
            }
            else if (y >= 144 && y <= 172)
            {
                return 3;
            }
            else if (y >= 176 && y <= 201)
            {
                return 4;
            }
            else if (y >= 205 && y <= 231)
            {
                return 5;
            }
        }
    }
}

/**
 * Shows the statistics menu
 * @author P. Duncan
 */
void Menu::showStats(void)
{
    //Statistics - time in seconds, distance in meters
    int allTimeStats[6]; //allFishCaught, allCoins, avgTime, numRuns, mostDistance, leastDistance
    int currentStats[4]; //fishCaught, coins, timeTaken, distance
    
    //Starting coordinate to print stat value, and how far down to change
    int x = 200, y = 50, dy = 14;

    //Get the values from the stats files and store them in the arrays
    ifstream readAllStats, readCurrentStats;
    readAllStats.open("AllTimeStatistics.txt");
    readCurrentStats.open("CurrentStatistics.txt");
    for (int i = 0; i < 6; i++) {
        readAllStats >> allTimeStats[i];
    }
    for (int i = 0; i < 4; i++) {
        readCurrentStats >> currentStats[i];
    }

    LCD.SetFontScale(0.5);
    LCD.SetFontColor(BLACK);
    FEHImage StatsBackground;
    //Open the Statistics Background on which to print the stats from arrays
    StatsBackground.Open("assets/Statistics.png");
    StatsBackground.Draw(0, 0);

    for (int i = 0; i < 6; i++) {
        LCD.WriteAt(allTimeStats[i], x, y);
        y += dy;
        LCD.Update();
    }

    y = 156;

    for (int i = 0; i < 4; i++) {
        LCD.WriteAt(currentStats[i], x, y);
        y += dy;
        LCD.Update();
    }

    backStatsButton();
    readAllStats.close();
    readCurrentStats.close();
    StatsBackground.Close();
}

/**
 * Shows the instructions menu
 * @author A. Seiverth
 */
void Menu::showInstructions(void)
{
    LCD.Clear();
    LCD.SetFontColor(WHITE);
    LCD.WriteLine("Controls");

    LCD.SetFontScale(.5);
    LCD.WriteLine(" ");
    LCD.WriteLine("Fish your way to freedom or collect all fish! Sell your fish in the shop to buy bait and better rods to increase your chances of catching better fish!");
    LCD.WriteLine(" ");
    LCD.WriteLine("WASD or arrow keys to move");
    LCD.WriteLine("C or SPACE to cast your rod");
    LCD.WriteLine("Click on the buttons to quit the current run and return to menu, save, open fish log, open stats, and open shop");

    backButton();
}

/**
 * Shows the credits menu
 * @author A. Seiverth
 */
void Menu::showCredits(void)
{
    LCD.Clear();
    LCD.SetFontColor(WHITE);
    LCD.WriteLine("Credits");

    LCD.SetFontScale(.5);
    LCD.WriteLine(" ");
    LCD.WriteLine("Final Project for FEH. Developed by Andrew Seiverth and Preston Duncan.");
    LCD.WriteLine(" ");
    LCD.WriteLine("Not all assets our our own. Generative AI assisted in the creation of some UI elements. A full credit list can be found on the website.");

    backButton();
}

/**
 * Creates a back button that can be used to return to the main menu
 * @author A. Seiverth
 */
void Menu::backButton(void)
{
    // draw back button
    LCD.DrawRectangle(10, 210, 80, 20);
    LCD.SetFontScale(1.0);
    LCD.WriteAt("Back", 25, 210);

    // wait until back button is clicked
    cout << "Waiting for back button press" << endl;
    int x, y;
    while (1) // keep sensing clicks until correct is found 
    {
        while(!LCD.Touch(&x, &y)); // wait until the screen is touched
        if (x >= 10 && x<= 90 && y >= 210 && y <= 230)
        {
            // button was clicked
            cout << "Button was clicked!" << endl;
            while(LCD.Touch(&x, &y)) {};
            break;
        }
    }

    interactSound.play();
}

/**
 * Creates a back button that can be used to return to the main menu
 * @author P. Duncan
 */
void Menu::backStatsButton(void)
{
    //Back button is approx 80x20 rectangle with top left corner (xCenter-40, 215)
    
    // wait until back button is clicked
    cout << "Waiting for back button press" << endl;
    int x, y;
    while (1) // keep sensing clicks until correct is found 
    {
        while(!LCD.Touch(&x, &y)); // wait until the screen is touched
        if (x >= xCenter-40 && x<= xCenter+40 && y >= 215 && y <= 235)
        {
            // button was clicked
            cout << "Button was clicked!" << endl;
            //Wait until button is let go of (so that quit doesn't automatically get hit)
            while(LCD.Touch(&x, &y)) {};
            break;
        }
    }

    interactSound.play();
}