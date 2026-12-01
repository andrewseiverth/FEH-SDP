#pragma once
#include <FEHImages.h>
#include <FEHSound.h>

class Menu
{
    public:
        Menu();
        bool run(void);
    private:
        const int buttonWidth = 112;
        const int buttonHeight = 142;
        int buttonStartX;
        int buttonPressed;
        FEHImage background;
        FEHImage logo;
        FEHImage buttons;

        void showMain(void);
        int senseInput(void);

        void showStats(void);
        void showInstructions(void);
        void showCredits(void);
        void backButton(void);
};