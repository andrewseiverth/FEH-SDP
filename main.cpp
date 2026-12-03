#include <FEHLCD.h>
#include <FEHUtility.h>
#include <FEHImages.h>
#include <Menu.h>

using namespace std;

class MenuBar
{
    public:
        FEHImage menu;
        FEHImage save;
        FEHImage log;
        FEHImage stats;
        FEHImage shop;

        MenuBar();
        void drawMenuBar(void);
        int clicked();

    private:
        int x, y;
};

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

MenuBar::MenuBar()
{
    menu.Open("assets/icons/menu.png");
    save.Open("assets/icons/save.png");
    log.Open("assets/icons/hook.png");
    stats.Open("assets/icons/stats.png");
    shop.Open("assets/icons/dollar.png");

    menu.Close();
    save.Close();
    log.Close();
    stats.Close();
    shop.Close();
}

void MenuBar::drawMenuBar(void)
{
    menu.Draw(1, 1);
    save.Draw(16, 1);
    log.Draw(32, 1);
    stats.Draw(48, 1);
    shop.Draw(64, 1);
}

int MenuBar::clicked()
{
    if (LCD.Touch(&x, &y))
    {
        if (y >= 1 && y <= 14)
        {
            if (x>= 1 && x <= 14)
            {
                return 1;
            }
            else if (x>= 16 && x <= 30)
            {
                // save
                cout << "save clicked" << endl;
                return 2;
            }
            else if (x>= 32 && x <= 46)
            {
                // open fish log
                cout << "fish log clicked" << endl;
                return 3;
            }
            else if (x>= 48 && x <= 62)
            {
                // open stats
                cout << "stats clicked" << endl;
                return 4;
            }
            else if (x>= 64 && x <= 76)
            {
                // open shop
                cout << "shop clicked" << endl;
                return 5;
            }
        }
    }

    return 0; // have to return something (no button clicked)
}