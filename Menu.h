/**
 * @class Menu
 * @brief Represents the main menu for the game
 * @author A. Seiverth
 * @cite Google AI overview referenced as an outline for how to use separate files with classes
 * 
 * Attributes:
 * - buttonWidth (const int): Stores button width to be used with placement and sensing
 * - buttonStartX (int): Used to store button starting position to be used with placement and sensing
 * 
 * Objects:
 * - background (FEHImage): background image for the menu
 * - logo (FEHImage): game logo for the menu
 * - buttons (FEHImage): buttons for the menu
 * 
 * Methods:
 * - Menu: Initializes the menu and loads the images
 * - run: Handles the logic and control of the menu.
 * - showMain: Displays the background, logo, and buttons of the main menu
 * - senseInput: Waits until a button is pressed on main menu and determines which one is pressed
 * - showStatistics: Shows the statistics menu
 * - showInstructions: Shows the instructions menu
 * - showCredits: Shows the credits menu
 * - backButton: Creates a back button that can be used to return to the main menu
 * - backStatsButton: Creates a back button at the bottom center of the screen where the Statstics.png background says "Back" @author P.Duncan
 */

#pragma once
#include <FEHImages.h>

class Menu
{
    public:
        Menu();
        bool run(void);
        void showStats(void);
         
    private:
        const int buttonWidth = 112;
        int buttonStartX;

        FEHImage background;
        FEHImage logo;
        FEHImage buttons;

        void showMain(void);
        int senseInput(void);

        void showInstructions(void);
        void showCredits(void);
        void backButton(void);
        void backStatsButton(void);
};