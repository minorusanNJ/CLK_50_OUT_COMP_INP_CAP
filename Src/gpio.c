//gpio.c
#include "gpio.h"	//RCC only for gpiox
//#include "gpio.h"
//#include "uart.h" pa2 usart2_tx af07
//#include "tim2.h" pa5 tim2_ch1 af01
//#include "tim3.h" pa6 tim3_ch1 af02
//RCC
#define	GPIOAEN			(1U << 0)
//GPIOA
#define MODER_PA2_AF	(2U << (2 * 2)) //UART
//#define MODER_PA5_OUT	(1U << (5 * 2))	//Clock check by led blink worked
#define MODER_PA5_AF	(2U << (5 * 2)) //TIM2
#define MODER_PA6_AF	(2U << (6 * 2)) //TIM3
#define	AFRL_PA2_RST	~(0xF << (2 * 4))
#define	AFRL_PA5_RST	~(0xF << (5 * 4))
#define	AFRL_PA6_RST	~(0xF << (6 * 4))
#define	AFRL_PA2_7		(7U << (2 * 4))
#define	AFRL_PA5_1		(1U << (5 * 4))
#define	AFRL_PA6_2		(2U << (6 * 4))
void gpio_init(void)
{
	RCC->AHB1ENR	|=	GPIOAEN;
	GPIOA->MODER	|=	(	MODER_PA2_AF
						|	MODER_PA5_AF
						|	MODER_PA6_AF	);
	GPIOA->AFR[0]	&=	(	AFRL_PA2_RST
						&	AFRL_PA5_RST
						&	AFRL_PA6_RST	);
	GPIOA->AFR[0]	|=	(	AFRL_PA2_7
						|	AFRL_PA5_1
						|	AFRL_PA6_2		);
}
