/**
 * @class Button
 * @brief The button to be used in fishing minigame
 * @author P. Duncan
 * 
 * Attributes:
 * - xPosition (int): The x-coordinate at which the button was last drawn
 * - yPosition (int): The y-coordinate at which the button was last drawn
 * - radius (float): Pixel distance from the center of the button to its edge
 * 
 * Objects:
 * - buttonPic (FEHImage): The image to represent the button
 * 
 * Methods:
 * - Button: Initializes the button, loads the image, sets the radius of the button, and initializes its position at a random location onscreen
 * - newX: Sets xPosition to a random location on the screen such that the entirety of the button is onscreen
 * - newY: Sets yPosition to a random location on the screen such that the entirety of the button is onscreen
 * - Draw: Draws the button at its x and y position
 * - fishGame: Draws button at a random location, waits until 2 seconds have elapsed or button has been clicked.
 *             @return true iff button is clicked
 * - close: Closes the button image
 */

#include <FEHImages.h>

class Button {
    public:
        Button();
        void newX();
        void newY();
        void Draw();
        bool fishGame();
        void close();
    private:
        FEHImage buttonPic;
        int xPosition, yPosition;
        float radius;
};