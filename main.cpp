#include <FEHLCD.h>
#include <FEHImages.h> 
#include <FEHKeyboard.h>
#include <FEHUtility.h>

// screen size is 320 x 240
// coordinates for center of the screen
const int xCenter = 159;
const int yCenter = 119;

int main(void)
{
    FEHImage menuBackground;
    menuBackground.Open("assets/temp-menu-background.png");
    // Draw background (top left corner)
    int x = 0, y = 0;
    menuBackground.Draw(0, 0);
    // Close the image
    menuBackground.Close(); 

    // declare StickGuy class
    // automatically draws it to the center of the screen (as of now)
    while(1)
    {
        // game logic

        Sleep(.01);
    }
    return 0;
}