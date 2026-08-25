//tim2.c
#include "tim2.h"
#include "data.h"
//RCC
#define	TIM2EN			(1U << 0)
//TIM2
#define	CR1_CEN			(1U << 0)	//Enable TIM
#define PSC_V			47999		//48000000/48000 = 1000ms
#define ARR_V			1999		//999 = 0.5s, not 1s
#define CCR1_V			1000		//1000が500ms
#define CCMR1_OC1M_RST	~(7U << 4)
#define CCMR1_OC1M_3	(3U << 4)	//Toggle
#define DIER_CC1DE_EN	(1U << 9)	//CH1 DMA request enable
#define CCER_CC1E_EN	(1U << 0)	//Channel 1 enable
#define EGR_UG			(1U << 0)	//Update generation
/*
 * STM32F4では、APBの分周器が1以外に設定されている場合、APBタイマーにはAPBクロックの2倍のクロックが供給されます。
 */

void tim2_out_comp_init(void)
{
	RCC->APB1ENR	|=	TIM2EN;

	TIM2->ARR		=	ARR_V;
	TIM2->PSC		=	PSC_V;
	TIM2->CCR1		=	outcomp_table[0];	//初回だけ
	TIM2->CCMR1		&=	CCMR1_OC1M_RST;
	TIM2->CCMR1		|=	CCMR1_OC1M_3;
	TIM2->CCER		|=	CCER_CC1E_EN;
	TIM2->EGR		|=	EGR_UG;
	TIM2->SR		=	0;					//Clear status flag
	TIM2->DIER		|=	DIER_CC1DE_EN;
	TIM2->CR1		|=	CR1_CEN;

}
