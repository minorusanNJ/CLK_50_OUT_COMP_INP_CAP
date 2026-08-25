//main.c
#include "system.h"
#include "bsp.h"
#include <stdio.h>
#include "data.h"


volatile uint16_t 	mill_sec 	= 	0;//SysTickの確認に
volatile uint8_t	print_out	=	0;//Input Captureの印刷確認フラグ
volatile uint32_t	capture		=	0;//一時的回避の変数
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
		if(capture_ready)
		        {
		            capture_ready = 0;

		            printf("\r\n");
		            printf("Capture Buffer\r\n");

		            for(int i = 0; i < CAPTURE_BUFFER_SIZE; i++)
		            {
		                printf("[%d] = %u\r\n",
		                       i,
		                       capture_buffer[i]);
		            }

		            printf("\r\nTIM2\r\n");

		            printf("CNT  = %lu\r\n",
		                   (unsigned long)TIM2->CNT);

		            printf("CCR1 = %lu\r\n",
		                   (unsigned long)TIM2->CCR1);

		            printf("====================\r\n");
		        }

		/*
		if(print_out)
		{
			printf(	"TIM2 CNT=%lu\t TIM2 CCR1=%lu\t "
					"TIM3 CNT=%lu\t TIM3 CCR1=%lu\r\n ",
					(unsigned long)TIM2_CNT,
					(unsigned long)TIM2_CCR1,
					(unsigned long)TIM3_CNT,
					(unsigned long)capture
			);
			print_out =	0;
		}
		*/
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

void TIM3_IRQHandler(void)
{
	if(TIM3->SR & SR_CC1IF)
	{
		print_out 	=	1;
		TIM3->SR 	&=	~SR_CC1IF;

		capture		=	TIM3->CCR1;
		TIM2_CNT	=	TIM2->CNT;
		TIM2_CCR1	=	TIM2->CCR1;
		TIM3_CNT	=	TIM3->CNT;
	}
}

void DMA1_Stream4_IRQHandler(void)
{
	if(DMA1->HISR & DMA_HISR_TCIF4)
	{
		DMA1->HIFCR	=	DMA_HIFCR_CTCIF4;
		capture_ready = 1;
	}
}
