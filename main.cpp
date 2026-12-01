#include <FEHLCD.h>
#include <FEHImages.h> 
#include <FEHKeyboard.h>
#include <FEHUtility.h>

// screen size is 320 x 240
// coordinates for center of the screen
const int xCenter = 159;
const int yCenter = 119;

const int buttonWidth = 60;
const int buttonHeight = 20;

void drawMenu(FEHImage menuBackground, FEHImage logo);

int main(void)
{
    // pre load images
    FEHImage menuBackground;
    menuBackground.Open("assets/menuBackground.png");
    menuBackground.Close();     // Close the image

    FEHImage logo;
    logo.Open("assets/logo.png");
    logo.Close();     // Close the image
    // Draw background (top left corner)

    drawMenu(menuBackground, logo);

    while(1)
    {
        // game logic
        LCD.Update();
        Sleep(.01);
    }
    
    return 0;
}

void drawMenu(FEHImage menuBackground, FEHImage logo)
{
    int buttonStart = xCenter - buttonWidth/2;
    // draw the background
    menuBackground.Draw(0, 0);

    logo.Draw(xCenter - 50, 10);

    LCD.DrawRectangle(buttonStart, 100, buttonWidth, buttonHeight);
    LCD.WriteAt("Play", buttonStart, 100);

    LCD.DrawRectangle(buttonStart, 130, buttonWidth, buttonHeight);
    LCD.WriteAt("Statistics", buttonStart, 130);

    LCD.DrawRectangle(buttonStart, 160, buttonWidth, buttonHeight);
    LCD.WriteAt("Credits", buttonStart, 160);

    LCD.DrawRectangle(buttonStart, 190, buttonWidth, buttonHeight);
    LCD.WriteAt("Quit", buttonStart, 190);
}