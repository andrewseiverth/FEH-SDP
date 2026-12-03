#include <FEHLCD.h>
#include <FEHUtility.h>
#include <FEHImages.h>
#include <Menu.h>
#include <MenuBar.h>

using namespace std;

// prototypes
void darkenScreen(FEHImage darken);

int main(void)
{
    // run once
    // load assets
    Menu mainMenu;
    
    FEHImage background;
    background.Open("assets/landscape.png");
    background.Close();

    FEHImage dark;
    dark.Open("assets/darken.png");
    dark.Close();

    MenuBar menubar;

    int x, y;

    while(mainMenu.run())
    {
        // pre game loop stuff, run once
        Sleep(.1); // debounce
        LCD.Clear();

        while(1)
        {
            // game logic

            // draw stuff to screen
            background.Draw(0, 0);
            menubar.drawMenuBar();
            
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
                darkenScreen(dark);

                // wait until closed (probably in individual function)
                while(!LCD.Touch(&x, &y)); // wait until the screen is touched
                Sleep(.1); // debounce
            }

            Sleep(.05);
            LCD.Clear();
        }
    }
    
    return 0;
}

void darkenScreen(FEHImage darken)
{
    darken.Draw(0, 0);
    Sleep(.1); // debounce
}