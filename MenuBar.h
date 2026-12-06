/**
 * @class MenuBar
 * @brief Represents the top menu bar for the game
 * @author A. Seiverth
 * @cite Google AI overview referenced as an outline for how to use separate files with classes
 * 
 * Attributes:
 * - x (int): stores last mouse click x position
 * - y (int): stores last mouse click y position
 * 
 * Objects:
 * - menu (FEHImage): return to main menu button for the menu
 * - save (FEHImage): save button for the menu
 * - log (FEHImage): fish log button for the menu
 * - stats (FEHImage): stat button for the menu
 * - shop (FEHImage): shop button for the menu
 * 
 * Methods:
 * - MenuBar: Loads the images
 * - draw: Draws the menu bar
 * - clicked: Determines which button is clicked (if any)
 */

#pragma once
#include <FEHImages.h>

class MenuBar
{
    public:
        MenuBar();
        void draw(void);
        int clicked();

    private:
        FEHImage menu;
        FEHImage save;
        FEHImage log;
        FEHImage stats;
        FEHImage shop;
        int x, y;
};