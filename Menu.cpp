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

bool Menu::run()
{
    // play background music
    FEHSound backgroundMusic("assets/menu/music.wav");
    backgroundMusic.play();

    while(1) // keep redrawing menu until exit out
    {
        showMain();
        buttonPressed = senseInput();
        interactSound.play();

        cout << "Button " << buttonPressed << " was pressed." << endl;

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
        else if (buttonPressed == 5)
        {
            // quit game
            return false;
        }

        LCD.Clear();
    }
}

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

void Menu::showStats(void)
{
    // dummy stat values
    int fish_temp = 12;
    int coins_temp = 112;
    int distance_temp = 1200;

    LCD.Clear();
    LCD.Write("Statistics\n");
    LCD.SetFontScale(.5);

    LCD.Write("\nFish Caught: ");
    LCD.Write(fish_temp);
    LCD.Write("\nCoins Collected: ");
    LCD.Write(coins_temp);
    LCD.Write("\nDistance Traveled: ");
    LCD.WriteLine(distance_temp);

    backButton();
}

void Menu::showInstructions(void)
{
    LCD.Clear();
    LCD.WriteLine("Controls");

    LCD.SetFontScale(.5);
    LCD.WriteLine(" ");
    LCD.WriteLine("Fish your way to freedom or collect all fish! Sell your fish in the shop to buy bait and better rods to increase your chances of catching better fish!");
    LCD.WriteLine(" ");
    LCD.WriteLine("WASD or arrow keys to move");
    LCD.WriteLine("C to cast your rod");
    LCD.WriteLine("E to interact with shop/items");

    backButton();
}

void Menu::showCredits(void)
{
    LCD.Clear();
    LCD.WriteLine("Credits");

    LCD.SetFontScale(.5);
    LCD.WriteLine(" ");
    LCD.WriteLine("Final Project for FEH. Developed by Andrew Seiverth and Preston Duncan.");
    LCD.WriteLine(" ");
    LCD.WriteLine("Generative AI assisted in the creation of some UI elements.");

    backButton();
}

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
        while(!(LCD.Touch(&x, &y))); // wait until the screen is touched
        if (x >= 10 && x<= 90 && y >= 210 && y <= 230)
        {
            // button was clicked
            cout << "Button was clicked!" << endl;
            break;
        }
    }

    interactSound.play();
}