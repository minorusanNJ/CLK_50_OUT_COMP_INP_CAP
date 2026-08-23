//main.c
#include "system.h"
#include "bsp.h"
#include <stdio.h>


volatile uint16_t 	mill_sec 	= 	0;
volatile uint8_t	print_out	=	0;
volatile uint32_t	capture		=	0;
volatile uint32_t	TIM2_CNT	=	0;
volatile uint32_t	TIM3_CNT	=	0;
volatile uint32_t	TIM2_CCR1	=	0;


void Error_Handler(void);



int main(void)
{
	system_init(); //クロック周波数の設定
	bsp_init();	//Board Support Package、GPIO、UART、TIM2、TIM3の設定

	while (1)
	{
		if(print_out)
		{
			printf(	"TIM2 CNT=%lu TIM2 CCR1=%lu "
					"TIM3 CNT=%lu TIM3 CCR1=%lu\r\n ",
					(unsigned long)TIM2_CNT,
					(unsigned long)TIM2_CCR1,
					(unsigned long)TIM3_CNT,
					(unsigned long)capture
			);
			print_out =	0;
		}
		//printf("Printing...\n\r");
	}
}

void Error_Handler(void) {
	// 1. 安全のためにすべての出力を停止（モーターを止める、ヒーターを切るなど）
	GPIOA->ODR = 0;
	// 2. 異常を人間に知らせる（ボード上の赤いLEDを高速点滅させるなど）
	while (1) {
		// LEDを反転させるベアメタルコード
		GPIOA->ODR ^= (1U << 5);
		// 簡易的な無駄焼きループでウェイト（SysTickは止まっている可能性があるので使わない）
		for (volatile int i = 0; i < 500000; i++) {
		}
	}
}

void SysTick_Handler(void)
{
	mill_sec++;
	if(mill_sec >= 1000)
	{
		mill_sec = 0;
		GPIOA->ODR	^=	(1U << 5);
	}
}

void TIM3_Handler(void)
{
	if(TIM3->SR & SR_CC1IF)
	{
		capture		=	TIM3->CCR1;
		TIM2_CNT	=	TIM2->CNT;
		TIM2_CCR1	=	TIM2->CCR1;
		TIM3_CNT	=	TIM3->CNT;

		print_out 	=	1;
		TIM3->SR 	&=	~SR_CC1IF;

	}
}
//system.h
#ifndef __SYS_H__
#define __SYS_H__

#include "stm32f4xx.h"

void system_init(void);
extern void Error_Handler(void);

#endif
//system.c
#include "system.h"	//Clock 周波数96MHｚ
//Flash
#define	ACR_LATENCY_RST		~(0xF << 0)
#define ACR_LATENCY_3		(3U << 0)
#define	ACR_DCEN			(1U << 10)//Data cache enabled
#define ACR_ICEN			(1U << 9) //Instruction cache enabled
//TIMEOUT
#define	HSE_STARTUP_TIMEOUT	((uint16_t)0x500)//結構適当
#define PLL_STARTUP_TIMEOUT	((uint16_t)0x500)
#define SW_STARTUP_TIMEOUT	((uint16_t)0x100)
//RCC
#define	CR_HSEON			(1U << 16)
#define CR_HSERDY			(1U << 17)
#define PLLCFGR_PLLM_RST	~(0x3F << 0)
#define PLLCFGR_PLLM_4		(4U << 0)
#define PLLCFGR_PLLN_RST	~(0x1FF << 6)
#define PLLCFGR_PLLN_288	(288U << 6)
#define PLLCFGR_PLLP_6		(2U << 16)
#define PLLCFGR_PLLSRC		(1U << 22) 	//PLL source HSE
#define	CFGR_PPRE2_RST		~(7U << 13)	//APB2分周無し
#define CFGR_PPRE1_2		(4U << 10)	//APB1分周２ 48MHz
#define CFGR_HPRE_RST		~(0xF << 4)	//AHB分周無し
#define CR_PLLON			(1U << 24)	//PLLを稼働
#define CR_PLLRDY			(1U << 25)
#define CFGR_SW_PLL			(2U << 0)	//システムクロックをPLLに
#define CFGR_SWS_PLL		(2U << 2)

void system_init(void) {
	FLASH->ACR 		&=	ACR_LATENCY_RST;
	FLASH->ACR		|=	(	ACR_LATENCY_3
						|	ACR_DCEN
						|	ACR_ICEN		);

	uint32_t counter = 0;
	RCC->CR 		|= 	CR_HSEON;
	__DMB(); // データメモリバリア（書き込み順序の保証）
	while (!(RCC->CR & CR_HSERDY)) {
		counter++;
		if (counter > HSE_STARTUP_TIMEOUT) {
			Error_Handler();
		}
	}
	RCC->PLLCFGR 	&=	(	PLLCFGR_PLLM_RST
						&	PLLCFGR_PLLN_RST	);
	RCC->PLLCFGR 	|=	(	PLLCFGR_PLLM_4
						|	PLLCFGR_PLLN_288
						|	PLLCFGR_PLLP_6
						|	PLLCFGR_PLLSRC		);
	RCC->CFGR		&=	(	CFGR_PPRE2_RST
						&	CFGR_HPRE_RST		);
	RCC->CFGR		|=	CFGR_PPRE1_2;

	counter = 0;
	RCC->CR			|=	CR_PLLON;
	__DMB();
	while (!(RCC->CR & CR_PLLRDY)) {
		counter++;
		if (counter > PLL_STARTUP_TIMEOUT) {
			Error_Handler();
		}
	}

	counter = 0;
	RCC->CFGR		|=	CFGR_SW_PLL;
	__DMB();
	while (!(RCC->CFGR & CFGR_SWS_PLL)) {
		counter++;
		if (counter > SW_STARTUP_TIMEOUT) {
			Error_Handler();
		}
	}

}
//bsp.h
#ifndef __BSP_H__
#define __BSP_H__

#include "stm32f4xx.h"
#include "tim3.h"

void bsp_init(void);

#endif
//bsc.c
#include "bsp.h"
#include "gpio.h"
#include "systick.h"
#include "uart.h"
#include "tim2.h"
#include "tim3.h"

void bsp_init(void) {
	gpio_init();
	systick_1ms_timer();
	uart2_init();
	tim2_out_comp_init();
	tim3_inp_cap_init();
}
//gpio.h
#ifndef __GPIO_H__
#define __GPIO_H__

#include "stm32f4xx.h"

void gpio_init(void);

#endif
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
//systick.h
#ifndef __SYSTICK_H__
#define	__SYSTICK_H__

#include "stm32f4xx.h"

void systick_1ms_timer(void);

#endif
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
//uart.h
#ifndef __UART_H__
#define __UART_H__

#include "stm32f4xx.h"

void uart2_init(void);

#endif
//uart.c
#include "uart.h"
//RCC
#define	USART2EN		(1U << 17)
//USAER2
#define	CR1_UE			(1U << 13) 	//Usart enable
#define CR1_TE			(1U << 3)  	//Transmitter enable
#define	APB1_CLK		48000000U  	//Calculate BRR
#define	BAUDRATE		115200U
#define SR_TXE			(1U << 7)  	//Transmit data empty

void uart2_init(void)
{
	RCC->APB1ENR	|=	USART2EN;
	USART2->BRR		=	(uint16_t)((APB1_CLK / BAUDRATE) + 0.5);
	USART2->CR1		|=	(CR1_UE | CR1_TE);
}

void uart2_tx_write(int ch)
{
	while(!(USART2->SR & SR_TXE)){}
	USART2->DR	=	(ch & 0xFF);	//4bitx2=8bit
}

int __io_putchar(int ch)
{
	uart2_tx_write(ch);
	return ch;

}
//tim2.h
#ifndef __TIM2_H__
#define __TIM2_H__

#include "stm32f4xx.h"

void tim2_out_comp_init(void);

#endif
//tim2.c
#include "tim2.h"
//RCC
#define	TIM2EN			(1U << 0)
//TIM2
#define	CR1_CEN			(1U << 0)	//Enable TIM
#define PSC_V			47999		//48000000/48000 = 1000ms
#define ARR_V			999			//1s
#define CCR1_V			500			//500ms
#define CCMR1_OC1M_RST	~(7U << 4)
#define CCMR1_OC1M_3	(3U << 4)	//Toggle
#define CCER_CC1E_EN	(1U << 0)	//Channel 1 enable


void tim2_out_comp_init(void)
{
	RCC->APB1ENR	|=	TIM2EN;

	TIM2->ARR		=	ARR_V;
	TIM2->PSC		=	PSC_V;
	TIM2->CCR1		=	CCR1_V;
	TIM2->CCMR1		&=	CCMR1_OC1M_RST;
	TIM2->CCMR1		|=	CCMR1_OC1M_3;
	TIM2->CCER		|=	CCER_CC1E_EN;
	TIM2->CR1		|=	CR1_CEN;

}
//tim3.h
#ifndef __TIM3_H__
#define __TIM3_H__

#include "stm32f4xx.h"

#define SR_CC1IF	(1U << 1)

void tim3_inp_cap_init(void);

#endif
//tim3.c
#include "tim3.h"
//RCC
#define	TIM3EN			(1U << 1)
//TIM3
#define	CR1_CEN			(1U << 0)	//Enable TIM
#define PSC_V			47999		//48000000/48000 = 1000ms
#define ARR_V			0xFFFF		//TIM3 16bit Max value
#define CCMR1_CC1S_RST	~(3U << 0)
#define CCMR1_CC1S_1	(1U << 0)	//input IC1 is mapped on TI1
#define CCER_CC1P_RST	~(1U << 0)	//両方0で立ち上がり
#define CCER_CC1NP_RST	~(1U << 3)
#define CCER_CC1E_EN	(1U << 0)
#define DIER_CC1IE		(1U << 1)	//Captureで割り込み発生
#define EGR_UG			(1U << 0)	//タイマーの初期化
//////	SR = 0; とEGR_UGは対。

void tim3_inp_cap_init(void)
{
	RCC->APB1ENR	|=	TIM3EN;

	TIM3->CR1		=	0;
	TIM3->ARR		=	ARR_V;
	TIM3->PSC		=	PSC_V;
	TIM3->CCMR1		&=	CCMR1_CC1S_RST;
	TIM3->CCMR1		|=	CCMR1_CC1S_1;
	TIM3->CCER		&=	(CCER_CC1P_RST & CCER_CC1NP_RST);
	TIM3->CCER		|=	CCER_CC1E_EN;
	TIM3->EGR		|=	EGR_UG;
	TIM3->SR		=	0;
	TIM3->DIER		|=	DIER_CC1IE;
	NVIC_EnableIRQ(TIM3_IRQn);
	TIM3->CR1		|=	CR1_CEN;

}
