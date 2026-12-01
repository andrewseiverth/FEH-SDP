#include <FEHLCD.h>
#include <FEHImages.h> 
#include <FEHUtility.h>
#include <String>

using namespace std;

// screen size is 320 x 240
// coordinates for center of the screen
const int xCenter = 159;
const int yCenter = 119;

class Menu
{
    public:
        Menu();
        bool run(void);
    private:
        const int buttonWidth = 112;
        const int buttonHeight = 140;
        int buttonStart;
        int buttonPressed;
        FEHImage background;
        FEHImage logo;
        FEHImage buttons;
        void draw(void);
        int senseInput(void);
};

int main(void)
{
    Menu mainMenu;

    while(mainMenu.run())
    {
        // pre game loop stuff
        LCD.Clear();
        LCD.SetBackgroundColor(BLUE);
        LCD.WriteLine("Game Starting...");

        while(1)
        {
            // game logic
            LCD.Update();
            Sleep(.01);
        }
    }
    
    return 0;
}

Menu::Menu()
{
    // pre load images
    background.Open("assets/menuBackground.png");
    background.Close();     // Close the image

    logo.Open("assets/logo.png");
    logo.Close();     // Close the image

    buttons.Open("assets/MenuButtons.png");
    buttons.Close();     // Close the image
}

bool Menu::run()
{
    draw();
    buttonPressed = senseInput();

    string toPrint = "Button " + to_string(buttonPressed) + " pressed";

    LCD.WriteLine(toPrint);

    Sleep(2);

    if (buttonPressed == 1)
    {
        // play game
        return true;
    }
    else if (buttonPressed == 2)
    {
        // stats menu 
        return true;
    }
    else if (buttonPressed == 3)
    {
        // controls menu
        return true;
    }
    else if (buttonPressed == 4)
    {
        // credits menu
        return true;
    }
    else if (buttonPressed == 5)
    {
        // quit game
        return false;
    }
    
}

void Menu::draw()
{
    buttonStart = xCenter - buttonWidth/2;
    // draw the background
    background.Draw(0, 0);

    // draw logo
    logo.Draw(xCenter - 60, 10);

    // draw buttons w/ text
    buttons.Draw(xCenter - 55, 90);
}

int Menu::senseInput()
{
    int x, y;

    while(true) // don't just stop at the first click if it doesn't touch a button
    {
        while(!LCD.Touch(&x, &y)); // wait until the screen is touched

        // where as it touched?
        if (x >= buttonStart && x<=buttonStart+buttonWidth)
        {
            if (y >= 104 && y <= 129)
            {
                return 1;
            }
            else if (y >= 133 && y <= 153)
            {
                return 2;
            }
            else if (y >= 157 && y <= 185)
            {
                return 3;
            }
            else if (y >= 190 && y <= 214)
            {
                return 4;
            }
            else if (y >= 218 && y <= 243)
            {
                return 5;
            }
        }
    }
}