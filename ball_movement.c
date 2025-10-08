/*********************************************************
 * ball_movement.c
 *
 * Implements the state diagram for the ball's movement
 * Only a few states are completed, refer to the CW description
 * to find out about the remaining states
 *
 * Created on: Mar 2024
 * Author: S Carlin (GCU)
 *********************************************************/
#include "ball_movement.h"
#include "general_settings.h"
#include "hal_lcd.h"
#include "msp430f5438a.h"



int top_wall_reached()
{
    if(yBall <= BALL_RADIUS) //up wall reached
    {
        yBall = 1+BALL_RADIUS; //do not overwrite the wall
        return 1;
    }
    else return 0;
}

int bottom_wall_reached()
{
    if (yBall >= LCD_ROW - 1 - BALL_RADIUS) // bottom wall reached
    {
        yBall = LCD_ROW - 2 - BALL_RADIUS; // do not overwrite the bottom wall
        return 1;
    }
    else
        return 0; // bottom wall not reached
}



int right_wall_reached()
{
    if(xBall >= LCD_COL-1-BALL_RADIUS) //right wall reached
    {
        xBall = LCD_COL-2-BALL_RADIUS; //do not overwrite right wall/racket
        return 1;
    }
    else return 0; //right wall not reached
}

int left_wall_reached()
{
    if(xBall <= BALL_RADIUS)  //left wall reached
    {
        xBall = 1+BALL_RADIUS; //do not overwrite wall/racket1
        return 1;
    }
    else return 0; //right wall not reached
}

int P1_racket_hit() //check ball vs left racket
{
 if( (yBall <= (yR1 + HALF_RACKET_SIZE)) && (yBall >= (yR1 - HALF_RACKET_SIZE)) )
     {
          return 1;
     }
     else
         return 0;
}

int P2_racket_hit() // Check ball vs right racket
{
    if ((yBall <= (yR2 + HALF_RACKET_SIZE)) && (yBall >= (yR2 - HALF_RACKET_SIZE)))
    {
        return 1; // Indicates a hit
    } else {
        return 0; // Indicates no hit
    }
}


//Update the state and position of the ball
//(CPU is awaken by TimerA1 interval ints)
void ball_update(void)
{
 //calculate new position and bouncing
 switch(ballState)
 {
 //*** X is going right and Y is going down***

  case 0: //"Start" state, init ball position
          yBall = LCD_ROW >> 1;
          xBall = LCD_COL >> 1;
          xBall_old2 = xBall;
          yBall_old2 = yBall;
          xBall_old = xBall;
          yBall_old = yBall;
          //choose next state to start ball movement
          ballState = 8;
          break;
  case 1: //move Right
          xBall = xBall + 2;
          //check left wall reached
                     if(right_wall_reached())
                     {
                       //If racket is here bounce, otherwise it's a goal
                       if(P2_racket_hit())
                       {
                          if(R2Dir == UP) //up effect on ball
                          { ballState = 7; }
                          else
                          {
                              if(R2Dir == DOWN) //down effect on ball
                               {   ballState = 9; }
                              else //no effect, normal bounce
                               {   ballState = 8; }
                          }

                       }
                       else if (Players == 1){
                           ballState = 8;
                       }
                       else //Goal! Player 1 missed the ball
                        { ballState = 15; }
                     }
                     break;
  case 2: //move X +2 and Y (-1)
          xBall = xBall + 2;
          yBall = yBall - 1;
          // Check top wall bounce
                     if (top_wall_reached())
                     {
                         ballState = 14; // Top wall hit, bounce to 14
                     }
                     else if (right_wall_reached())
                     {
                         // If racket is here, bounce; otherwise, it's a goal
                         if (P2_racket_hit())
                         {
                             if (R2Dir == UP) // Up effect on ball
                             {
                                 ballState = 7;
                             }
                             else
                             {
                                 if (R2Dir == DOWN) // Down effect on ball
                                 {
                                     ballState = 9;
                                 }
                                 else // No effect, normal bounce
                                 {
                                     ballState = 8;
                                 }
                             }
                         }
                         else if (Players == 1){
                                                    ballState = 8;
                                                }
                         else // Goal! Player 1 missed the ball
                         {
                             ballState = 15;
                         }
                     }
                     break;
  case 3: //move X +2 and Y (-2)
      xBall = xBall + 2;
      yBall = yBall - 2;
      // Check top wall bounce
                           if (top_wall_reached())
                           {
                               ballState = 13; // Top wall hit, bounce to 14
                           }
                           else if (right_wall_reached())
                           {
                               // If racket is here, bounce; otherwise, it's a goal
                               if (P2_racket_hit())
                               {
                                   if (R2Dir == UP) // Up effect on ball
                                   {
                                       ballState = 6;
                                   }
                                   else
                                   {
                                       if (R2Dir == DOWN) // Down effect on ball
                                       {
                                           ballState = 10;
                                       }
                                       else // No effect, normal bounce
                                       {
                                           ballState = 8;
                                       }
                                   }
                               }
                               else if (Players == 1){
                                                          ballState = 8;
                                                      }
                               else // Goal! Player 1 missed the ball
                               {
                                   ballState = 15;
                               }
                           }
                           break;

  case 4://move X +1 and Y (-2)
      xBall = xBall + 1;
      yBall = yBall - 2;
      // Check top wall bounce
                           if (top_wall_reached())
                           {
                               ballState = 12; // Top wall hit, bounce to 14
                           }
                           else if (right_wall_reached())
                           {
                               // If racket is here, bounce; otherwise, it's a goal
                               if (P2_racket_hit())
                               {
                                   if (R2Dir == UP) // Up effect on ball
                                   {
                                       ballState = 5;
                                   }
                                   else
                                   {
                                       if (R2Dir == DOWN) // Down effect on ball
                                       {
                                           ballState = 11;
                                       }
                                       else // No effect, normal bounce
                                       {
                                           ballState = 8;
                                       }
                                   }
                               }
                               else if (Players == 1){
                                                          ballState = 8;
                                                      }
                               else // Goal! Player 1 missed the ball
                               {
                                   ballState = 15;
                               }
                           }
                           break;

  case 5://move X (-1) and Y (-2)
      xBall = xBall - 1;
      yBall = yBall - 2;
      // Check top wall bounce
            if (top_wall_reached())
            {
                ballState = 11; // Top wall hit, bounce to 14
            }
            else if (left_wall_reached())
            {
                // If racket is here, bounce; otherwise, it's a goal
                if (P1_racket_hit())
                {
                    if (R1Dir == UP) // Up effect on ball
                    {
                        ballState = 4;
                    }
                    else
                    {
                        if (R1Dir == DOWN) // Down effect on ball
                        {
                            ballState = 12;
                        }
                        else // No effect, normal bounce
                        {
                            ballState = 1;
                        }
                    }
                }
                else // Goal! Player 1 missed the ball
                {
                    ballState = 16;
                }
            }
            break;

  case 6://move X (-2) and Y (-2)
      xBall = xBall - 2;
      yBall = yBall - 2;
      // Check top wall bounce
            if (top_wall_reached())
            {
                ballState = 10; // Top wall hit, bounce to 14
            }
            else if (left_wall_reached())
            {
                // If racket is here, bounce; otherwise, it's a goal
                if (P1_racket_hit())
                {
                    if (R1Dir == UP) // Up effect on ball
                    {
                        ballState = 3;
                    }
                    else
                    {
                        if (R1Dir == DOWN) // Down effect on ball
                        {
                            ballState = 13;
                        }
                        else // No effect, normal bounce
                        {
                            ballState = 1;
                        }
                    }
                }
                else // Goal! Player 1 missed the ball
                {
                    ballState = 16;
                }
            }
            break;

  case 7: // Move X (-2) and Y (-1)
      xBall = xBall - 2;
      yBall = yBall - 1;

      // Check top wall bounce
      if (top_wall_reached())
      {
          ballState = 9; // Top wall hit, bounce to 14
      }
      else if (left_wall_reached())
      {
          // If racket is here, bounce; otherwise, it's a goal
          if (P1_racket_hit())
          {
              if (R1Dir == UP) // Up effect on ball
              {
                  ballState = 2;
              }
              else
              {
                  if (R1Dir == DOWN) // Down effect on ball
                  {
                      ballState = 14;
                  }
                  else // No effect, normal bounce
                  {
                      ballState = 1;
                  }
              }
          }
          else // Goal! Player 1 missed the ball
          {
              ballState = 16;
          }
      }
      break;


  case 8: //move Left
           xBall = xBall - 2;
           //check left wall reached
           if(left_wall_reached())
           {
             //If racket is here bounce, otherwise it's a goal
             if(P1_racket_hit())
             {
                if(R1Dir == UP) //up effect on ball
                { ballState = 2; }
                else
                {
                    if(R1Dir == DOWN) //down effect on ball
                     {   ballState = 14; }
                    else //no effect, normal bounce
                     {   ballState = 1; }
                }
             }
             else //Goal! Player 1 missed the ball
              { ballState = 16; }
           }
           break;
  case 9: //move X (-2) and Y +1
      xBall = xBall - 2;
      yBall = yBall + 1;
      // Check top wall bounce
            if (bottom_wall_reached())
            {
                ballState = 7; // Top wall hit, bounce to 14
            }
            else if (left_wall_reached())
            {
                // If racket is here, bounce; otherwise, it's a goal
                if (P1_racket_hit())
                {
                    if (R1Dir == UP) // Up effect on ball
                    {
                        ballState = 2;
                    }
                    else
                    {
                        if (R1Dir == DOWN) // Down effect on ball
                        {
                            ballState = 14;
                        }
                        else // No effect, normal bounce
                        {
                            ballState = 1;
                        }
                    }
                }
                else // Goal! Player 1 missed the ball
                {
                    ballState = 16;
                }
            }
            break;
  case 10://move X (-2) and Y +2
      xBall = xBall - 2;
      yBall = yBall + 2;
      // Check top wall bounce
            if (bottom_wall_reached())
            {
                ballState = 6; // Top wall hit, bounce to 14
            }
            else if (left_wall_reached())
            {
                // If racket is here, bounce; otherwise, it's a goal
                if (P1_racket_hit())
                {
                    if (R1Dir == UP) // Up effect on ball
                    {
                        ballState = 3;
                    }
                    else
                    {
                        if (R1Dir == DOWN) // Down effect on ball
                        {
                            ballState = 13;
                        }
                        else // No effect, normal bounce
                        {
                            ballState = 1;
                        }
                    }
                }
                else // Goal! Player 1 missed the ball
                {
                    ballState = 16;
                }
            }
            break;
  case 11://move X (-1) and Y +2
      xBall = xBall - 1;
      yBall = yBall + 2;
      // Check top wall bounce
            if (bottom_wall_reached())
            {
                ballState = 5; // Top wall hit, bounce to 14
            }
            else if (left_wall_reached())
            {
                // If racket is here, bounce; otherwise, it's a goal
                if (P1_racket_hit())
                {
                    if (R1Dir == UP) // Up effect on ball
                    {
                        ballState = 4;
                    }
                    else
                    {
                        if (R1Dir == DOWN) // Down effect on ball
                        {
                            ballState = 12;
                        }
                        else // No effect, normal bounce
                        {
                            ballState = 1;
                        }
                    }
                }
                else // Goal! Player 1 missed the ball
                {
                    ballState = 16;
                }
            }
            break;
  case 12://move X +1 and Y +2
      xBall = xBall + 1;
      yBall = yBall + 2;
      // Check top wall bounce
                 if (bottom_wall_reached())
                 {
                     ballState = 4; // Top wall hit, bounce to 14
                 }
                 else if (right_wall_reached())
                 {
                     // If racket is here, bounce; otherwise, it's a goal
                     if (P2_racket_hit())
                     {
                         if (R2Dir == UP) // Up effect on ball
                         {
                             ballState = 5;
                         }
                         else
                         {
                             if (R2Dir == DOWN) // Down effect on ball
                             {
                                 ballState = 11;
                             }
                             else // No effect, normal bounce
                             {
                                 ballState = 8;
                             }
                         }
                     }
                     else if (Players == 1){
                                                ballState = 8;
                                            }
                     else // Goal! Player 1 missed the ball
                     {
                         ballState = 15;
                     }
                 }
                 break;
  case 13://move X +2 and Y +2
      xBall = xBall + 2;
      yBall = yBall + 2;
      // Check top wall bounce
                 if (bottom_wall_reached())
                 {
                     ballState = 3; // Top wall hit, bounce to 14
                 }
                 else if (right_wall_reached())
                 {
                     // If racket is here, bounce; otherwise, it's a goal
                     if (P2_racket_hit())
                     {
                         if (R2Dir == UP) // Up effect on ball
                         {
                             ballState = 6;
                         }
                         else
                         {
                             if (R2Dir == DOWN) // Down effect on ball
                             {
                                 ballState = 10;
                             }
                             else // No effect, normal bounce
                             {
                                 ballState = 8;
                             }
                         }
                     }
                     else if (Players == 1){
                                                ballState = 8;
                                            }
                     else // Goal! Player 1 missed the ball
                     {
                         ballState = 15;
                     }
                 }
                 break;
  case 14://move X +2 and Y +1
      xBall = xBall + 2;
      yBall = yBall + 1 ;
      // Check top wall bounce
                 if (bottom_wall_reached())
                 {
                     ballState = 2; // Top wall hit, bounce to 14
                 }
                 else if (right_wall_reached())
                 {
                     // If racket is here, bounce; otherwise, it's a goal
                     if (P2_racket_hit())
                     {
                         if (R2Dir == UP) // Up effect on ball
                         {
                             ballState = 7;
                         }
                         else
                         {
                             if (R2Dir == DOWN) // Down effect on ball
                             {
                                 ballState = 9;
                             }
                             else // No effect, normal bounce
                             {
                                 ballState = 8;
                             }
                         }
                     }
                     else if (Players == 1){
                                                ballState = 8;
                                            }
                     else // Goal! Player 1 missed the ball
                     {
                         ballState = 15;
                     }
                 }
                 break;
  case 15: // Right-hand player missed the ball!
      P1OUT |= BIT0;  // Turn on LED2 (P4.7)
      P1OUT &= ~BIT1;
      // A very simplistic game end handling
      halLcdClearScreen(); // CLEAR SCREEN


      player1_score++;

      if (player1_score >= 11) {
          halLcdPrintLine("Player 1 Wins", 6, OVERWRITE_TEXT);
          halLcdPrintLine("Reset to start", 7, OVERWRITE_TEXT);//PRINT MESSAGE
          TA1CTL= TA1CTL & ~(BIT5 + BIT4); //MC=00 (bits 5,4)
      } else {
          halLcdPrintLine(" GOAL PLAYER 1", 4, OVERWRITE_TEXT); // PRINT MESSAGE
          P1DIR |= BIT0;  // Set P4.7 as an output
          halLcdClearScreen();
          GameStartInit();
      }
      break;

  case 16: // Left-hand player missed the ball!
      P1OUT |= BIT1;  // Turn on LED2 (P4.7)
      P1OUT &= ~BIT0;
      // A very simplistic game end handling
      halLcdClearScreen(); // CLEAR SCREEN

      player2_score++;

      if (player2_score >= 11) {
          halLcdPrintLine("Player 2 Wins", 6, OVERWRITE_TEXT);
          halLcdPrintLine("Reset to start", 7, OVERWRITE_TEXT);//PRINT MESSAGE
          TA1CTL= TA1CTL & ~(BIT5 + BIT4); //MC=00 (bits 5,4)
      } else {
          halLcdPrintLine("GOAL PLAYER 2", 4, OVERWRITE_TEXT); // PRINT MESSAGE
          P1DIR |= BIT0;  // Set P4.7 as an output
          halLcdClearScreen();
          GameStartInit();
      }


          break;
 }
}
