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
        const int buttonWidth = 60;
        const int buttonHeight = 20;
        int buttonStart;
        int buttonPressed;
        FEHImage background;
        FEHImage logo;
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
    else if (buttonPressed == 4)
    {
        // quit game
        return false;
    }
    else if (buttonPressed == 2)
    {
        // stats menu 
    }
    else if (buttonPressed == 3)
    {
        // credits menu
    }
    
}

void Menu::draw()
{
    buttonStart = xCenter - buttonWidth/2;
    // draw the background
    background.Draw(0, 0);

    // draw logo
    logo.Draw(xCenter - 50, 10);

    // draw buttons w/ text
    LCD.DrawRectangle(buttonStart, 100, buttonWidth, buttonHeight); // store button locations in array??
    LCD.WriteAt("Play", buttonStart, 100);

    LCD.DrawRectangle(buttonStart, 130, buttonWidth, buttonHeight);
    LCD.WriteAt("Statistics", buttonStart, 130);

    LCD.DrawRectangle(buttonStart, 160, buttonWidth, buttonHeight);
    LCD.WriteAt("Credits", buttonStart, 160);

    LCD.DrawRectangle(buttonStart, 190, buttonWidth, buttonHeight);
    LCD.WriteAt("Quit", buttonStart, 190);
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
            if (y >= 100 && y <= 100 + buttonHeight)
            {
                return 1;
            }
            else if (y >= 130 && y <= 130 + buttonHeight)
            {
                return 2;
            }
            else if (y >= 160 && y <= 160 + buttonHeight)
            {
                return 3;
            }
            else if (y >= 190 && y <= 190 + buttonHeight)
            {
                return 4;
            }
        }
    }
}