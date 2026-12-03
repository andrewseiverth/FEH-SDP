#include <FEHLCD.h>
#include <FEHUtility.h>
#include <FEHImages.h>
#include <Menu.h>

using namespace std;

class DarkenScreen
{
    public:
        DarkenScreen();
        void darken(void);
    private:
        FEHImage Darken;
        int x, y;
};

class Icons
{
    public:
        FEHImage menu;
        FEHImage save;
        FEHImage log;
        FEHImage stats;
        FEHImage shop;

        void drawIcons(void);
        void loadIcons(DarkenScreen);
        bool clicked();

    private:
        int x, y;
        DarkenScreen darken;

};

void myFunction(void)
{
    cout << "hi" << endl;
}

int main(void)
{
    // run once
    Menu mainMenu;
    
    FEHImage background;
    background.Open("assets/landscape.png");
    background.Close();

    DarkenScreen darken;

    Icons menubar;

    while(mainMenu.run())
    {
        // pre game loop stuff, run once
        Sleep(.1); // debounce
        LCD.Clear();

        menubar.loadIcons(darken);

        

        while(1)
        {
            // game logic

            // draw stuff to screen
            background.Draw(0, 0);
            menubar.drawIcons();
            
            if(menubar.clicked()) // quit button clicked
            {
                break;
            }

            // touch logic will be moved into function/method and is not complete

            Sleep(.05);
            LCD.Clear();
        }
    }
    
    return 0;
}

void Icons::loadIcons(DarkenScreen input)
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

    darken = input;
}

void Icons::drawIcons(void)
{
    menu.Draw(1, 1);
    save.Draw(16, 1);
    log.Draw(32, 1);
    stats.Draw(48, 1);
    shop.Draw(64, 1);
}

bool Icons::clicked()
{
    if (LCD.Touch(&x, &y))
    {
        if (y >= 1 && y <= 14)
        {
            if (x>= 1 && x <= 14)
            {
                return true;
            }
            else if (x>= 16 && x <= 30)
            {
                // save
                cout << "save clicked" << endl;

                darken.darken();
                while(!LCD.Touch(&x, &y)); // wait until the screen is touched
                Sleep(.1); // debounce
            }
            else if (x>= 32 && x <= 46)
            {
                // open fish log
                cout << "fish log clicked" << endl;

                darken.darken();
                while(!LCD.Touch(&x, &y)); // wait until the screen is touched
                Sleep(.1); // debounce
            }
            else if (x>= 48 && x <= 62)
            {
                // open stats
                cout << "stats clicked" << endl;

                darken.darken();
                while(!LCD.Touch(&x, &y)); // wait until the screen is touched
                Sleep(.1); // debounce
            }
            else if (x>= 64 && x <= 76)
            {
                // open shop
                cout << "shop clicked" << endl;

                darken.darken();
                while(!LCD.Touch(&x, &y)); // wait until the screen is touched
                Sleep(.1); // debounce
            }

            return false; // quit not clicked
        }
    }
}

void darkenScreen(FEHImage darken)
{
    darken.Draw(0, 0);
    Sleep(.1); // debounce
}

DarkenScreen::DarkenScreen()
{
    Darken.Open("assets/darken.png");
    Darken.Close();
}

void DarkenScreen::darken()
{
    Darken.Draw(0, 0);
    Sleep(.1); // debounce
}