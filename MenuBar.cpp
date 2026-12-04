#include "MenuBar.h"
#include <FEHImages.h>
#include <FEHSound.h>

using namespace std;

FEHSound interactSound2("assets/interact.wav");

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
                interactSound2.play(); // play little sound effect after button is pressed
                return 1;
            }
            else if (x>= 16 && x <= 30)
            {
                // save
                interactSound2.play(); // play little sound effect after button is pressed
                cout << "save clicked" << endl;
                return 2;
            }
            else if (x>= 32 && x <= 46)
            {
                // open fish log
                interactSound2.play(); // play little sound effect after button is pressed
                cout << "fish log clicked" << endl;
                return 3;
            }
            else if (x>= 48 && x <= 62)
            {
                // open stats
                interactSound2.play(); // play little sound effect after button is pressed
                cout << "stats clicked" << endl;
                return 4;
            }
            else if (x>= 64 && x <= 76)
            {
                // open shop
                interactSound2.play(); // play little sound effect after button is pressed
                cout << "shop clicked" << endl;
                return 5;
            }
        }
    }

    return 0; // have to return something (no button clicked)
}