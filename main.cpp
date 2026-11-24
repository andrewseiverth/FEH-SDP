#include <FEHLCD.h>
#include <FEHImages.h> 

const int xMiddle = 159;
const int yMiddle = 119;

int main(void)
{
    FEHImage background;
    background.Open("assets/Sprite-0003.png");
    // Draw a unicorn in the top left corner
    background.Draw(0, 0);
    // Close the image
    background.Close(); 

    // Declares an image for a unicorn
    FEHImage sprite;
    // Open the image
    sprite.Open("assets/Sprite-0002.png");
    // Draw a unicorn in the top left corner
    sprite.Draw(xMiddle, yMiddle);
    // Close the image
    sprite.Close();

    while(1)
    {
        LCD.Update();
    }
    return 0;
}

// screen size is 320 x 240