/*********************************************************************************************************
**--------------File Info---------------------------------------------------------------------------------
** File name:           IRQ_RIT.c
** Last modified Date:  2014-09-25
** Last Version:        V1.00
** Descriptions:        functions to manage T0 and T1 interrupts
** Correlated files:    RIT.h
**--------------------------------------------------------------------------------------------------------
*********************************************************************************************************/
#include "LPC17xx.h"
#include "RIT.h"
#include "timer/timer.h"
#include "GLCD/GLCD.h"
#include <stdio.h>
#include "AsciiLib.h"

/******************************************************************************
** Function name:		RIT_IRQHandler
**
** Descriptions:		REPETITIVE INTERRUPT TIMER handler
**
** parameters:			None
** Returned value:		None
**
******************************************************************************/
volatile int start=1;
volatile int count=1; //starting in pause mode
volatile int tempDir=0;
volatile int Pause=1; //starting in pause mode
volatile int down=0;
volatile int direction=0;
extern int seconds;
extern int ghostX;
extern int ghostY;
extern int scary;
extern int pacmanX;
extern int pacmanY;

#define RIT_SEMIMINIMA 8
#define RIT_MINIMA 16
#define RIT_INTERA 32

#define UPTICKS 1

NOTE song[] = 
{
	//1
	 {C3,time_semicroma},
	 {C4,time_semicroma},
	 {G3,time_semicroma}, 
	 {E3,time_semicroma},
	 {C4,time_semicroma},
	 {G3,time_semicroma},
	 {E3,time_croma},
	 //2
	 {CS3,time_semicroma},
	 {CS4,time_semicroma},
	 {GS3,time_semicroma}, 
	 {E3,time_semicroma},
	 {CS4,time_semicroma},
	 {GS3,time_semicroma},
	 {E3,time_croma},
	 	 //3
	 {C3,time_semicroma},
	 {C4,time_semicroma},
	 {G3,time_semicroma}, 
	 {E3,time_semicroma},
	 {C4,time_semicroma},
	 {G3,time_semicroma},
	 {E3,time_croma},
	 //4
	 {FS3,time_biscroma},//sol diesis
	 {F3,time_biscroma},
	 {GS3,time_biscroma},
	 {GS3,time_biscroma},//la diesis
	 {A3,time_biscroma},
	 {AS3,time_biscroma},
	 {AS3,time_biscroma},//si diesis
	 {A3,time_biscroma},
	 {C4,time_semicroma},
	 {C4,time_semicroma}

};
NOTE ingame[]=
{
	//da fare in ripetizione
	{C2,time_biscroma},
	{D2,time_biscroma},
	{C2,time_biscroma},
	{D2,time_biscroma}
};


NOTE death[]=
{
	//mi fa re# re do -1 sol# fa# -1 do# do#
	{E3,time_biscroma},
	{F3,time_biscroma},
	{DS3,time_biscroma},
	{D3,time_biscroma},
	{C3,time_biscroma},
	{GS2,time_biscroma},
	{FS2,time_biscroma},
	{pause,time_biscroma},
	{pause,time_biscroma},
	{CS1,time_biscroma},
	{C1,time_semicroma}
};

void RIT_IRQHandler (void){		
	
	if (start == 1) {
		static int currentNote = 0;
		static int ticks = 0;
		if(!isNotePlaying())
		{
			++ticks;
			if(ticks == UPTICKS)
			{
				ticks = 0;
				playNote(song[currentNote++]);
			}
			
		}
	}
	else {}
	
	if (seconds<0) {
			static int ticks = 0;
	    static int currentNote1;
		  reset_RIT();
		  enable_RIT();
			if(!isNotePlaying())
			{
				++ticks;
				if(ticks == UPTICKS)
				{
					ticks = 0;
					playNote(death[currentNote1++]);
			}
		
		}
	}

	else {
	
	static int up=0;
	static int position=0;	
	volatile int w=0;	
	if(down>=1){ 					//every 50 ms
		if((LPC_GPIO2->FIOPIN & (1<<10)) == 0){   //int0
			switch(down){ 		//only if button 0 pushed down
				case 2:
					if(count%2==0){ //enter pause mode
						Pause=1;
						tempDir=direction; 
						direction=0;
						GUI_Text(90, 100, (uint8_t *) "Pause", Blue, White);
						disable_timer(2);
					}
					else{ //exit pause mode
						Pause=0;
						direction=tempDir;
						resumeMaze();
						reset_RIT();
						enable_timer(2);
						LPC_TIM0->TCR = 0;
					}
					count++;
					break;
				default:
					break;
			}
			down++;
		}
		else {	/* button released */		
			NVIC_EnableIRQ(EINT0_IRQn);							 /* disable Button interrupts			*/
			LPC_PINCON->PINSEL4    |= (1 << 20);     /* External interrupt 0 pin selection */
			down = 0;
		}
	}
	if(Pause==0){
	static int currentNote = 0;
	static int ticks = 0;
	if(seconds > 1 && !isNotePlaying())
	{
		++ticks;
		if(ticks == UPTICKS)
		{
			ticks = 0;
			playNote(ingame[currentNote++]);
			currentNote = currentNote%4;
		}
		
	}
	
		if((LPC_GPIO1->FIOPIN & (1<<29)) == 0){	
			/* Joytick UP */
			direction=1;
		}
		else if((LPC_GPIO1->FIOPIN & (1<<28)) == 0){	
			/* Joytick RIGHT */
			direction=2;
		}
		else if((LPC_GPIO1->FIOPIN & (1<<26)) == 0){	
			/* Joytick DOWN */
			direction=3;
		}
		else if((LPC_GPIO1->FIOPIN & (1<<27)) == 0){	
			/* Joytick LEFT */
			direction=4;
		}
		if(start==1){
			enable_timer(0);
			enable_timer(1);
			enable_timer(2);
			start=0;
		}
	}
	if (seconds != -1) {
		//ghost eats pacman
   if(ghostX == pacmanX && ghostY == pacmanY && scary == 0){
    GhostEatPacman();
		reset_RIT();
   }
   //pacman eats ghost scaried
   else if(pacmanX == ghostX && pacmanY == ghostY && scary == 1){
    PacmanEatGhost();
   }
		movePacman();
	}
}
  LPC_RIT->RICTRL |= 0x1;	/* clear interrupt flag */
  return;
}


/******************************************************************************
**                            End Of File
******************************************************************************/
