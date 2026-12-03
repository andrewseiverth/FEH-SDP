#include <FEHLCD.h>
#include <FEHUtility.h>
#include <Menu.h>

class Backdrop {
    public:
        Backdrop();
        void moveRight();
        void moveLeft();
        bool canMoveRight();
        bool canMoveLeft();
        void Draw();
        void closeImages();
    private:
        FEHImage foreground;
        int fx, fy, fWidth;
        FEHImage midground;
        int mx, my, mWidth;
        FEHImage background;
        int bx, by, bWidth;

        const int fStep = 4, mStep = 2, bStep = 1;
};

void move(Backdrop);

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