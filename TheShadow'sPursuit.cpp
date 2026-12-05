/*
    
    The Shadow's Pursuit --- An Interactive 2D Survival Game
    Group Members:
        - Noor Zahra (26L0552)
        - Abdullah Maqsood (26L0593)
        - Rameen Waqar (26L0834)

    Graphics (Rameen Waqar): listed just to cross out
        - Menu Page (title, instructions, choose player, choose map, exit)  done
        - Instructions Page                                                 done
        - Choose Player Page                                                done
        - Choose Map Page                                                   done
        - Exit Confirmation Window                                          done
        - 4 Player Skins                                                    done
        - Items (coins, cash, lives, shadow, speed boost, shield)           done
        - 3 Maps with varying difficulty                                    done
        - You Won Page                                                      done
        - You Lost Page                                                     done    
        - Buttons                                                           done
        - Top Bar that displays score, lives, and items in use              done

    Controls (Noor Zahra and Abdullah Maqsood):
        - WASD to move the player
        - ESC to exit (ask for confirmation once)
        - SPACE to use shield
        - others specified

    Implementations (Noor Zahra and Abdullah Maqsood):
        - Buttons
        - Player Movement
        - Shadow Movement (becomes increasingly faster, best fit path)
        - Collision Detection (player, shadow, items)
        - Scoring System (on the basis of coins collected)
        - Lives System (3 per map, in the easy and medium maps the player can collect an extra life if one is lost)

    Testing and Debugging (Noor Zahra and Abdullah Maqsood)
    
    Grading Criteria:
        - Commenting                    done
        - Good Naming Conventions       done
        - Modularity                    done
        - Project Idea                  done
        - Teamwork                      done
        - Running Condition of Code     done
        - Level of Complexity           done
        - Graphics                      done

    Bonus Marks:
        - Adding Sound Effects
        - Extra Features (maps, skins, lives, boosts, shields)

*/

#include <windows.h>
#include "myconsole.h"
#include "mygraphics.h"

// reusable color constants
const COLORREF black = RGB(15, 15, 15);
const COLORREF white = RGB(255, 255, 255);

/*
    draws the chosen player skin out of 4 options
    (took 7 whole hours of my life)
    we also set conditions to change the color pallete in case of shadow 
    so the same function can be used later in drawShadow
*/

void drawPlayer (int skinChosen, int x, int y, int size, bool isShadow = false)
{
    
    // repeatedly used colors
    COLORREF body;
    COLORREF dots;
    COLORREF eyeBack;
    COLORREF eyePupil;    
    COLORREF eyeShine;

    // checking if shadow or player
    if (isShadow) {
        eyeBack = RGB(225, 35, 55);
        eyePupil = RGB(14, 13, 20);
        eyeShine = RGB(255, 175, 180);
    }
    else {
        eyeBack = white;
        eyePupil = black;
        eyeShine = white;    
    }

    // player 1: light blue circle
    if (skinChosen == 1) {

        // checking if shadow or player to decide colors
        if (isShadow) {
            body = RGB(28, 26, 36);
            dots = RGB(14, 13, 20);
        }
        else {
            body = RGB(144, 198, 224);
            dots = RGB(88, 148, 182);
        }

        // circular body
        myEllipse(x, y, x + size, y + size, body, body);

        // circular dots over the body
        myEllipse(x + size * 0.28, y + size * 0.14, x + size * 0.32, y + size * 0.18, dots, dots);
        myEllipse(x + size * 0.54, y + size * 0.08, x + size * 0.58, y + size * 0.12, dots, dots);
        myEllipse(x + size * 0.72, y + size * 0.22, x + size * 0.77, y + size * 0.27, dots, dots);
        myEllipse(x + size * 0.14, y + size * 0.36, x + size * 0.18, y + size * 0.40, dots, dots);
        myEllipse(x + size * 0.84, y + size * 0.48, x + size * 0.89, y + size * 0.53, dots, dots);
        myEllipse(x + size * 0.20, y + size * 0.74, x + size * 0.25, y + size * 0.79, dots, dots);
        myEllipse(x + size * 0.68, y + size * 0.82, x + size * 0.73, y + size * 0.87, dots, dots);
        myEllipse(x + size * 0.44, y + size * 0.88, x + size * 0.48, y + size * 0.92, dots, dots);

        // rectangular dots over the body
        myRect(x + size * 0.40, y + size * 0.22, x + size * 0.42, y + size * 0.24, dots, dots);
        myRect(x + size * 0.64, y + size * 0.34, x + size * 0.66, y + size * 0.36, dots, dots);
        myRect(x + size * 0.12, y + size * 0.58, x + size * 0.14, y + size * 0.60, dots, dots);
        myRect(x + size * 0.78, y + size * 0.68, x + size * 0.80, y + size * 0.70, dots, dots);
        myRect(x + size * 0.34, y + size * 0.78, x + size * 0.36, y + size * 0.80, dots, dots);
        myRect(x + size * 0.56, y + size * 0.74, x + size * 0.58, y + size * 0.76, dots, dots);

        // left eye
        myEllipse(x + size * 0.13, y + size * 0.43, x + size * 0.45, y + size * 0.56, eyeBack, eyeBack);
        myEllipse(x + size * 0.28, y + size * 0.42, x + size * 0.37, y + size * 0.57, eyePupil, eyePupil);
        myEllipse(x + size * 0.33, y + size * 0.45, x + size * 0.37, y + size * 0.49, eyeShine, eyeShine);

        // right eye
        myEllipse(x + size * 0.55, y + size * 0.43, x + size * 0.87, y + size * 0.56, eyeBack, eyeBack);
        myEllipse(x + size * 0.70, y + size * 0.42, x + size * 0.79, y + size * 0.57, eyePupil, eyePupil);
        myEllipse(x + size * 0.75, y + size * 0.45, x + size * 0.79, y + size * 0.49, eyeShine, eyeShine);

    }

    // player 2: light green pointy square
    else if (skinChosen == 2) {
        
        // checking if shadow or player to decide colors
        if (isShadow) {
            body = RGB(28, 26, 36);
            dots = RGB(14, 13, 20);
        }
        else {
            body = RGB(178, 206, 114);
            dots = RGB(118, 146, 46);
        }

        // square body
        myRect(x, y, x + size, y + size, body, body);

        // circular dots over the body
        myEllipse(x + size * 0.12, y + size * 0.10, x + size * 0.16, y + size * 0.14, dots, dots);
        myEllipse(x + size * 0.45, y + size * 0.08, x + size * 0.49, y + size * 0.12, dots, dots);
        myEllipse(x + size * 0.82, y + size * 0.14, x + size * 0.87, y + size * 0.19, dots, dots);
        myEllipse(x + size * 0.08, y + size * 0.55, x + size * 0.12, y + size * 0.59, dots, dots);
        myEllipse(x + size * 0.88, y + size * 0.62, x + size * 0.92, y + size * 0.66, dots, dots);
        myEllipse(x + size * 0.18, y + size * 0.84, x + size * 0.23, y + size * 0.89, dots, dots);
        myEllipse(x + size * 0.74, y + size * 0.86, x + size * 0.78, y + size * 0.90, dots, dots);
        myEllipse(x + size * 0.48, y + size * 0.90, x + size * 0.52, y + size * 0.94, dots, dots);

        // rectangular dots over the body
        myRect(x + size * 0.28, y + size * 0.16, x + size * 0.30, y + size * 0.18, dots, dots);
        myRect(x + size * 0.66, y + size * 0.12, x + size * 0.68, y + size * 0.14, dots, dots);
        myRect(x + size * 0.48, y + size * 0.46, x + size * 0.50, y + size * 0.48, dots, dots);
        myRect(x + size * 0.12, y + size * 0.72, x + size * 0.14, y + size * 0.74, dots, dots);
        myRect(x + size * 0.84, y + size * 0.76, x + size * 0.86, y + size * 0.78, dots, dots);
        myRect(x + size * 0.34, y + size * 0.84, x + size * 0.36, y + size * 0.86, dots, dots);

        // left eye
        myEllipse(x + size * 0.13, y + size * 0.27, x + size * 0.44, y + size * 0.58, eyeBack, eyeBack);
        myEllipse(x + size * 0.20, y + size * 0.34, x + size * 0.37, y + size * 0.51, eyePupil, eyePupil);
        myEllipse(x + size * 0.23, y + size * 0.37, x + size * 0.30, y + size * 0.44, eyeShine, eyeShine);
        myEllipse(x + size * 0.31, y + size * 0.45, x + size * 0.34, y + size * 0.48, eyeShine, eyeShine);

        // right eye
        myEllipse(x + size * 0.56, y + size * 0.27, x + size * 0.87, y + size * 0.58, eyeBack, eyeBack);
        myEllipse(x + size * 0.63, y + size * 0.34, x + size * 0.80, y + size * 0.51, eyePupil, eyePupil);
        myEllipse(x + size * 0.66, y + size * 0.37, x + size * 0.73, y + size * 0.44, eyeShine, eyeShine);
        myEllipse(x + size * 0.74, y + size * 0.45, x + size * 0.77, y + size * 0.48, eyeShine, eyeShine);

    }
    
    // player 3: light red circle
    else if (skinChosen == 3) {

        // checking if shadow or player to decide colors
        if (isShadow) {
            body = RGB(28, 26, 36);
            dots = RGB(14, 13, 20);
        }
        else {
            body = RGB(244, 138, 128);
            dots = RGB(205, 92, 82);
        }

        // circular body
        myEllipse(x, y, x + size, y + size, body, body);

        // circular dots over the body
        myEllipse(x + size * 0.28, y + size * 0.14, x + size * 0.32, y + size * 0.18, dots, dots);
        myEllipse(x + size * 0.56, y + size * 0.09, x + size * 0.60, y + size * 0.13, dots, dots);
        myEllipse(x + size * 0.74, y + size * 0.22, x + size * 0.79, y + size * 0.27, dots, dots);
        myEllipse(x + size * 0.14, y + size * 0.34, x + size * 0.18, y + size * 0.38, dots, dots);
        myEllipse(x + size * 0.84, y + size * 0.50, x + size * 0.89, y + size * 0.55, dots, dots);
        myEllipse(x + size * 0.20, y + size * 0.74, x + size * 0.25, y + size * 0.79, dots, dots);
        myEllipse(x + size * 0.68, y + size * 0.80, x + size * 0.73, y + size * 0.85, dots, dots);
        myEllipse(x + size * 0.44, y + size * 0.88, x + size * 0.48, y + size * 0.92, dots, dots);

        // rectangular dots over the body
        myRect(x + size * 0.42, y + size * 0.18, x + size * 0.44, y + size * 0.20, dots, dots);
        myRect(x + size * 0.68, y + size * 0.28, x + size * 0.70, y + size * 0.30, dots, dots);
        myRect(x + size * 0.12, y + size * 0.60, x + size * 0.14, y + size * 0.62, dots, dots);
        myRect(x + size * 0.78, y + size * 0.68, x + size * 0.80, y + size * 0.70, dots, dots);
        myRect(x + size * 0.34, y + size * 0.80, x + size * 0.36, y + size * 0.82, dots, dots);
        myRect(x + size * 0.56, y + size * 0.76, x + size * 0.58, y + size * 0.78, dots, dots);

        // left eye
        myEllipse(x + size * 0.16, y + size * 0.35, x + size * 0.44, y + size * 0.56, eyeBack, eyeBack);
        myEllipse(x + size * 0.24, y + size * 0.39, x + size * 0.36, y + size * 0.51, eyePupil, eyePupil);
        myEllipse(x + size * 0.26, y + size * 0.41, x + size * 0.30, y + size * 0.45, eyeShine, eyeShine);
        myEllipse(x + size * 0.32, y + size * 0.47, x + size * 0.34, y + size * 0.49, eyeShine, eyeShine);

        // right eye
        myEllipse(x + size * 0.56, y + size * 0.35, x + size * 0.84, y + size * 0.56, eyeBack, eyeBack);
        myEllipse(x + size * 0.64, y + size * 0.39, x + size * 0.76, y + size * 0.51, eyePupil, eyePupil);
        myEllipse(x + size * 0.66, y + size * 0.41, x + size * 0.70, y + size * 0.45, eyeShine, eyeShine);
        myEllipse(x + size * 0.72, y + size * 0.47, x + size * 0.74, y + size * 0.49, eyeShine, eyeShine);

    }
   
    // player 4: light purple curved square   
    else if (skinChosen == 4) {
        
        // checking if shadow or player to decide colors
        if (isShadow) {
            body = RGB(28, 26, 36);
            dots = RGB(14, 13, 20);
        }
        else {
            body = RGB(186, 162, 232);
            dots = RGB(142, 114, 194);
        }

        // rounded square body
        myRect(x + size * 0.16, y, x + size * 0.84, y + size, body, body);
        myRect(x, y + size * 0.16, x + size, y + size * 0.84, body, body);
        myEllipse(x, y, x + size * 0.32, y + size * 0.32, body, body);
        myEllipse(x + size * 0.68, y, x + size, y + size * 0.32, body, body);
        myEllipse(x, y + size * 0.68, x + size * 0.32, y + size, body, body);
        myEllipse(x + size * 0.68, y + size * 0.68, x + size, y + size, body, body);

        // circular dots over the body
        myEllipse(x + size * 0.22, y + size * 0.12, x + size * 0.26, y + size * 0.16, dots, dots);
        myEllipse(x + size * 0.62, y + size * 0.08, x + size * 0.66, y + size * 0.12, dots, dots);
        myEllipse(x + size * 0.82, y + size * 0.22, x + size * 0.87, y + size * 0.27, dots, dots);
        myEllipse(x + size * 0.10, y + size * 0.32, x + size * 0.14, y + size * 0.36, dots, dots);
        myEllipse(x + size * 0.86, y + size * 0.56, x + size * 0.91, y + size * 0.61, dots, dots);
        myEllipse(x + size * 0.16, y + size * 0.78, x + size * 0.21, y + size * 0.83, dots, dots);
        myEllipse(x + size * 0.72, y + size * 0.82, x + size * 0.77, y + size * 0.87, dots, dots);
        myEllipse(x + size * 0.46, y + size * 0.88, x + size * 0.50, y + size * 0.92, dots, dots);

        // rectangular dots over the body
        myRect(x + size * 0.44, y + size * 0.16, x + size * 0.46, y + size * 0.18, dots, dots);
        myRect(x + size * 0.74, y + size * 0.18, x + size * 0.76, y + size * 0.20, dots, dots);
        myRect(x + size * 0.10, y + size * 0.64, x + size * 0.12, y + size * 0.66, dots, dots);
        myRect(x + size * 0.80, y + size * 0.70, x + size * 0.82, y + size * 0.72, dots, dots);
        myRect(x + size * 0.32, y + size * 0.84, x + size * 0.34, y + size * 0.86, dots, dots);
        myRect(x + size * 0.58, y + size * 0.80, x + size * 0.60, y + size * 0.82, dots, dots);

        // left eye
        myEllipse(x + size * 0.18, y + size * 0.32, x + size * 0.44, y + size * 0.58, eyeBack, eyeBack);
        myEllipse(x + size * 0.26, y + size * 0.39, x + size * 0.38, y + size * 0.51, eyePupil, eyePupil);
        myEllipse(x + size * 0.28, y + size * 0.41, x + size * 0.32, y + size * 0.45, eyeShine, eyeShine);

        // right eye
        myEllipse(x + size * 0.56, y + size * 0.32, x + size * 0.82, y + size * 0.58, eyeBack, eyeBack);
        myEllipse(x + size * 0.62, y + size * 0.39, x + size * 0.74, y + size * 0.51, eyePupil, eyePupil);
        myEllipse(x + size * 0.64, y + size * 0.41, x + size * 0.68, y + size * 0.45, eyeShine, eyeShine);

    }

}

// draws either coins or cash (1 = coin, 10 = cash)
void drawMoney (int type, int x, int y, int size)
{
    
    // coin (1 point)
    if (type == 1) {
       
        // shape of coin
        myEllipse(x, y, x + size, y + size, RGB(180, 115, 10), RGB(250, 195, 30));
        myEllipse(x + size * 0.13, y + size * 0.13, x + size * 0.87, y + size * 0.87, RGB(205, 138, 15), RGB(240, 178, 22));
        
        // the number 1 (points of coin)
        myRect(x + size * 0.39, y + size * 0.31, x + size * 0.47, y + size * 0.38, RGB(150, 90, 5), RGB(150, 90, 5));
        myRect(x + size * 0.46, y + size * 0.27, x + size * 0.55, y + size * 0.72, RGB(150, 90, 5), RGB(150, 90, 5));
        myRect(x + size * 0.37, y + size * 0.65, x + size * 0.64, y + size * 0.73, RGB(150, 90, 5), RGB(150, 90, 5));
   
    }

    // cash (10 points)
    if (type == 10) {

        // sets height of cash as approximately half of its width (size)
        int height = size * 0.56;

        // shape of cash
        myRect(x, y, x + size, y + height, RGB(180, 115, 10), RGB(250, 195, 30));
        myRect(x + size * 0.06, y + height * 0.11, x + size * 0.94, y + height * 0.89, RGB(205, 138, 15), RGB(240, 178, 22));

        // small corner squares
        myRect(x + size * 0.09, y + height * 0.16, x + size * 0.14, y + height * 0.25, RGB(205, 138, 15), RGB(205, 138, 15));
        myRect(x + size * 0.86, y + height * 0.16, x + size * 0.91, y + height * 0.25, RGB(205, 138, 15), RGB(205, 138, 15));
        myRect(x + size * 0.09, y + height * 0.75, x + size * 0.14, y + height * 0.84, RGB(205, 138, 15), RGB(205, 138, 15));
        myRect(x + size * 0.86, y + height * 0.75, x + size * 0.91, y + height * 0.84, RGB(205, 138, 15), RGB(205, 138, 15));

        // numbers 1 and 0
        myRect(x + size * 0.25, y + height * 0.29, x + size * 0.32, y + height * 0.38, RGB(150, 90, 5), RGB(150, 90, 5));
        myRect(x + size * 0.31, y + height * 0.23, x + size * 0.38, y + height * 0.77, RGB(150, 90, 5), RGB(150, 90, 5));
        myRect(x + size * 0.24, y + height * 0.67, x + size * 0.45, y + height * 0.77, RGB(150, 90, 5), RGB(150, 90, 5));
        myEllipse(x + size * 0.51, y + height * 0.23, x + size * 0.76, y + height * 0.77, RGB(150, 90, 5), RGB(150, 90, 5));
        myEllipse(x + size * 0.58, y + height * 0.34, x + size * 0.69, y + height * 0.66, RGB(240, 178, 22), RGB(240, 178, 22));

    }

}

// draws lives (boolean to check if the life if available or not)
void drawLives (int x, int y, int size, bool filled)
{
    
    COLORREF fill;
    if (filled)
        fill = RGB(198, 36, 52);
    else       
        fill = RGB(242, 208, 208);
        
    // top 2 circles
    myEllipse(x + size * 0.02, y + size * 0.04, x + size * 0.54, y + size * 0.56, fill, fill);
    myEllipse(x + size * 0.46, y + size * 0.04, x + size * 0.98, y + size * 0.56, fill, fill);

    // lower rectangles to form a pixelated boundary since triangles arent available
    myRect(x + size * 0.04, y + size * 0.30, x + size * 0.96, y + size * 0.46, fill, fill);
    myRect(x + size * 0.11, y + size * 0.44, x + size * 0.89, y + size * 0.56, fill, fill);
    myRect(x + size * 0.19, y + size * 0.54, x + size * 0.81, y + size * 0.66, fill, fill);
    myRect(x + size * 0.27, y + size * 0.64, x + size * 0.73, y + size * 0.75, fill, fill);
    myRect(x + size * 0.35, y + size * 0.73, x + size * 0.65, y + size * 0.84, fill, fill);
    myRect(x + size * 0.43, y + size * 0.82, x + size * 0.57, y + size * 0.92, fill, fill);

    // a shine only added if life is present
    if (filled)
        myEllipse(x + size * 0.14, y + size * 0.15, x + size * 0.25, y + size * 0.26, RGB(255, 210, 220), RGB(255, 210, 220));

}

// draws the shadow using the color pallete from drawPlayer
void drawShadow(int skinChosen, int x, int y, int size)
{
    drawPlayer(skinChosen, x, y, size, true);
}

// draws the icon for a speed boost that increases player speed for limited time
void drawSpeedBoost(int x, int y, int size)
{

    // shape of speed boost
    myEllipse(x, y, x + size, y + size, RGB(190, 194, 200), RGB(235, 238, 242));
    myEllipse(x + size * 0.13, y + size * 0.13, x + size * 0.87, y + size * 0.87, RGB(205, 209, 215), RGB(220, 224, 230));

    // the letter B
    myRect(x + size * 0.35, y + size * 0.27, x + size * 0.44, y + size * 0.73, RGB(38, 40, 46), RGB(38, 40, 46));
    myRect(x + size * 0.35, y + size * 0.27, x + size * 0.62, y + size * 0.35, RGB(38, 40, 46), RGB(38, 40, 46));
    myRect(x + size * 0.54, y + size * 0.34, x + size * 0.63, y + size * 0.47, RGB(38, 40, 46), RGB(38, 40, 46));
    myRect(x + size * 0.35, y + size * 0.46, x + size * 0.63, y + size * 0.54, RGB(38, 40, 46), RGB(38, 40, 46));
    myRect(x + size * 0.56, y + size * 0.53, x + size * 0.65, y + size * 0.66, RGB(38, 40, 46), RGB(38, 40, 46));
    myRect(x + size * 0.35, y + size * 0.65, x + size * 0.64, y + size * 0.73, RGB(38, 40, 46), RGB(38, 40, 46));

}

// draws a sheild which when used makes the shadow moves a few steps backwards
void drawShield(int x, int y, int size)
{

    // shape of shield
    myEllipse(x, y, x + size, y + size, RGB(142, 114, 194), RGB(186, 162, 232));
    myEllipse(x + size * 0.13, y + size * 0.13, x + size * 0.87, y + size * 0.87, RGB(142, 114, 194), RGB(166, 140, 214));

    // + sign on top of shield
    myRect(x + size * 0.44, y + size * 0.27, x + size * 0.56, y + size * 0.73, white, white);
    myRect(x + size * 0.27, y + size * 0.44, x + size * 0.73, y + size * 0.56, white, white);

}

// constant number of rows and columns in the maps (please dont touch this guys)
const int ROWS = 14;
const int COLS = 27;

/*
    2d arrays that draw 3 maps of varying difficulty (easy, medium, hard)
    0 = floor
    1 = wall
    2 = coin
    3 = cash
    4 = speed boost
    5 = shield
    6 = heart / life
*/

/*
    Easy Map:
    0 dead-ends
    2 boosts
    2 shields
    1 extra life
    display win screen when 64/64 money collected
*/

int easyMap[ROWS][COLS] = {

    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 0, 0, 2, 0, 0, 0, 0, 2, 0, 0, 0, 4, 1, 4, 0, 0, 0, 2, 0, 0, 0, 0, 2, 0, 0, 1},
    {1, 0, 1, 1, 1, 0, 1, 1, 1, 0, 1, 1, 0, 1, 0, 1, 1, 0, 1, 1, 1, 0, 1, 1, 1, 0, 1},
    {1, 2, 1, 3, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 3, 1, 2, 1},
    {1, 0, 1, 1, 1, 0, 1, 1, 1, 0, 1, 1, 1, 0, 1, 1, 1, 0, 1, 1, 1, 0, 1, 1, 1, 0, 1},
    {1, 0, 0, 2, 0, 0, 0, 5, 0, 0, 2, 0, 0, 0, 0, 0, 2, 0, 0, 5, 0, 0, 0, 2, 0, 0, 1},
    {1, 0, 1, 1, 1, 0, 1, 1, 1, 0, 1, 0, 1, 6, 1, 0, 1, 0, 1, 1, 1, 0, 1, 1, 1, 0, 1},
    {1, 0, 0, 2, 0, 0, 0, 2, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 2, 0, 0, 0, 2, 0, 0, 1},
    {1, 0, 1, 1, 1, 0, 1, 1, 1, 0, 1, 1, 1, 0, 1, 1, 1, 0, 1, 1, 1, 0, 1, 1, 1, 0, 1},
    {1, 2, 1, 3, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 3, 1, 2, 1},
    {1, 0, 1, 1, 1, 0, 1, 1, 1, 0, 1, 1, 0, 1, 0, 1, 1, 0, 1, 1, 1, 0, 1, 1, 1, 0, 1},
    {1, 0, 0, 2, 0, 0, 0, 0, 2, 0, 0, 0, 4, 1, 4, 0, 0, 0, 2, 0, 0, 0, 0, 2, 0, 0, 1},
    {1, 0, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 0, 0, 0, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 0, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}

};

/*
    Medium Map:
    narrow pathways
    dead-ends containing collectibles
    2 boosts
    2 shields
    1 extra life
    display win screen when 52 / 52 money collected
*/

int mediumMap[ROWS][COLS] = {

    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 0, 0, 2, 0, 1, 3, 1, 0, 0, 2, 0, 0, 1, 0, 0, 2, 0, 0, 1, 3, 1, 0, 2, 0, 4, 1},
    {1, 0, 1, 1, 0, 1, 0, 1, 0, 1, 1, 1, 0, 1, 0, 1, 1, 1, 0, 1, 0, 1, 0, 1, 1, 0, 1},
    {1, 2, 1, 0, 0, 0, 0, 2, 0, 1, 5, 0, 0, 0, 0, 0, 0, 1, 0, 2, 0, 0, 0, 0, 1, 2, 1},
    {1, 0, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 0, 1, 0, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 0, 1},
    {1, 0, 0, 2, 0, 0, 0, 0, 0, 2, 0, 0, 0, 1, 0, 0, 0, 2, 0, 0, 0, 0, 0, 2, 0, 0, 1},
    {1, 1, 1, 0, 1, 1, 1, 1, 0, 1, 1, 0, 0, 6, 0, 0, 1, 1, 0, 1, 1, 1, 1, 0, 1, 1, 1},
    {1, 0, 1, 0, 0, 2, 0, 1, 0, 1, 0, 0, 1, 1, 1, 0, 0, 1, 0, 1, 0, 2, 0, 0, 1, 0, 1},
    {1, 0, 1, 1, 1, 1, 0, 1, 0, 1, 0, 1, 1, 3, 1, 1, 0, 1, 0, 1, 0, 1, 1, 1, 1, 0, 1},
    {1, 2, 0, 0, 4, 1, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 0, 0, 1, 0, 0, 0, 2, 1},
    {1, 0, 1, 1, 1, 1, 0, 1, 1, 1, 0, 1, 1, 1, 1, 1, 0, 1, 1, 1, 0, 1, 1, 1, 1, 0, 1},
    {1, 0, 0, 0, 2, 0, 0, 1, 0, 0, 0, 0, 2, 0, 2, 0, 0, 0, 0, 1, 0, 0, 2, 0, 0, 0, 1},
    {1, 0, 1, 1, 0, 1, 0, 1, 0, 1, 1, 1, 0, 1, 0, 1, 1, 1, 0, 1, 0, 1, 0, 1, 1, 5, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}

};

/*
    Hard Map:
    narrows pathways
    dead-ends with collectibles
    1 boost
    1 shield
    no extra lives
    unsymmetric map layout
    display win screen when 67/67 (intentional) money collected (lowkey never gonna happen)
*/

int hardMap[ROWS][COLS] = {

    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 0, 0, 2, 0, 1, 3, 0, 0, 0, 1, 0, 0, 2, 0, 0, 0, 0, 1, 0, 0, 2, 0, 0, 0, 4, 1},
    {1, 0, 1, 1, 0, 1, 1, 1, 0, 1, 1, 0, 1, 1, 1, 1, 0, 1, 1, 0, 1, 1, 1, 1, 0, 1, 1},
    {1, 2, 1, 5, 0, 0, 0, 0, 0, 0, 0, 0, 1, 3, 0, 0, 0, 0, 0, 0, 0, 2, 0, 1, 0, 0, 1},
    {1, 0, 1, 1, 1, 1, 0, 1, 1, 1, 1, 0, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 0, 1, 1, 0, 1},
    {1, 0, 0, 0, 2, 0, 0, 1, 0, 0, 2, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 1, 0, 0, 0, 2, 1},
    {1, 1, 1, 0, 1, 1, 0, 1, 0, 1, 1, 1, 1, 0, 1, 1, 1, 0, 1, 1, 0, 1, 1, 1, 0, 1, 1},
    {1, 3, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 3, 0, 0, 1, 0, 0, 0, 2, 0, 0, 0, 1},
    {1, 1, 1, 0, 1, 0, 1, 1, 1, 1, 1, 0, 1, 2, 1, 1, 1, 0, 1, 0, 1, 1, 1, 1, 1, 0, 1},
    {1, 2, 0, 0, 0, 0, 1, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 2, 1},
    {1, 0, 1, 1, 1, 0, 1, 0, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 0, 1, 1, 0, 1, 1, 1, 0, 1},
    {1, 0, 0, 2, 0, 0, 0, 0, 0, 0, 2, 0, 0, 1, 0, 0, 2, 0, 0, 0, 0, 0, 1, 3, 0, 0, 1},
    {1, 0, 1, 1, 1, 1, 0, 1, 1, 1, 0, 1, 1, 1, 0, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 0, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}

};

// size of each block and equal margins to center the map on screen (dont touch this either guys)
const int blockSize = 140;
const int marginX = 30;
const int marginY = 10;

// a background of simple white blocks to later be used for different pages
int whiteBackground[ROWS][COLS] = {

    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 6, 0, 0, 0, 0},
    {0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 0, 0},
    {0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 5, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 3, 0, 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 0, 0, 0, 0, 0, 0},
    {0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 0},
    {0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 6, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}

};

// draws different blocks / items depending on values
void drawCell (int map[ROWS][COLS], int r, int c)
{

    // constant colors to be used throughout the function
    COLORREF floorBorder = RGB(228, 232, 238);
    COLORREF floorFill = RGB(242, 245, 248);
    COLORREF wallBorder = RGB(32, 34, 42);
    COLORREF wallFill = RGB(54, 58, 70);
    COLORREF wallInner = RGB(72, 77, 92);

    // coordinates of the blocks
    int x = marginX + c * blockSize;
    int y = marginY + r * blockSize;
    int cell = map[r][c];

    // base block
    myRect(x, y, x + blockSize, y + blockSize, floorBorder, floorFill);

    // wall
    if (cell == 1) {
        myRect(x, y, x + blockSize, y + blockSize, wallBorder, wallFill);
        myRect(x + blockSize * 0.12, y + blockSize * 0.12, x + blockSize * 0.88, y + blockSize * 0.88, wallInner, wallInner);
    }

    // coin (1)
    else if (cell == 2) {
        int itemSize = blockSize * 0.57;
        int offset = (blockSize - itemSize) / 2;
        drawMoney(1, x + offset, y + offset, itemSize);
    }

    // cash (10)
    else if (cell == 3) {
        int itemWidth = blockSize * 0.85;
        int offsetX = (blockSize - itemWidth) / 2;
        int offsetY = (blockSize - (itemWidth * 0.56)) / 2;
        drawMoney(10, x + offsetX, y + offsetY, itemWidth);
    }

    // speed boost
    else if (cell == 4) {
        int itemSize = blockSize * 0.57;
        int offset = (blockSize - itemSize) / 2;
        drawSpeedBoost(x + offset, y + offset, itemSize);
    }

    // shield
    else if (cell == 5) {
        int itemSize = blockSize * 0.57;
        int offset = (blockSize - itemSize) / 2;
        drawShield(x + offset, y + offset, itemSize);
    }

    // lives (filled or unfilled)
    else if (cell == 6) {
        int itemSize = blockSize * 0.57;
        int offset = (blockSize - itemSize) / 2;
        drawLives(x + offset, y + offset, itemSize, true);
    }

}

// draws the map
void drawMap (int map[ROWS][COLS])
{

    // colors used repeatedly throughout the function
    COLORREF floorBorder = RGB(228, 232, 238);
    COLORREF floorFill = RGB(242, 245, 248);
    COLORREF wallBorder = RGB(32, 34, 42);
    COLORREF wallFill = RGB(54, 58, 70);
    COLORREF wallInner = RGB(72, 77, 92);

    // colors the background the same color as the wall borders (estimated coordinates cuz they dont really matter)
    myRect(0, 0, 4000, 2000, wallBorder, wallBorder);

    // draws a grid using the 2d array in the map functions
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {

            // coordinates for each block
            int x = marginX + c * blockSize;
            int y = marginY + r * blockSize;
            int cell = map[r][c];

            // the floor is once drawen throughout the grid and the rest drawn on top of it
            myRect(x, y, x + blockSize, y + blockSize, floorBorder, floorFill);

            // walls
            if (cell == 1) {
                myRect(x, y, x + blockSize, y + blockSize, wallBorder, wallFill);
                myRect(x + blockSize * 0.12, y + blockSize * 0.12, x + blockSize * 0.88, y + blockSize * 0.88, wallInner, wallInner);
            }

            // coins
            else if (cell == 2) {
                int itemSize = blockSize * 0.57;
                int offset = (blockSize - itemSize) / 2; // takes missing space in the block and then /s by 2 for each side
                drawMoney(1, x + offset, y + offset, itemSize);
            }

            // cash
            else if (cell == 3) {
                int itemWidth = blockSize * 0.85;
                int offsetX = (blockSize - itemWidth) / 2;
                int offsetY = (blockSize - (itemWidth * 0.56)) / 2;
                drawMoney(10, x + offsetX, y + offsetY, itemWidth);
            }

            // speed boost
            else if (cell == 4) {
                int itemSize = blockSize * 0.57;
                int offset = (blockSize - itemSize) / 2;
                drawSpeedBoost(x + offset, y + offset, itemSize);
            }

            // shield
            else if (cell == 5) {
                int itemSize = blockSize * 0.57;
                int offset = (blockSize - itemSize) / 2;
                drawShield(x + offset, y + offset, itemSize);
            }

            // filled heart
            else if (cell == 6) {
                int itemSize = blockSize * 0.57;
                int offset = (blockSize - itemSize) / 2;
                drawLives(x + offset, y + offset, itemSize, true);
            }

        }
    }

}

// uses drawMap to draw whiteBackground
void gameBackground()
{
    drawMap(whiteBackground);
}

// font color constants + letter drawing functions for headings
const COLORREF titleBody = RGB(220, 68, 82);
const COLORREF titleShadow = RGB(165, 170, 180);

void letterT (int x, int y)
{

    // shadow 
    myRect(x + 8, y + 8, x + 128, y + 48, titleShadow, titleShadow);
    myRect(x + 48, y + 8, x + 88, y + 148, titleShadow, titleShadow);

    // letter
    myRect(x, y, x + 120, y + 40, titleBody, titleBody);
    myRect(x + 40, y, x + 80, y + 140, titleBody, titleBody);

}

void letterH (int x, int y)
{

    // shadow
    myRect(x + 8, y + 8, x + 48, y + 148, titleShadow, titleShadow);
    myRect(x + 88, y + 8, x + 128, y + 148, titleShadow, titleShadow);
    myRect(x + 8, y + 58, x + 128, y + 98, titleShadow, titleShadow);

    // letter
    myRect(x, y, x + 40, y + 140, titleBody, titleBody);
    myRect(x + 80, y, x + 120, y + 140, titleBody, titleBody);
    myRect(x, y + 50, x + 120, y + 90, titleBody, titleBody);

}

void letterE (int x, int y)
{

    // shadow
    myRect(x + 8, y + 8, x + 48, y + 148, titleShadow, titleShadow);
    myRect(x + 8, y + 8, x + 128, y + 43, titleShadow, titleShadow);
    myRect(x + 8, y + 60, x + 113, y + 95, titleShadow, titleShadow);
    myRect(x + 8, y + 113, x + 128, y + 148, titleShadow, titleShadow);

    // letter
    myRect(x, y, x + 40, y + 140, titleBody, titleBody);
    myRect(x, y, x + 120, y + 35, titleBody, titleBody);
    myRect(x, y + 52, x + 105, y + 87, titleBody, titleBody);
    myRect(x, y + 105, x + 120, y + 140, titleBody, titleBody);

}

void letterS (int x, int y)
{

    // shadow
    myRect(x + 8, y + 8, x + 128, y + 43, titleShadow, titleShadow);
    myRect(x + 8, y + 8, x + 48, y + 95, titleShadow, titleShadow);
    myRect(x + 8, y + 60, x + 128, y + 95, titleShadow, titleShadow);
    myRect(x + 88, y + 60, x + 128, y + 148, titleShadow, titleShadow);
    myRect(x + 8, y + 113, x + 128, y + 148, titleShadow, titleShadow);

    // letter
    myRect(x, y, x + 120, y + 35, titleBody, titleBody);
    myRect(x, y, x + 40, y + 87, titleBody, titleBody);
    myRect(x, y + 52, x + 120, y + 87, titleBody, titleBody);
    myRect(x + 80, y + 52, x + 120, y + 140, titleBody, titleBody);
    myRect(x, y + 105, x + 120, y + 140, titleBody, titleBody);

}

void letterA (int x, int y)
{

    // shadow
    myRect(x + 8, y + 8, x + 128, y + 48, titleShadow, titleShadow);
    myRect(x + 8, y + 8, x + 48, y + 148, titleShadow, titleShadow);
    myRect(x + 88, y + 8, x + 128, y + 148, titleShadow, titleShadow);
    myRect(x + 8, y + 68, x + 128, y + 103, titleShadow, titleShadow);

    // letter
    myRect(x, y, x + 120, y + 40, titleBody, titleBody);
    myRect(x, y, x + 40, y + 140, titleBody, titleBody);
    myRect(x + 80, y, x + 120, y + 140, titleBody, titleBody);
    myRect(x, y + 60, x + 120, y + 95, titleBody, titleBody);

}

void letterD (int x, int y)
{

    // shadow
    myRect(x + 8, y + 8, x + 48, y + 148, titleShadow, titleShadow);
    myRect(x + 8, y + 8, x + 108, y + 48, titleShadow, titleShadow);
    myRect(x + 8, y + 108, x + 108, y + 148, titleShadow, titleShadow);
    myRect(x + 88, y + 28, x + 128, y + 128, titleShadow, titleShadow);

    // letter
    myRect(x, y, x + 40, y + 140, titleBody, titleBody);
    myRect(x, y, x + 100, y + 40, titleBody, titleBody);
    myRect(x, y + 100, x + 100, y + 140, titleBody, titleBody);
    myRect(x + 80, y + 20, x + 120, y + 120, titleBody, titleBody);

}

void letterO (int x, int y)
{

    // shadow
    myRect(x + 28, y + 8, x + 108, y + 48, titleShadow, titleShadow);
    myRect(x + 28, y + 108, x + 108, y + 148, titleShadow, titleShadow);
    myRect(x + 8, y + 28, x + 48, y + 128, titleShadow, titleShadow);
    myRect(x + 88, y + 28, x + 128, y + 128, titleShadow, titleShadow);

    // letter
    myRect(x + 20, y, x + 100, y + 40, titleBody, titleBody);
    myRect(x + 20, y + 100, x + 100, y + 140, titleBody, titleBody);
    myRect(x, y + 20, x + 40, y + 120, titleBody, titleBody);
    myRect(x + 80, y + 20, x + 120, y + 120, titleBody, titleBody);

}

void letterW (int x, int y)
{

    // shadow
    myRect(x + 8, y + 8, x + 43, y + 148, titleShadow, titleShadow);
    myRect(x + 53, y + 58, x + 83, y + 148, titleShadow, titleShadow);
    myRect(x + 93, y + 8, x + 128, y + 148, titleShadow, titleShadow);
    myRect(x + 8, y + 108, x + 128, y + 148, titleShadow, titleShadow);

    // letter
    myRect(x, y, x + 35, y + 140, titleBody, titleBody);
    myRect(x + 45, y + 50, x + 75, y + 140, titleBody, titleBody);
    myRect(x + 85, y, x + 120, y + 140, titleBody, titleBody);
    myRect(x, y + 100, x + 120, y + 140, titleBody, titleBody);

}

void apostrophe (int x, int y)
{
    myRect(x + 8, y + 8, x + 43, y + 58, titleShadow, titleShadow);
    myRect(x, y, x + 35, y + 50, titleBody, titleBody);
}

void letterP (int x, int y)
{

    // shadow
    myRect(x + 8, y + 8, x + 48, y + 148, titleShadow, titleShadow);
    myRect(x + 8, y + 8, x + 128, y + 48, titleShadow, titleShadow);
    myRect(x + 88, y + 8, x + 128, y + 98, titleShadow, titleShadow);
    myRect(x + 8, y + 58, x + 128, y + 98, titleShadow, titleShadow);

    // letter
    myRect(x, y, x + 40, y + 140, titleBody, titleBody);
    myRect(x, y, x + 120, y + 40, titleBody, titleBody);
    myRect(x + 80, y, x + 120, y + 90, titleBody, titleBody);
    myRect(x, y + 50, x + 120, y + 90, titleBody, titleBody);

}

void letterU (int x, int y)
{

    // shadow
    myRect(x + 8, y + 8, x + 48, y + 148, titleShadow, titleShadow);
    myRect(x + 88, y + 8, x + 128, y + 148, titleShadow, titleShadow);
    myRect(x + 8, y + 108, x + 128, y + 148, titleShadow, titleShadow);

    // letter
    myRect(x, y, x + 40, y + 140, titleBody, titleBody);
    myRect(x + 80, y, x + 120, y + 140, titleBody, titleBody);
    myRect(x, y + 100, x + 120, y + 140, titleBody, titleBody);

}

void letterR (int x, int y)
{

    // shadow
    myRect(x + 8, y + 8, x + 48, y + 148, titleShadow, titleShadow);
    myRect(x + 8, y + 8, x + 128, y + 48, titleShadow, titleShadow);
    myRect(x + 88, y + 8, x + 128, y + 83, titleShadow, titleShadow);
    myRect(x + 8, y + 58, x + 113, y + 98, titleShadow, titleShadow);
    myRect(x + 88, y + 98, x + 128, y + 148, titleShadow, titleShadow);

    // letter
    myRect(x, y, x + 40, y + 140, titleBody, titleBody);
    myRect(x, y, x + 120, y + 40, titleBody, titleBody);
    myRect(x + 80, y, x + 120, y + 75, titleBody, titleBody);
    myRect(x, y + 50, x + 105, y + 90, titleBody, titleBody);
    myRect(x + 80, y + 90, x + 120, y + 140, titleBody, titleBody);

}

void letterI (int x, int y)
{
    myRect(x + 48, y + 8, x + 88, y + 148, titleShadow, titleShadow);
    myRect(x + 40, y, x + 80, y + 140, titleBody, titleBody);
}

void letterY (int x, int y)
{

    // shadow
    myRect(x + 8, y + 8, x + 48, y + 83, titleShadow, titleShadow);
    myRect(x + 88, y + 8, x + 128, y + 83, titleShadow, titleShadow);
    myRect(x + 8, y + 58, x + 128, y + 93, titleShadow, titleShadow);
    myRect(x + 48, y + 83, x + 88, y + 148, titleShadow, titleShadow);

    // letter
    myRect(x, y, x + 40, y + 75, titleBody, titleBody);
    myRect(x + 80, y, x + 120, y + 75, titleBody, titleBody);
    myRect(x, y + 50, x + 120, y + 85, titleBody, titleBody);
    myRect(x + 40, y + 75, x + 80, y + 140, titleBody, titleBody);

}

void letterL (int x, int y)
{

    // shadow
    myRect(x + 8, y + 8, x + 48, y + 148, titleShadow, titleShadow);
    myRect(x + 8, y + 108, x + 128, y + 148, titleShadow, titleShadow);

    // letter
    myRect(x, y, x + 40, y + 140, titleBody, titleBody);
    myRect(x, y + 100, x + 120, y + 140, titleBody, titleBody);

}

void letterN (int x, int y)
{

    // shadow
    myRect(x + 8, y + 8, x + 48, y + 148, titleShadow, titleShadow);
    myRect(x + 88, y + 8, x + 128, y + 148, titleShadow, titleShadow);
    myRect(x + 38, y + 38, x + 68, y + 88, titleShadow, titleShadow);
    myRect(x + 58, y + 68, x + 88, y + 118, titleShadow, titleShadow);

    // letter
    myRect(x, y, x + 40, y + 140, titleBody, titleBody);
    myRect(x + 80, y, x + 120, y + 140, titleBody, titleBody);
    myRect(x + 30, y + 30, x + 60, y + 80, titleBody, titleBody);
    myRect(x + 50, y + 60, x + 80, y + 110, titleBody, titleBody);

}

void letterC (int x, int y)
{

    // shadow
    myRect(x + 8, y + 8, x + 48, y + 148, titleShadow, titleShadow);
    myRect(x + 8, y + 8, x + 128, y + 48, titleShadow, titleShadow);
    myRect(x + 8, y + 108, x + 128, y + 148, titleShadow, titleShadow);

    // letter
    myRect(x, y, x + 40, y + 140, titleBody, titleBody);
    myRect(x, y, x + 120, y + 40, titleBody, titleBody);
    myRect(x, y + 100, x + 120, y + 140, titleBody, titleBody);

}

void letterG (int x, int y)
{

    // shadow
    myRect(x + 8, y + 8, x + 48, y + 148, titleShadow, titleShadow);
    myRect(x + 8, y + 8, x + 128, y + 48, titleShadow, titleShadow);
    myRect(x + 8, y + 108, x + 128, y + 148, titleShadow, titleShadow);
    myRect(x + 88, y + 68, x + 128, y + 148, titleShadow, titleShadow);
    myRect(x + 58, y + 68, x + 128, y + 98, titleShadow, titleShadow);

    // letter
    myRect(x, y, x + 40, y + 140, titleBody, titleBody);
    myRect(x, y, x + 120, y + 40, titleBody, titleBody);
    myRect(x, y + 100, x + 120, y + 140, titleBody, titleBody);
    myRect(x + 80, y + 60, x + 120, y + 140, titleBody, titleBody);
    myRect(x + 50, y + 60, x + 120, y + 90, titleBody, titleBody);

}

void letterM (int x, int y)
{

    // shadow
    myRect(x + 8, y + 8, x + 48, y + 148, titleShadow, titleShadow);
    myRect(x + 128, y + 8, x + 168, y + 148, titleShadow, titleShadow);
    myRect(x + 48, y + 38, x + 78, y + 78, titleShadow, titleShadow);
    myRect(x + 98, y + 38, x + 128, y + 78, titleShadow, titleShadow);
    myRect(x + 68, y + 68, x + 108, y + 108, titleShadow, titleShadow);

    // letter
    myRect(x, y, x + 40, y + 140, titleBody, titleBody);
    myRect(x + 120, y, x + 160, y + 140, titleBody, titleBody);
    myRect(x + 40, y + 30, x + 70, y + 70, titleBody, titleBody);
    myRect(x + 90, y + 30, x + 120, y + 70, titleBody, titleBody);
    myRect(x + 60, y + 60, x + 100, y + 100, titleBody, titleBody);

}

/*
    used this to change the font style and size instead of using the ones in the provided libraries
    code is AI-generated but TA allowed as long as we understood how it works
*/

void drawText (int x, int y, const char* text, int fontSize, COLORREF color)
{
    
    // a window handle associated with the console so the program knows where to draw
    HWND hwnd = GetConsoleWindow();
    HDC hdc = GetDC(hwnd);

    // creates a font with attributes (Trebuchet MS)
    HFONT hFont = CreateFontA(
        fontSize, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, // width, rotation, underline, italic, strikeout
        ANSI_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, // font-matching precision, rendering quality
        DEFAULT_QUALITY, FIXED_PITCH | FF_MODERN, "Trebuchet MS" // monospace as fallback, default Trebuchet MS
    );

    // assigns the font to the device
    HFONT oldFont = (HFONT)SelectObject(hdc, hFont);

    SetBkMode(hdc, TRANSPARENT); // sets background of each character to transparent
    SetTextColor(hdc, color); // sets text color
    int textLength = 0; // initializes length of the character array

    // calculates the string length
    while (text[textLength] != '\0')
        textLength++;
    
    // draws textLength characters to the console
    TextOutA(hdc, x, y, text, textLength);

    SelectObject(hdc, oldFont); // restores back to original windows font
    DeleteObject(hFont); // frees system memory for hFont
    ReleaseDC(hwnd, hdc); // shifts context back to windows so other programs can run

}

// draws a button with text later on manually positioned on top of it
void drawButton (int x, int y, int width)
{

    const int height = 90;
    myRect(x + 8, y + 8, x + width + 8, y + height + 8, titleShadow, titleShadow);
    myRect(x, y, x + width, y + height, RGB(95, 175, 245), RGB(95, 175, 245));
    myRect(x + 4, y + 4, x + width - 4, y + 10, RGB(155, 210, 255), RGB(155, 210, 255));

}

void menuPage()
{

    gameBackground();

    // THE
    letterT(1700, 250);
    letterH(1850, 250);
    letterE(2000, 250);

    // SHADOW'S
    letterS(1380, 450);
    letterH(1530, 450);
    letterA(1680, 450);
    letterD(1830, 450);
    letterO(1980, 450);
    letterW(2130, 450);
    apostrophe(2280, 450);
    letterS(2350, 450);

    // PURSUIT
    letterP(1450, 650);
    letterU(1600, 650);
    letterR(1750, 650);
    letterS(1900, 650);
    letterU(2050, 650);
    letterI(2160, 650);
    letterT(2270, 650);

    // Start Button
    drawButton(1800, 900, 240);
    drawText(1830, 920, "START (0)", 50, white);

    // Instructions Button
    drawButton(1715, 1030, 410);
    drawText(1748, 1050, "INSTRUCTIONS (1)", 50, white);

    // Choose Player Button
    drawButton(1695, 1160, 450);
    drawText(1728, 1180, "CHOOSE PLAYER (2)", 50, white);

    // Choose Map Button
    drawButton(1730, 1290, 380);
    drawText(1763, 1310, "CHOOSE MAP (3)", 50, white);

    // Exit Button
    drawButton(1795, 1420, 250);
    drawText(1825, 1440, "EXIT (ESC)", 50, white);

}

void instructionsPage()
{

    gameBackground();

    // INSTRUCTIONS
    letterI(1055, 190);
    letterN(1165, 190);
    letterS(1315, 190);
    letterT(1465, 190);
    letterR(1615, 190);
    letterU(1765, 190);
    letterC(1915, 190);
    letterT(2065, 190);
    letterI(2175, 190);
    letterO(2285, 190);
    letterN(2435, 190);
    letterS(2585, 190);

    // background box
    myRect(736, 396, 2966, 1619, titleShadow, titleShadow);
    myRect(720, 380, 2950, 1603, RGB(228, 232, 238), RGB(242, 245, 248));

    // controls and goal
    drawPlayer(1, 865, 420, 110);
    drawText(1070, 440, "CONTROLS: Use WASD to move the player across the map", 48, black);
    drawText(1070, 495, "GOAL: Collect every coin and cash note on the map to win the game", 44, black);

    myRect(800, 590, 2870, 594, RGB(215, 220, 228), RGB(215, 220, 228));

    // coins and cash
    drawMoney(1, 783, 650, 90);
    drawMoney(10, 898, 655, 130);
    drawText(1070, 645, "COINS (1) and CASH (10): Collect all of them to increase your score", 48, black);
    drawText(1070, 700, "Successfully collecting all the money in the chosen map wins the game", 44, black);

    myRect(800, 795, 2870, 799, RGB(215, 220, 228), RGB(215, 220, 228));

    // lives and shadow
    drawLives(805, 855, 85, true);
    drawLives(905, 855, 85, false);
    drawText(1070, 850, "LIVES (Max 3): The shadow grows faster over time and chases you", 48, black);
    drawText(1070, 905, "If caught, you lose 1 life and the shadow moves a few steps back for a player headstart", 44, black);

    myRect(800, 1000, 2870, 1004, RGB(215, 220, 228), RGB(215, 220, 228));

    // speed boost
    drawSpeedBoost(845, 1055, 100);
    drawText(1070, 1055, "BOOST: Activates immediately when collected for 10 seconds", 48, black);
    drawText(1070, 1110, "Increases your speed while the shadow's speed stays the same (multiple boosts DONT work together)", 44, black);

    myRect(800, 1205, 2870, 1209, RGB(215, 220, 228), RGB(215, 220, 228));

    // shield
    drawShield(845, 1260, 100);
    drawText(1070, 1260, "SHIELD (Press SPACE): Pushes the shadow several steps backward when used", 48, black);
    drawText(1070, 1315, "Collect shields and use them to push the shadow away when it gets close", 44, black);

    myRect(800, 1410, 2870, 1414, RGB(215, 220, 228), RGB(215, 220, 228));

    // extra lives and exit key
    drawLives(845, 1465, 100, true);
    drawText(1070, 1465, "EXTRA LIVES: Collectible hearts restore 1 lost life maximum (only when < 3 available)", 48, black);
    drawText(1070, 1520, "Press ESC at any time to open the exit confirmation window", 44, black);

    // Main Menu Button (unchanged)
    drawButton(1740, 1665, 340);
    drawText(1773, 1685, "MAIN MENU (1)", 50, white);

}

void choosePlayerPage()
{

    gameBackground();

    // CHOOSE
    letterC(1020, 450);
    letterH(1170, 450);
    letterO(1320, 450);
    letterO(1470, 450);
    letterS(1620, 450);
    letterE(1770, 450);

    // PLAYER
    letterP(1950, 450);
    letterL(2100, 450);
    letterA(2250, 450);
    letterY(2400, 450);
    letterE(2550, 450);
    letterR(2700, 450);

    // player 1
    myRect(551, 676, 1191, 1346, titleShadow, titleShadow);
    myRect(535, 660, 1175, 1330, RGB(228, 232, 238), RGB(242, 245, 248));
    myRect(535, 660, 1175, 760, RGB(65, 125, 210), RGB(65, 125, 210));
    drawText(745, 680, "PLAYER 1", 58, white);

    // shadow + skin + button
    drawPlayer(1, 635, 815, 185);
    drawShadow(1, 890, 815, 185);
    drawText(672, 1025, "Player", 42, RGB(72, 77, 92));
    drawText(922, 1025, "Shadow", 42, RGB(72, 77, 92));
    drawButton(685, 1135, 340);
    drawText(755, 1155, "Select (1)", 48, white);

    // player 2
    myRect(1261, 676, 1901, 1346, titleShadow, titleShadow);
    myRect(1245, 660, 1885, 1330, RGB(228, 232, 238), RGB(242, 245, 248));
    myRect(1245, 660, 1885, 760, RGB(46, 160, 95), RGB(46, 160, 95));
    drawText(1475, 680, "PLAYER 2", 58, white);

    // shadow + skin + button
    drawPlayer(2, 1345, 815, 185);
    drawShadow(2, 1600, 815, 185);
    drawText(1382, 1025, "Player", 42, RGB(72, 77, 92));
    drawText(1632, 1025, "Shadow", 42, RGB(72, 77, 92));
    drawButton(1395, 1135, 340);
    drawText(1465, 1155, "Select (2)", 48, white);

    // player 3
    myRect(1971, 676, 2611, 1346, titleShadow, titleShadow);
    myRect(1955, 660, 2595, 1330, RGB(228, 232, 238), RGB(242, 245, 248));
    myRect(1955, 660, 2595, 760, RGB(224, 152, 34), RGB(224, 152, 34));
    drawText(2175, 680, "PLAYER 3", 58, white);

    // Large Player 3 & Shadow 3 showcase
    drawPlayer(3, 2055, 815, 185);
    drawShadow(3, 2310, 815, 185);
    drawText(2092, 1025, "Player", 42, RGB(72, 77, 92));
    drawText(2342, 1025, "Shadow", 42, RGB(72, 77, 92));

    // shadow + skin + button
    drawButton(2105, 1135, 340);
    drawText(2175, 1155, "Select (3)", 48, white);

    // player 4
    myRect(2681, 676, 3321, 1346, titleShadow, titleShadow);
    myRect(2665, 660, 3305, 1330, RGB(228, 232, 238), RGB(242, 245, 248));
    myRect(2665, 660, 3305, 760, titleBody, titleBody);
    drawText(2875, 680, "PLAYER 4", 58, white);

    // shadow + skin + button
    drawPlayer(4, 2765, 815, 185);
    drawShadow(4, 3020, 815, 185);
    drawText(2802, 1025, "Player", 42, RGB(72, 77, 92));
    drawText(3052, 1025, "Shadow", 42, RGB(72, 77, 92));
    drawButton(2815, 1135, 340);
    drawText(2885, 1155, "Select (4)", 48, white);

    // menu button
    drawButton(1750, 1445, 340);
    drawText(1783, 1465, "MAIN MENU (0)", 50, white);

}

void chooseMapPage()
{

    gameBackground();

    // CHOOSE
    letterC(1235, 340);
    letterH(1385, 340);
    letterO(1535, 340);
    letterO(1685, 340);
    letterS(1835, 340);
    letterE(1985, 340);

    // MAP
    letterM(2165, 340);
    letterA(2355, 340);
    letterP(2505, 340);

    // easy box
    myRect(716, 566, 1476, 1496, titleShadow, titleShadow);
    myRect(700, 550, 1460, 1480, RGB(228, 232, 238), RGB(242, 245, 248));

    // easy header
    myRect(700, 550, 1460, 655, RGB(46, 160, 95), RGB(46, 160, 95));
    drawText(1025, 572, "EASY", 62, white);

    // dead-ends
    myRect(775, 705, 835, 765, RGB(54, 58, 70), RGB(54, 58, 70));
    drawText(880, 710, "0 Dead-ends", 48, black);
    myRect(755, 795, 1405, 799, RGB(215, 220, 228), RGB(215, 220, 228));

    // boosts
    drawSpeedBoost(768, 825, 74);
    drawText(880, 838, "4 Speed Boosts", 48, black);
    myRect(755, 923, 1405, 927, RGB(215, 220, 228), RGB(215, 220, 228));

    // shields
    drawShield(768, 953, 74);
    drawText(880, 966, "2 Shields", 48, black);
    myRect(755, 1051, 1405, 1055, RGB(215, 220, 228), RGB(215, 220, 228));

    // extra lives
    drawLives(768, 1081, 74, true);
    drawText(880, 1094, "1 Extra Life", 48, black);
    myRect(755, 1179, 1405, 1183, RGB(215, 220, 228), RGB(215, 220, 228));

    // money value
    drawMoney(10, 755, 1218, 100);
    drawText(880, 1222, "64 Money Value", 48, black);

    // easy button
    drawButton(910, 1335, 340);
    drawText(962, 1355, "Play Easy (1)", 48, white);

    // medium box
    myRect(1556, 566, 2316, 1496, titleShadow, titleShadow);
    myRect(1540, 550, 2300, 1480, RGB(228, 232, 238), RGB(242, 245, 248));

    // medium header
    myRect(1556, 550, 2300, 655, RGB(224, 152, 34), RGB(224, 152, 34));
    drawText(1835, 572, "MEDIUM", 62, white);

    // dead-ends
    myRect(1615, 705, 1675, 765, RGB(54, 58, 70), RGB(54, 58, 70));
    drawText(1720, 710, "4 Dead-ends", 48, black);
    myRect(1595, 795, 2245, 799, RGB(215, 220, 228), RGB(215, 220, 228));

    // boosts
    drawSpeedBoost(1608, 825, 74);
    drawText(1720, 838, "2 Speed Boosts", 48, black);
    myRect(1595, 923, 2245, 927, RGB(215, 220, 228), RGB(215, 220, 228));

    // shields
    drawShield(1608, 953, 74);
    drawText(1720, 966, "2 Shields", 48, black);
    myRect(1595, 1051, 2245, 1055, RGB(215, 220, 228), RGB(215, 220, 228));

    // extra lives
    drawLives(1608, 1081, 74, true);
    drawText(1720, 1094, "1 Extra Life", 48, black);
    myRect(1595, 1179, 2245, 1183, RGB(215, 220, 228), RGB(215, 220, 228));

    // money value
    drawMoney(10, 1595, 1218, 100);
    drawText(1720, 1222, "52 Money Value", 48, black);

    // medium button
    drawButton(1750, 1335, 340);
    drawText(1778, 1355, "Play Medium (2)", 48, white);

    // hard box
    myRect(2426, 566, 3156, 1496, titleShadow, titleShadow);
    myRect(2380, 550, 3140, 1480, RGB(228, 232, 238), RGB(242, 245, 248));

    // hard header
    myRect(2380, 550, 3140, 655, titleBody, titleBody);
    drawText(2700, 572, "HARD", 62, white);

    // dead-ends
    myRect(2455, 705, 2515, 765, RGB(54, 58, 70), RGB(54, 58, 70));
    drawText(2560, 710, "4 Dead-ends", 48, black);
    myRect(2435, 795, 3085, 799, RGB(215, 220, 228), RGB(215, 220, 228));

    // boosts
    drawSpeedBoost(2448, 825, 74);
    drawText(2560, 838, "1 Speed Boost", 48, black);
    myRect(2435, 923, 3085, 927, RGB(215, 220, 228), RGB(215, 220, 228));

    // shields
    drawShield(2448, 953, 74);
    drawText(2560, 966, "1 Shield", 48, black);
    myRect(2435, 1051, 3085, 1055, RGB(215, 220, 228), RGB(215, 220, 228));

    // extra lives
    drawLives(2448, 1081, 74, false);
    drawText(2560, 1094, "0 Extra Lives", 48, black);
    myRect(2435, 1179, 3085, 1183, RGB(215, 220, 228), RGB(215, 220, 228));

    // money value
    drawMoney(10, 2435, 1218, 100);
    drawText(2560, 1222, "67 Money Value", 48, black);

    // hard button
    drawButton(2590, 1335, 340);
    drawText(2638, 1355, "Play Hard (3)", 48, white);

    // menu button
    drawButton(1750, 1565, 340);
    drawText(1783, 1585, "MAIN MENU (0)", 50, white);

}

void exitConfirmationWindow()
{

    // pop-up window
    myRect(1499, 809, 2371, 1201, titleShadow, titleShadow);
    myRect(1484, 794, 2356, 1186, RGB(228, 232, 238), RGB(242, 245, 248));

    // header bar
    myRect(1484, 794, 2356, 880, titleBody, titleBody);
    drawText(1780, 810, "CONFIRM EXIT", 55, white);

    // confirmation text
    drawText(1580, 930, "ARE YOU SURE YOU WANT TO EXIT?", 50, black);

    // buttons
    drawButton(1640, 1030, 240);
    drawText(1690, 1050, "YES (Y)", 50, white);
    drawButton(1960, 1030, 240);
    drawText(2015, 1050, "NO (N)", 50, white);

}

void drawFinalScore (int y);

void youLostPage (int skinChosen = 1)
{

    gameBackground();

    // YOU
    letterY(1710, 420);
    letterO(1860, 420);
    letterU(2010, 420);

    // LOST
    letterL(1635, 620);
    letterO(1785, 620);
    letterS(1935, 620);
    letterT(2085, 620);

    // 3 empty hearts + shadow
    drawLives(1660, 845, 75, false);
    drawLives(1760, 845, 75, false);
    drawShadow(skinChosen, 1860, 820, 120);
    drawLives(2005, 845, 75, false);
    drawLives(2105, 845, 75, false);

    // score
    drawFinalScore(985);

    // play again button
    drawButton(1745, 1100, 350);
    drawText(1778, 1120, "PLAY AGAIN (0)", 50, white);

    // main menu button
    drawButton(1750, 1230, 340);
    drawText(1783, 1250, "MAIN MENU (1)", 50, white);

    // exit
    drawButton(1795, 1360, 250);
    drawText(1825, 1380, "EXIT (ESC)", 50, white);

}

void youWonPage (int skinChosen = 1)
{

    gameBackground();

    // YOU
    letterY(1710, 420);
    letterO(1860, 420);
    letterU(2010, 420);

    // WON
    letterW(1710, 620);
    letterO(1860, 620);
    letterN(2010, 620);

    // coin + cash + player
    drawMoney(1, 1595, 850, 65);
    drawMoney(10, 1690, 850, 120);
    drawPlayer(skinChosen, 1860, 820, 120);
    drawMoney(10, 2030, 850, 120);
    drawMoney(1, 2180, 850, 65);

    // final score
    drawFinalScore(985);

    // play again button
    drawButton(1745, 1100, 350);
    drawText(1778, 1120, "PLAY AGAIN (0)", 50, white);

    // main mennu button
    drawButton(1750, 1230, 340);
    drawText(1783, 1250, "MAIN MENU (1)", 50, white);

    // exit button
    drawButton(1795, 1360, 250);
    drawText(1825, 1380, "EXIT (ESC)", 50, white);

}

// ----- Noor Zahra and Abdullah Maqsood take over from here -----

// constant screen ids for different pages
const int screenMenu = 0;
const int screenInstructions = 1;
const int screenPlayer = 2;
const int screenMap = 3;
const int screenGame = 4;
const int screenWon = 5;
const int screenLost = 6;
const int screenExit = 7;

// constant values for types of blocks
const int cellFloor = 0;
const int cellWall = 1;
const int cellCoin = 2;
const int cellCash = 3;
const int cellBoost = 4;
const int cellShield = 5;
const int cellHeart = 6;

// constant time values, delay between each player movement
const int MaxLives = 3;
const int boostTime = 10000;
const int playerDelay = 140;
const int playerDelayBoost = 55;

// constants to control shadow when shield is used
const int pushOnCatch = 6;
const int shadowFreezeTime = 1000;

// player headstart, shadow starting delay, max shadow speed, reduced shadow delay
const int startGraceTime = 2000;
const int shadowStartDelay[4] = {0, 500, 420, 360};
const int shadowMinDelay[4] = {0, 200, 170, 140};
const int shadowSpeedUp[4] = {0, 4, 5, 6};

// default values for screens, skins, maps
int currentScreen = screenMenu;
int previousScreen = screenMenu;
int selectedSkin = 1;
int selectedMap = 1;

// default positioning when game starts
int gameMap[ROWS][COLS];
int playerRow = 1;
int playerCol = 1;
int shadowRow = ROWS - 2;
int shadowCol = COLS - 2;

// number of times the shadow has stepped on each cell
int shadowVisits[ROWS][COLS];

// default collectible / item values (changed later on)
int playerLives = MaxLives;
int playerShields = 0;
int playerScore = 0;
int moneyRemaining = 0;
int finalScore = 0;

// time delay values for shadow, player, boost (changed later on)
int currentShadowDelay = 500;
int gameStartTime = 0;
int nextPlayerMove = 0;
bool wasMoveKeyDown = false;
int nextShadowMove = 0;
int shadowFreezeUntil = 0;
int boostEndTime = 0;
bool boostActive = false;

// current time in ms since the game start
int nowMs() {
    return (int)GetTickCount();
}

// true once per fresh press of a key
bool keyPressed (int key) {
    return (GetAsyncKeyState(key) & 1) != 0;
}

// true as long as the key is held down
bool keyDown (int key) {
    return (GetAsyncKeyState(key) & 0x8000) != 0;
}

// a working copy of the selected game map
void copySelectedMap()
{
    
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            if (selectedMap == 1)
                gameMap[r][c] = easyMap[r][c];
            else if (selectedMap == 2)
                gameMap[r][c] = mediumMap[r][c];
            else
                gameMap[r][c] = hardMap[r][c];
        }
    }

}

// checks if player is inside or outside the map
bool insideMap (int row, int col)
{
    
    if (row < 0 || row >= ROWS || col < 0 || col >= COLS)
        return false;
    return true;

}

// checks if player can be allowed to move on a cell on the basis of insideMap
bool isWalkable(int row, int col)
{
    
    if (!insideMap(row, col))
        return false;
    if (gameMap[row][col] == cellWall)
        return false;
    return true;

}

// calculates remaining value of money
void countMoney()
{
    
    moneyRemaining = 0;
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            if (gameMap[r][c] == cellCoin)
                moneyRemaining += 1; // coins worth 1 point
            else if (gameMap[r][c] == cellCash)
                moneyRemaining += 10; // cash worth 10 points
        }
    }

}

// forgets all shadow visits from each block
void clearShadowVisits()
{

    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            shadowVisits[r][c] = 0;
        }
    }

}

// initiates the game and map
void startGame()
{

    // initial starting positions
    copySelectedMap();
    countMoney();
    playerRow = 1;
    playerCol = 1;
    shadowRow = ROWS - 2;
    shadowCol = COLS - 2;
    
    // resets the shadow's memory
    clearShadowVisits();
    
    // controls the movement of the shadow according to the best fit path (ignoring walls)
    if (gameMap[shadowRow][shadowCol] != cellFloor) {
        bool foundCell = false;
        for (int r = ROWS - 2; r > 0 && !foundCell; r--) {
            for (int c = COLS - 2; c > 0 && !foundCell; c--) {
                if (gameMap[r][c] == cellFloor) {
                    shadowRow = r;
                    shadowCol = c;
                    foundCell = true;
                }
            }
        }
    }
    
    // initial values of collectibles, score, time control variables
    playerLives = MaxLives;
    playerShields = 0;
    playerScore = 0;
    finalScore = 0;
    boostActive = false;
    boostEndTime = 0;

    // initial values of shadow
    currentShadowDelay = shadowStartDelay[selectedMap];
    gameStartTime = nowMs();
    nextPlayerMove = gameStartTime;
    nextShadowMove = gameStartTime + startGraceTime;
    shadowFreezeUntil = 0;
    currentScreen = screenGame;

    // clears any leftover key presses so the player does not move at once
    keyPressed('W');
    keyPressed('A');
    keyPressed('S');
    keyPressed('D');
    currentScreen = screenGame;

}

// controls item collision and affected values
void collectItem()
{

    int item = gameMap[playerRow][playerCol];
    
    // coin
    if (item == cellCoin) {
        playerScore += 1;
        moneyRemaining -= 1;
        gameMap[playerRow][playerCol] = cellFloor;
    }

    // cash
    else if (item == cellCash) {
        playerScore += 10;
        moneyRemaining -= 10;
        gameMap[playerRow][playerCol] = cellFloor;
    }

    // speed boost
    else if (item == cellBoost) {
        boostActive = true;
        boostEndTime = nowMs() + boostTime;
        gameMap[playerRow][playerCol] = cellFloor;
    }

    // shield
    else if (item == cellShield) {
        playerShields++;
        gameMap[playerRow][playerCol] = cellFloor;
    }

    // heart (collected only when a lift is missing)
    else if (item == cellHeart && playerLives < MaxLives) {
        playerLives++;
        gameMap[playerRow][playerCol] = cellFloor;
    }

    // checks if player has won
    if (moneyRemaining == 0) {
        finalScore = playerScore;
        currentScreen = screenWon;
    }

}

// controls usage of shield by pushing shadow back a few cells
void pushShadowBack (int steps)
{

    for (int i = 0; i < steps; i++) {
        bool moved = false;

        // player above shadow, so shadow moves down
        if (playerRow < shadowRow && isWalkable(shadowRow + 1, shadowCol)) {
            shadowRow++;
            moved = true;
        }

        // player below shadow, so shadow moves up
        else if (playerRow > shadowRow && isWalkable(shadowRow - 1, shadowCol)) {
            shadowRow--;
            moved = true;
        }

        // player left of shadow, so shadow moves right
        else if (playerCol < shadowCol && isWalkable(shadowRow, shadowCol + 1)) {
            shadowCol++;
            moved = true;
        }

        // player right of shadow, so shadow moves left
        else if (playerCol > shadowCol && isWalkable(shadowRow, shadowCol - 1)) {
            shadowCol--;
            moved = true;
        }

        // shadow is stuck against a wall
        if (!moved)
            return;
    }

}

// collision control between player and shadow
void checkCollision()
{
    // checks only when playing
    if (currentScreen != screenGame)
        return;

    // when shadow meets player
    if (playerRow == shadowRow && playerCol == shadowCol) {
        playerLives--;

        // game over
        if (playerLives <= 0) {
            playerLives = 0;
            finalScore = playerScore;
            currentScreen = screenLost;
        }

        // still alive
        else {
            playerRow = 1;
            playerCol = 1;
            shadowRow = ROWS - 2;
            shadowCol = COLS - 2;
            clearShadowVisits();

            // checks corners
            if (!isWalkable(shadowRow, shadowCol)) {
                bool foundCell = false;
                for (int r = ROWS - 2; r > 0 && !foundCell; r--) {
                    for (int c = COLS - 2; c > 0 && !foundCell; c--) {
                        // first walkable cell found
                        if (isWalkable(r, c)) {
                            shadowRow = r;
                            shadowCol = c;
                            foundCell = true;
                        }
                    }
                }
            }

            // freezes shadow briefly so the player can run
            shadowFreezeUntil = nowMs() + shadowFreezeTime;
            nextShadowMove = shadowFreezeUntil;
        }
    }

}

// controls up, down, right, left movement of player
void movePlayer (int direction)
{

    int newRow = playerRow;
    int newCol = playerCol;
    if (direction == 0)
        newRow--;
    else if (direction == 1)
        newRow++;
    else if (direction == 2)
        newCol--;
    else if (direction == 3)
        newCol++;

    // checks if blocked by wall or edge
    if (!isWalkable(newRow, newCol))
        return;

    // changes values depending on movement
    playerRow = newRow;
    playerCol = newCol;
    clearShadowVisits();
    collectItem();
    checkCollision();

}

// controls up, down, right, left movement of shadow
void moveShadow()
{

    // at the player position
    if (shadowRow == playerRow && shadowCol == playerCol)
        return;

    // track cell visits only for the current chase segment
    shadowVisits[shadowRow][shadowCol]++;

    // row and column change for each direction (up, down, left, right) + best fit
    int dRow[4] = {-1, 1, 0, 0};
    int dCol[4] = {0, 0, -1, 1};
    int bestDir = -1;
    int bestScore = 999999;

    // checks all 4 directions
    for (int i = 0; i < 4; i++) {
        int nr = shadowRow + dRow[i];
        int nc = shadowCol + dCol[i];

        // skips walls or edges
        if (!isWalkable(nr, nc))
            continue;

        // distance between player and shadow
        int dist = abs(playerRow - nr) + abs(playerCol - nc);
        int score = dist + shadowVisits[nr][nc] * 2; // removes revisited cells to avoid getting stuck in loops

        // updates score
        if (score < bestScore) {
            bestScore = score;
            bestDir = i;
        }
    }

    // checks if a valid direction was found and moves shadow in that direction
    if (bestDir != -1) {
        shadowRow += dRow[bestDir];
        shadowCol += dCol[bestDir];
    }

}

// updates values repeatedly in the game
bool updateGame()
{
    
    // current time + checks is screen needs redrawing
    int timeNow = nowMs();
    bool changed = false;

    // checks if boost time is over
    if (boostActive && timeNow >= boostEndTime) {
        boostActive = false;
        changed = true;
    }

    // checks change in values since the start of the game
    int secondsPassed = (timeNow - gameStartTime) / 1000;
    int speedChange = secondsPassed * shadowSpeedUp[selectedMap];
    currentShadowDelay = shadowStartDelay[selectedMap] - speedChange;

    // top speed of shadow
    if (currentShadowDelay < shadowMinDelay[selectedMap])
        currentShadowDelay = shadowMinDelay[selectedMap];

    // check if shadow is allowed to move now
    if (timeNow >= nextShadowMove && timeNow >= shadowFreezeUntil && currentScreen == screenGame) {
        // remembers old positions to detect movement
        int oldRow = shadowRow;
        int oldCol = shadowCol;
        moveShadow();
        checkCollision();
        nextShadowMove = timeNow + currentShadowDelay;

        // checks if shadow movement causes game to end
        if (oldRow != shadowRow || oldCol != shadowCol || currentScreen != screenGame)
            changed = true;
    }

    return changed;

}

// checks if shield is available + shadow moved backwards
void useShield()
{

    if (playerShields > 0 && currentScreen == screenGame) {
        playerShields--;
        pushShadowBack(pushOnCatch);
        shadowFreezeUntil = nowMs() + shadowFreezeTime;
        nextShadowMove = shadowFreezeUntil;
    }

}

// only accepts valid skin values and saves them
void choosePlayer (int skin) {
    if (skin >= 1 && skin <= 4)
        selectedSkin = skin;
}

// only accepts valid map values and saves them
void chooseMap (int map) {
    if (map >= 1 && map <= 3)
        selectedMap = map;
}

void numberToText (int number, char numberText[])
{

    if (number == 0) {
        numberText[0] = '0';
        numberText[1] = '\0';
        return;
    }
    if (number < 0)
        number = 0;

    char reverseText[12];
    int count = 0;

    // pulls digits off from the right
    while (number > 0) {
        reverseText[count] = (char)('0' + number % 10); // last digit as a character
        number = number / 10;                           // drop the last digit
        count++;
    }

    // position in the final text
    int i = 0;

    // copies digits back in the correct order
    while (count > 0) {
        numberText[i] = reverseText[count - 1];
        i++;
        count--;
    }

    // end of character array
    numberText[i] = '\0';

}

void drawValueText (int x, int y, const char* label, int value, int fontSize, COLORREF color)
{

    // final text, position, copies label
    char valueText[80];
    char numberText[12];
    int i = 0;
    while (label[i] != '\0' && i < 55) {
        valueText[i] = label[i];
        i++;
    }

    // converts the number into text and adds the number after the label
    numberToText(value, numberText);
    int j = 0;
    while (numberText[j] != '\0' && i < 78) {
        valueText[i] = numberText[j];
        i++;
        j++;
    }

    // end of character array + draws the combined text
    valueText[i] = '\0';                                // end of string
    drawText(x, y, valueText, fontSize, color);         // draw the combined text
}

// shows the saved score on win / lose pages
void drawFinalScore(int y) {
    drawValueText(1745, y, "FINAL SCORE: ", finalScore, 50, black);
}

// draws the header bar
void drawHUD() {

    // top bar background
    myRect(45, 25, 3795, 135, RGB(32, 34, 42), RGB(54, 58, 70));

    // hearts (filled / unfilled)
    for (int i = 0; i < MaxLives; i++) {
        drawLives(100 + i * 95, 46, 68, i < playerLives);
    }

    // shield available to be used
    int shieldStartX = 460;
    for (int i = 0; i < playerShields; i++) { 
        drawShield(shieldStartX + i * 90, 42, 76);
    }

    // boost (immediately activated when collected by the player)
    if (boostActive) {
        int boostX = shieldStartX + playerShields * 90 + 40;
        drawSpeedBoost(boostX, 42, 76);
    }

    // current score and remaining money
    drawValueText(3250, 55, "Score: ", playerScore, 45, white);
    drawValueText(3450, 55, "Money Left: ", moneyRemaining, 45, white);

}

// draws player and shadow
void drawEntities() {

    // coordinates
    int playerX = marginX + playerCol * blockSize + 15;
    int playerY = marginY + playerRow * blockSize + 15;
    int shadowX = marginX + shadowCol * blockSize + 15;
    int shadowY = marginY + shadowRow * blockSize + 15;

    // functions used to draw player and shadow
    drawShadow(selectedSkin, shadowX, shadowY, 110);
    drawPlayer(selectedSkin, playerX, playerY, 110);

}

// displays all the graphis
void drawGameScreen() {

    drawMap(gameMap);
    drawHUD();
    drawEntities();

}

// picks the right screen to display depending on button values
void drawScreen (int screen)
{

    if (screen == screenMenu)
        menuPage();
    else if (screen == screenInstructions)
        instructionsPage();
    else if (screen == screenPlayer)
        choosePlayerPage();
    else if (screen == screenMap)
        chooseMapPage();
    else if (screen == screenGame)
        drawGameScreen();
    else if (screen == screenWon)
        youWonPage(selectedSkin);
    else if (screen == screenLost)
        youLostPage(selectedSkin);

}

int main()
{
    
    // copied this code from AI because the cursor on the screen would hide the graphics
    HANDLE hInput = GetStdHandle(STD_INPUT_HANDLE);
    DWORD prev_mode; // preview mode

    // stops the input cursor and line from being displayed
    GetConsoleMode(hInput, &prev_mode);
    SetConsoleMode(hInput, ENABLE_EXTENDED_FLAGS | (prev_mode & ~ENABLE_QUICK_EDIT_MODE));
    
    // opens the console in full screen and gives it time to resize
    ShowWindow(GetConsoleWindow(), SW_MAXIMIZE);
    Sleep(1000);
    
    // loop control variables
    bool running = true;
    int shownScreen = -1;
    bool wasBoostKeyDown = false;

    // main game loop
    while (running) {
        
        // redraws the screen if it changes
        if (currentScreen != shownScreen) {
            if (currentScreen == screenExit)
                drawScreen(previousScreen);
            else
                drawScreen(currentScreen);
            if (currentScreen == screenExit)
                exitConfirmationWindow();
            shownScreen = currentScreen;
        }

        // exit pop-up controls
        if (currentScreen == screenExit) {
            if (keyPressed('Y'))
                running = false;
            else if (keyPressed('N'))
                currentScreen = previousScreen;
        }

        // main menu controls
        else if (currentScreen == screenMenu) {
            if (keyPressed('0'))
                startGame();
            else if (keyPressed('1'))
                currentScreen = screenInstructions;
            else if (keyPressed('2'))
                currentScreen = screenPlayer;
            else if (keyPressed('3'))
                currentScreen = screenMap;
            else if (keyPressed(VK_ESCAPE)) {
                previousScreen = currentScreen;
                currentScreen = screenExit;
            }
        }

        // instructions page controls
        else if (currentScreen == screenInstructions) {
            if (keyPressed('1'))
                currentScreen = screenMenu;
            else if (keyPressed(VK_ESCAPE)) {
                previousScreen = currentScreen;
                currentScreen = screenExit;
            }
        }

        // choose player page controls
        else if (currentScreen == screenPlayer) {
            if (keyPressed('1')) {
                choosePlayer(1);
                currentScreen = screenMenu;
            }
            else if (keyPressed('2')) {
                choosePlayer(2);
                currentScreen = screenMenu;
            }
            else if (keyPressed('3')) {
                choosePlayer(3);
                currentScreen = screenMenu;
            }
            else if (keyPressed('4')) {
                choosePlayer(4);
                currentScreen = screenMenu;
            }
            else if (keyPressed('0'))
                currentScreen = screenMenu;
            else if (keyPressed(VK_ESCAPE)) {
                previousScreen = currentScreen;
                currentScreen = screenExit;
            }
        }

        // choose map page controls
        else if (currentScreen == screenMap) {
            if (keyPressed('1')) {
                chooseMap(1);
                currentScreen = screenMenu;
            }
            else if (keyPressed('2')) {
                chooseMap(2);
                currentScreen = screenMenu;
            }
            else if (keyPressed('3')) {
                chooseMap(3);
                currentScreen = screenMenu;
            }
            else if (keyPressed('0'))
                currentScreen = screenMenu;
            else if (keyPressed(VK_ESCAPE)) {
                previousScreen = currentScreen;
                currentScreen = screenExit;
            }
        }

        // gameplay controls and updates
        else if (currentScreen == screenGame) {

            // remembers if a key was held during boost
            static bool wasBoostKeyDown = false;
            bool redraw = false;

            // previous player and shadow positions
            int prevPlayerRow = playerRow, prevPlayerCol = playerCol;
            int prevShadowRow = shadowRow, prevShadowCol = shadowCol;

            // pause and ask for exit confirmation
            if (keyPressed(VK_ESCAPE)) {
                wasBoostKeyDown = false;
                previousScreen = currentScreen;
                currentScreen = screenExit;
            }

            else {
                // shield
                if (keyPressed(VK_SPACE)) {
                    useShield();
                    redraw = true;
                }

                // current time for the frame
                int timeNow = nowMs();
                int delay = playerDelay;
                if (boostActive)
                    delay = playerDelayBoost;

                // boosted movement
                if (boostActive) {
                    int direction = -1;
                    if (keyDown('W'))
                        direction = 0;
                    else if (keyDown('S'))
                        direction = 1;
                    else if (keyDown('A'))
                        direction = 2;
                    else if (keyDown('D'))
                        direction = 3;

                    // when a move key is held
                    if (direction != -1) {
                        if (!wasBoostKeyDown) {
                            movePlayer(direction);
                            nextPlayerMove = timeNow + 180;
                            if (prevPlayerRow != playerRow || prevPlayerCol != playerCol || currentScreen != screenGame)
                                redraw = true;
                        }

                        else if (timeNow >= nextPlayerMove) {
                            movePlayer(direction);
                            nextPlayerMove = timeNow + delay;
                            if (prevPlayerRow != playerRow || prevPlayerCol != playerCol || currentScreen != screenGame)
                                redraw = true;
                        }

                        // key is now being held
                        wasBoostKeyDown = true;
                    }

                    else
                        wasBoostKeyDown = false;
                }

                // normal movement: one step per key
                else {
                    wasBoostKeyDown = false;
                    if (timeNow >= nextPlayerMove) {
                        int direction = -1;
                        if (keyPressed('W'))
                            direction = 0;
                        else if (keyPressed('S'))
                            direction = 1;
                        else if (keyPressed('A'))
                            direction = 2;
                        else if (keyPressed('D'))
                            direction = 3;

                        if (direction != -1) {
                            movePlayer(direction);
                            
                            // schedules the next allowed step
                            nextPlayerMove = timeNow + delay;
                            if (prevPlayerRow != playerRow || prevPlayerCol != playerCol || currentScreen != screenGame)
                                redraw = true;
                        }
                    }
                }

                // updates shadow, boost timer, speed
                if (updateGame())
                    redraw = true;

                // only redraws the cells that changed
                if (redraw && currentScreen == screenGame) {
                    drawCell(gameMap, prevPlayerRow, prevPlayerCol);
                    drawCell(gameMap, prevShadowRow, prevShadowCol);
                    drawCell(gameMap, playerRow, playerCol);
                    drawHUD();
                    drawEntities();
                }

            }

        }

        // win and lose page controls
        else if (currentScreen == screenWon || currentScreen == screenLost) {
            if (keyPressed('0'))
                startGame();
            else if (keyPressed('1'))
                currentScreen = screenMenu;
            else if (keyPressed(VK_ESCAPE)) {
                previousScreen = currentScreen;
                currentScreen = screenExit;
            }
        }

        // short pause so the loop does not hog the cpu
        Sleep(10);

    }

    // finally
    return 0;
    
}