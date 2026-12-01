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

        void showStats(void);
        void showInstructions(void);
        void showCredits(void);
        void backButton(void);
};

int main(void)
{
    Menu mainMenu;

    while(mainMenu.run())
    {
        // pre game loop stuff
        LCD.Clear();
        LCD.SetBackgroundColor(BLUE);
        LCD.WriteLine("Play game here");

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
    while(1)
    {
        draw();
        buttonPressed = senseInput();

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

void Menu::showStats(void)
{
    LCD.Clear();
    LCD.WriteLine("Statistics");

    backButton();
}

void Menu::showInstructions(void)
{
    LCD.Clear();
    LCD.WriteLine("Controls");

    backButton();
}

void Menu::showCredits(void)
{
    LCD.Clear();
    LCD.WriteLine("Credits");

    backButton();
}

void Menu::backButton(void)
{
    // draw back button
    LCD.DrawRectangle(20, 200, 80, 20);
    LCD.WriteAt("Back", 20, 200);

    cout << "Waiting for back button press" << endl;
    int x, y;
    LCD.Touch(&x, &y);
    while (1)
    {
        while(!(LCD.Touch(&x, &y))); // wait until the screen is touched
        if (x >= 20 && x<= 100 && y >= 200 && y <= 220)
        {
            // button was clicked
            cout << "Button was clicked!" << endl;
            break;
        }
    }
}