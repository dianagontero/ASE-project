/****************************************Copyright (c)****************************************************
**                                      
**                                 http://www.powermcu.com
**
**--------------File Info---------------------------------------------------------------------------------
** File name:               main.c
** Descriptions:            The GLCD application function
**
**--------------------------------------------------------------------------------------------------------
** Created by:              AVRman
** Created date:            2010-11-7
** Version:                 v1.0
** Descriptions:            The original version
**
**--------------------------------------------------------------------------------------------------------
** Modified by:             Paolo Bernardi
** Modified date:           03/01/2020
** Version:                 v2.0
** Descriptions:            basic program for LCD and Touch Panel teaching
**
*********************************************************************************************************/

/* Includes ------------------------------------------------------------------*/
#include "LPC17xx.h"
#include "GLCD/GLCD.h" 
#include "TouchPanel/TouchPanel.h"
#include "timer/timer.h"
#include "joystick/joystick.h"
#include "button_EXINT/button.h"
#include <stdlib.h>
#include <stdbool.h>
#include "RIT/RIT.h"


#ifdef SIMULATOR
extern uint8_t ScaleFlag; // <- ScaleFlag needs to visible in order for the emulator to find the symbol (can be placed also inside system_LPC17xx.h but since it is RO, it needs more work)
#endif

volatile int pacmanX = 15;
volatile int pacmanY = 8;
volatile int score=0;
volatile int seconds = 60;
volatile int ghostX = 13;
volatile int ghostY = 8;
int main(void)
{
  SystemInit();  												/* System Initialization (i.e., PLL)  */
  LCD_Initialization();
	LCD_Clear(Black);
	BUTTON_init();
	//init_timer(0, 0x004C4B40); //timer for score: 200ms
	init_timer(1, 0x017D7840); //timer: 1s
  init_timer(2, 0x008D5B40);  //timer for ghost
	joystick_init();									
	createMaze();
	GUI_Text(90, 100, (uint8_t *) "Pause", Blue, White);
	createPacman(pacmanX, pacmanY, 0);
	createGhost(Red, ghostX, ghostY);
	init_RIT(0x00989680);									/* RIT Initialization 50 msec */
	GUI_Text(0, 300, (uint8_t *) "Remaining Time:", Blue, Black);
	GUI_Text(0, 280, (uint8_t *) "Score:", Blue, Black);
	GUI_Text(110, 280, (uint8_t *) "Remaining Lives:", Blue, Black);
	createLife();
	enable_RIT();	
	ADC_init();
	LPC_SC->PCON |= 0x1;									/* power-down	mode										*/
	LPC_SC->PCON &= ~(0x2);				
	
	LPC_PINCON->PINSEL1 |= (1<<21);
	LPC_PINCON->PINSEL1 &= ~(1<<20);
	LPC_GPIO0->FIODIR |= (1<<26);
  while (1)	
  {
			if (LPC_RIT->RICOUNTER > 0x00989680 ) 
		{LPC_RIT->RICOUNTER = 0;}
		__ASM("wfi");
  }
}

/*********************************************************************************************************
      END FILE
*********************************************************************************************************/
