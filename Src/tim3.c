//tim3.c
#include "tim3.h"
#include "data.h"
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
#define CCER_CC1E_EN	(1U << 0)	//Enable capture
#define DIER_CC1IE		(1U << 1)	//Captureで割り込み発生
#define EGR_UG			(1U << 0)	//タイマーの初期化
//////	SR = 0; とEGR_UGは対。
#define DIER_CC1DE		(1U << 9)	//CH1 DMA request
/*
 * STM32F4では、APBの分周器が1以外に設定されている場合、APBタイマーにはAPBクロックの2倍のクロックが供給されます。
 */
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
	TIM3->DIER		|=	DIER_CC1DE;
	NVIC_EnableIRQ(TIM3_IRQn);
	TIM3->CR1		|=	CR1_CEN;

}
