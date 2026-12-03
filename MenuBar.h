#pragma once
#include <FEHImages.h>

class MenuBar
{
    public:
        FEHImage menu;
        FEHImage save;
        FEHImage log;
        FEHImage stats;
        FEHImage shop;

        MenuBar();
        void drawMenuBar(void);
        int clicked();

    private:
        int x, y;
};