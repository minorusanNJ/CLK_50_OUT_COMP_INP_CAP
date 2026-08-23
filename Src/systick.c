//systick.c
#include "systick.h"

#define CLKSOURCE		(1U << 2)
#define TICKINT			(1U << 1)
#define ENABLE			(1U << 0)
#define	SYSCLK			96000000U

void systick_1ms_timer(void)
{
	SysTick->LOAD	=	(SYSCLK * 0.001) - 1; //96000: 1ms
	SysTick->VAL	=	0;
	SysTick->CTRL	|=	(	CLKSOURCE
						|	TICKINT
						|	ENABLE);
	NVIC_EnableIRQ(SysTick_IRQn);
}
