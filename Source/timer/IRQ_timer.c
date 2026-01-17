/*********************************************************************************************************
**--------------File Info---------------------------------------------------------------------------------
** File name:           IRQ_timer.c
** Last modified Date:  2014-09-25
** Last Version:        V1.00
** Descriptions:        functions to manage T0 and T1 interrupts
** Correlated files:    timer.h
**--------------------------------------------------------------------------------------------------------
*********************************************************************************************************/
#include <string.h>
#include "LPC17xx.h"
#include "timer.h"
#include "../GLCD/GLCD.h" 
#include "../TouchPanel/TouchPanel.h"
#include <stdio.h> /*for sprintf*/
#include "GLCD.h"

/******************************************************************************
** Function name:		Timer0_IRQHandler
**
** Descriptions:		Timer/Counter 0 interrupt handler
**
** parameters:			None
** Returned value:		None
**
******************************************************************************/

#define ROWS 30
#define COLS 18

extern int score;
extern int seconds;
extern int Pause;
volatile int temp1;
volatile int change=0;
extern int countPills;
extern int scary; 
extern int scaryTime;
extern int respawnTime;
extern int ghostX;
extern int ghostY;
extern int maze[ROWS][COLS];

uint16_t SinTable[45] =                                       /* ÕýÏÒ±í                       */
{
    410, 467, 523, 576, 627, 673, 714, 749, 778,
    799, 813, 819, 817, 807, 789, 764, 732, 694, 
    650, 602, 550, 495, 438, 381, 324, 270, 217,
    169, 125, 87 , 55 , 30 , 12 , 2  , 0  , 6  ,   
    20 , 41 , 70 , 105, 146, 193, 243, 297, 353
};



void TIMER0_IRQHandler (void)
{
	/*char score_str[15];
	if (seconds>0) {
		sprintf(score_str, "%d", score);
		GUI_Text(45, 280, (uint8_t *) score_str, Blue, Black);
	}
	reset_RIT(); */
	disable_timer(3);
	LPC_TIM0->IR = 1;			// clear interrupt flag 

  return;
}


/******************************************************************************
** Function name:		Timer1_IRQHandler
**
** Descriptions:		Timer/Counter 1 interrupt handler
**
** parameters:			None
** Returned value:		None
**
******************************************************************************/
void TIMER1_IRQHandler (void)
{  	

	//current time
	char time[15];
	if (seconds < 10) {sprintf(time, "0%ds", seconds);}
	else {sprintf(time, "%ds", seconds);}
	
	//ghost faster
 if(seconds == 30){
  LPC_TIM2->TC = 0;   //reset timer 2
  LPC_TIM2->MR0 = 0x00593870;  
 }
 //ghost respawn (3s)
 if((respawnTime - seconds) == 3 && scary == 1){
  createGhost(Red, 13, 8);
  ghostX = 13;
  ghostY = 8;
  maze[12][7] = 0;
  maze[12][8] = 0;
  scary = 0;
  enable_timer(2);
 }
 //ghost angry (10s)
 if((scaryTime - seconds) == 10 && scary == 1){
  createGhost(Red, ghostX, ghostY);
  scary = 0;
 }
 
	//victory
	if(countPills <= 0){
		disable_RIT();
		disable_timer(0);
		disable_timer(1);
		disable_timer(2);
		char win[10]="Victory!";
		LCD_Clear(Black);
		GUI_Text(80, 150, (uint8_t *)win, Yellow, Black);
		seconds = -1;
	}
	


	if (seconds == 0) {
		//GameOver
		//disable_timer(0);
		disable_timer(1);
		disable_timer(2);
		char win[10]="Game Over!";
		LCD_Clear(Black);
		GUI_Text(80, 150, (uint8_t *)win, Red, Black);
		//disable_RIT();
		seconds = -1;
		reset_RIT();
	}
	else if (seconds>0){
		if (Pause == 1){
			temp1 = LPC_TIM1->TC;
			change = 1;
		}
		else if (change == 1) {
			LPC_TIM1->TC = temp1;
			GUI_Text(120, 300, (uint8_t *)time, Blue, Black);
			seconds = seconds-1;
			change = 0;
		}
		else {
			GUI_Text(120, 300, (uint8_t *)time, Blue, Black);
			seconds = seconds-1;
		}
	}
	LPC_TIM1->IR = 1; 			/* clear interrupt flag */
	reset_RIT();
  return;
}


void TIMER2_IRQHandler (void)
{
	if(seconds > 0) {  
	
	char score_str[15];
	if (seconds>0) {
		sprintf(score_str, "%d", score);
		GUI_Text(45, 280, (uint8_t *) score_str, Blue, Black);
	}
	
	moveGhost(); 
	
	}
	LPC_TIM2->IR = 1;			/* clear interrupt flag */
	reset_RIT();
}

void TIMER3_IRQHandler (void)
{
	static int sineticks=0;
	/* DAC management */	
	static int currentValue; 
	currentValue = SinTable[sineticks];
	currentValue -= 410;
	currentValue /= 1;
	currentValue += 410;
	LPC_DAC->DACR = currentValue <<6;
	sineticks++;
	if(sineticks==45) sineticks=0;

	
  LPC_TIM3->IR = 1;			/* clear interrupt flag */
	//reset_RIT();
  return;
}

/******************************************************************************
**                            End Of File
******************************************************************************/
