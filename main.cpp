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
        const int buttonHeight = 142;
        int buttonStartX;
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

    // wait until back button is clicked
    cout << "Waiting for back button press" << endl;
    int x, y;
    while (1) // keep sensing clicks until correct is found 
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