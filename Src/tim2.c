//tim2.c
#include "tim2.h"
//RCC
#define	TIM2EN			(1U << 0)
//TIM2
#define	CR1_CEN			(1U << 0)	//Enable TIM
#define PSC_V			47999		//48000000/48000 = 1000ms
#define ARR_V			1999		//999 = 0.5s, not 1s
#define CCR1_V			1000		//1000が500ms
#define CCMR1_OC1M_RST	~(7U << 4)
#define CCMR1_OC1M_3	(3U << 4)	//Toggle
#define CCER_CC1E_EN	(1U << 0)	//Channel 1 enable
/*
 * STM32F4では、APBの分周器が1以外に設定されている場合、APBタイマーにはAPBクロックの2倍のクロックが供給されます。
 */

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
