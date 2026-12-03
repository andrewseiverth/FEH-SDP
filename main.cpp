#include <FEHLCD.h>
#include <FEHUtility.h>
#include <FEHImages.h>
#include <Menu.h>

class Icons
{
    public:
        FEHImage menu;
        FEHImage save;
        FEHImage log;
        FEHImage stats;
        FEHImage shop;

        void drawIcons(void);
        void loadIcons(void);
        //bool clicked(void);

    private:

};

int main(void)
{
    // run once
    Menu mainMenu;
    
    FEHImage background;
    background.Open("assets/landscape.png");
    background.Close();

    FEHImage darken;
    darken.Open("assets/darken.png");
    darken.Close();

    Icons menubar;

    while(mainMenu.run())
    {
        // pre game loop stuff, run once
        Sleep(.1); // debounce
        LCD.Clear();

        menubar.loadIcons();

        int x, y;

        while(1)
        {
            // game logic

            // draw stuff to screen
            background.Draw(0, 0);
            menubar.drawIcons();

            // touch logic will be moved into function/method and is not complete
            if (LCD.Touch(&x, &y))
            {
                darken.Draw(0, 0);
                Sleep(.1); // debounce
                if (y >= 1 && y <= 14)
                {
                    if ( x>= 1 && x <= 14)
                    {
                        break;
                    }
                }
                while(!LCD.Touch(&x, &y)); // wait until the screen is touched
                Sleep(.1); // debounce
            }

            Sleep(.05);
            LCD.Clear();
        }
    }
    
    return 0;
}

void Icons::loadIcons(void)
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

void Icons::drawIcons(void)
{
    menu.Draw(1, 1);
    save.Draw(16, 1);
    log.Draw(32, 1);
    stats.Draw(48, 1);
    shop.Draw(64, 1);
}