#include <FEHLCD.h>
#include <FEHImages.h> 
#include <FEHKeyboard.h>
#include <FEHUtility.h>

// screen size is 320 x 240
// coordinates for center of the screen
const int xCenter = 159;
const int yCenter = 119;

class Character
{
    public:
        void up(void);
        void down(void);
        void right(void);
        void left(void);
        void teleportTo(int x, int y);
        void show(void);
        Character();

    private:
        FEHImage sprite;
        int width, height;
        int xPosition, yPosition;

};

int main(void)
{
    FEHImage background;
    background.Open("assets/Sprite-0005.png");
    // Draw background (top left corner)
    int x = 0, y = 0;
    background.Draw(0, 0);
    // Close the image
    background.Close(); 

    // declare StickGuy class
    // automatically draws it to the center of the screen (as of now)
    Character StickGuy;
    while(1)
    {
        // Redraw screen every .05 seconds

        // check for key presses, move that direction
        if(Keyboard.isPressed(KEY_W) || Keyboard.isPressed(KEY_UP))
        {
            y++;
        }
        if(Keyboard.isPressed(KEY_S) || Keyboard.isPressed(KEY_DOWN))
        {
            y--;
        }
        if(Keyboard.isPressed(KEY_D) || Keyboard.isPressed(KEY_RIGHT))
        {
            x--;
        }
        if(Keyboard.isPressed(KEY_A) || Keyboard.isPressed(KEY_LEFT))
        {
            x++;
        }
        LCD.Clear();
        background.Draw(x, y);
        StickGuy.show(); // redraw the character

        Sleep(.01);
    }
    return 0;
}

/************************************************/
/*                                              */
/*              CLASS FUNCTIONS                 */
/*                 Character                    */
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
    // could add if here with argument for constructor to pick which character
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
    xPosition = x - width/2;
    yPosition = y - height/2;
    show();
}

/*

Movement Functions
- Andrew Seiverth

*/

void Character::up()
{
    yPosition--;
}

void Character::down()
{
    yPosition++;
}

void Character::right()
{
    xPosition++;
}

void Character::left()
{
    xPosition--;
}

void Character::show()
{
    sprite.Draw(xPosition, yPosition);
}
