#include <FEHLCD.h>
#include <FEHImages.h> 

// screen size is 320 x 240
// coordinates for center of the screen
const int xCenter = 159;
const int yCenter = 119;

class Character
{
    public:
        void up();
        void down();
        void right();
        void left();
        void teleportTo(int x, int y);
        Character();

    private:
        FEHImage sprite;
        int width, height;
        int xPosition, yPosition;

};

class Background
{
    public:
        Background(FEHImage);

};

int main(void)
{
    FEHImage background;
    background.Open("assets/Sprite-0003.png");
    // Draw a unicorn in the top left corner
    background.Draw(0, 0);
    // Close the image
    background.Close(); 

    // declare StickGuy class
    // automatically draws it to the center of the screen (as of now)
    Character StickGuy;

    while(1)
    {
        LCD.Update();
    }
    return 0;
}

/************************************************/
/*                                              */
/*              CLASS FUNCTIONS                 */
/*                                              */                   
/************************************************/

/*

- Constructor
- Opens and creates images. automatically draws at center of screen
- Andrew Seiverth

*/

Character::Character()
{
    // open sprite
    sprite.Open("assets/Sprite-0002.png");
    // Close the image
    sprite.Close();

    // width and height of the entire image (in px)
    width = 32;
    height = 32;
    // draw the sprite in the middle of the screen
    teleportTo(xCenter, yCenter);
}

/*

- Moves character to center of requested location
- Andrew Seiverth

*/

void Character::teleportTo(int x, int y)
{
    // subtract desired position by .5 width and height so that the sprite is centered where you want it to be
    sprite.Draw(x - width/2, y - height/2);
}