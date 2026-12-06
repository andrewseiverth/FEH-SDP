/**
 * @class Backdrop
 * @brief The dynamic background to be displayed when fishing
 * @author P. Duncan
 * 
 * Attributes:
 * - fx (int): X-position of the foreground
 * - fWidth (int): Pixel width of the foreground
 * - mx (int): X-position of the midground
 * - mWidth (int): Pixel width of the midground
 * - bx (int): X-position of the background
 * - bWidth (int): Pixel width of the background
 * - fbx (int): X-position of the far background
 * - fStep (const int): Number of pixels the foreground moves when moveRight() or moveLeft() are called
 * - mStep (const int): Number of pixels the midground moves when moveRight() or moveLeft() are called
 * - bStep (const int): Number of pixels the background moves when moveRight() or moveLeft() are called

 * 
 * Objects:
 * - foreground (FEHImage): The water at the front of the screen
 * - midground (FEHImage): The trees in the middle of the screen
 * - background (FEHImage): The mountains at the back of the screen
 * - farBackground (FEHImage): The sky at the top of the screen
 * 
 * Methods:
 * - Backdrop: Initializes the backdrop, loads the images, draws all images at (0,0), sets the width of each image
 * - moveRight: Perceptually move the character right by moving the background to the left.
 *              Moves different layers of background at different speeds to achieve parallax effect.
 * - moveLeft: Perceptually move the character left by moving the background to the right.
 *              Moves different layers of background at different speeds to achieve parallax effect.
 * - canMoveRight: Determine if calling moveRight() would not move any image partially offscreen
 * - canMoveLeft: Determine if calling moveLeft() would not move any image partially offscreen
 * - Draw: Draw all four images at their current x-value.
 * - closeImages: Closes all images opened
 */

#include <FEHImages.h>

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
        int fx, fWidth;
        FEHImage midground;
        int mx, mWidth;
        FEHImage background;
        int bx, bWidth;
        FEHImage farBackground;
        int fbx;
        const int fStep = 4, mStep = 2, bStep = 1;
};