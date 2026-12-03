#include "MenuBar.h"
#include <FEHImages.h>

using namespace std;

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