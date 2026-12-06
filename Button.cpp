/**
 * Class to handle the button in fishing minigame
 * @author P. Duncan
 */

#include "Button.h"
#include <FEHRandom.h>
#include <time.h>
#include <math.h>

const int screenX = 320, screenY = 240;

/**
 * Constructor Function
 * Initializes the button, loads the image, sets the radius of the button, and initializes its position at a random location onscreen
 * @author P.Duncan
 */
Button::Button() {
    buttonPic.Open("assets/button.png");
    radius = 21/2.0;
    newX();
    newY();
}

/**
 * Sets xPosition to a random location on the screen such that the entirety of the button is onscreen
 * @author P.Duncan
 */
void Button::newX() {
    xPosition = Random.RandInt()*(screenX-2*radius)/32767.0;
}

/**
 * Sets yPosition to a random location on the screen such that the entirety of the button is onscreen
 * @author P.Duncan
 */
void Button::newY() {
    yPosition = Random.RandInt()*(screenY-2*radius)/32767.0;
}

/**
 * Draws the button at its current x and y positions
 * @author P.Duncan
 */
void Button::Draw() {
    buttonPic.Draw(xPosition, yPosition);
}

/**
 * Runs the fish minigame: Draws button at a random location, waits until 2 seconds have elapsed or button has been clicked.
 * Then, move button to a new location
 * @return true iff the button is clicked within 2 seconds of being drawn
 * @author P.Duncan
 */
bool Button::fishGame() {
    bool success = false;
    int x, y;
    Draw();
    LCD.Update();
    int timeButtonStarts = time(NULL);
    //Wait until either 2 seconds have passed, or the user clicks the button
    while (time(NULL)-timeButtonStarts < 2 && !success) {
        if (LCD.Touch(&x, &y)) {
            if (pow(x-(xPosition+radius), 2) + pow(y-(yPosition+radius), 2) <= pow(radius, 2)) {
                success = true;
            }
        }
    }
    //Reset for next fishing
    newX();
    newY();
    return success;
}

/**
 * Close the button's image
 * @author P.Duncan
 */
void Button::close() {
    buttonPic.Close();
}