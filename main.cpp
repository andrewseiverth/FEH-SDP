#include <FEHLCD.h>
#include <FEHImages.h> 
#include <FEHUtility.h>
#include <Menu.h>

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