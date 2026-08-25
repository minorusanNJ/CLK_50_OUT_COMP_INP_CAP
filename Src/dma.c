#include "dma.h" 	//tim2_ch1:ch3 st5 dma1 ahb1
#include "data.h"	//table data
#include "system.h"	//for Error handler
//TIM2_CH1_DMA1_CH3_ST5
#define DMA_STARTUP_TIMEOUT	((uint16_t)0x500)
//RCC
#define	AHB1_DMA1EN		(1U << 21)
//DMA1	Stream5 HISR HIFCR
#define DMA_S5HIFCR_RST	(0x3D << 6)	//(111101)を６に入れてる。
#define	S5CR_CHSEL_RST	~(7U << 25)	//Channel 3
#define S5CR_CHSEL_3	(3U << 25)
#define S5CR_PL_HIGH	(2U << 16)	//Priority HIGH
#define S5CR_MSIZE_32	(2U << 13)	//Memory data size
#define S5CR_PSIZE_32	(2U << 11)	//Peripheral data size
#define	S5CR_MINC_INC	(1U << 10)	//Memory increment
#define	S5CR_PINC_FIX	(0U << 9)	//Peripheral fixed
#define	S5CR_DIR_RST	~(3U << 6)
#define	S5CR_DIR_MTOP	(1U << 6)	//Memory to peripheral
#define	S5CR_EN			(1U << 0)	//Stream enable
#define S5FCR_CLEAR		0U			//No FIFO
#define S5CR_CIRC_EN	(1U << 8)	//Circular mode on

//TIM3_CH1_DMA1_CH5_ST4  TIM3 16bit
//DMA1	Stream4 HISR HIFCR
#define DMA_S4HIFCR_RST	(0x3D << 0)	//(111101)を６に入れてる。
#define	S4CR_CHSEL_RST	~(7U << 25)	//Channel 3
#define S4CR_CHSEL_5	(5U << 25)
#define S4CR_PL_HIGH	(2U << 16)	//Priority HIGH
#define S4CR_MPSIZE_RST	~(0xF << 11)
#define S4CR_MSIZE_16	(1U << 13)	//Memory data size
#define S4CR_PSIZE_16	(1U << 11)	//Peripheral data size
#define	S4CR_MINC_INC	(1U << 10)	//Memory increment
#define	S4CR_PINC_FIX	(0U << 9)	//Peripheral fixed
#define	S4CR_DIR_RST	~(3U << 6)
#define	S4CR_DIR_PTOM	~(3U << 6)	//Memory to peripheral
#define	S4CR_EN			(1U << 0)	//Stream enable
#define S4FCR_CLEAR		0U			//No FIFO
#define S4CR_CIRC_EN	(1U << 8)	//Circular mode on
#define S4CR_TCIE		(1U << 4)	//Transfer complete enable

void dma1_init(void)
{
	uint32_t counter = 0U;

	RCC->AHB1ENR		|=	AHB1_DMA1EN;

	DMA1_Stream5->CR	&=	~(S5CR_EN);
	__DMB(); // データメモリバリア（書き込み順序の保証）
	while (DMA1_Stream5->CR & S5CR_EN) {
		counter++;
		if (counter > DMA_STARTUP_TIMEOUT) {
			Error_Handler();
		}
	}
	DMA1->HIFCR			|=	DMA_S5HIFCR_RST;

	DMA1_Stream5->PAR	=	(uint32_t)&TIM2->CCR1;
	DMA1_Stream5->M0AR	=	(uint32_t)outcomp_table;
	DMA1_Stream5->NDTR	=	OUTCOMP_TABLE_SIZE;

	DMA1_Stream5->FCR	=	S5FCR_CLEAR;

	DMA1_Stream5->CR	&=	(S5CR_CHSEL_RST & S5CR_DIR_RST);
	DMA1_Stream5->CR	|=	(	S5CR_CHSEL_3
							|	S5CR_PL_HIGH
							|	S5CR_MSIZE_32
							|	S5CR_PSIZE_32
							|	S5CR_MINC_INC
							|	S5CR_PINC_FIX
							|	S5CR_CIRC_EN
							|	S5CR_DIR_MTOP	);
	DMA1_Stream5->CR	|=	(S5CR_EN);
//
	counter = 0U;
	DMA1_Stream4->CR	&=	~(S4CR_EN);
	__DMB(); // データメモリバリア（書き込み順序の保証）
	while (DMA1_Stream4->CR & S4CR_EN) {
		counter++;
		if (counter > DMA_STARTUP_TIMEOUT) {
			Error_Handler();
		}
	}
	DMA1->HIFCR			|=	DMA_S4HIFCR_RST;

	DMA1_Stream4->PAR	=	(uint32_t)&TIM3->CCR1;
	DMA1_Stream4->M0AR	=	(uint32_t)capture_buffer;
	DMA1_Stream4->NDTR	=	CAPTURE_BUFFER_SIZE;

	DMA1_Stream4->FCR	=	S4FCR_CLEAR;

	DMA1_Stream4->CR	&=	(S4CR_CHSEL_RST & S4CR_DIR_RST & S4CR_DIR_PTOM & S4CR_MPSIZE_RST);
	DMA1_Stream4->CR	|=	(	S4CR_CHSEL_5
							|	S4CR_PL_HIGH
							|	S4CR_MSIZE_16
							|	S4CR_PSIZE_16
							|	S4CR_MINC_INC
							|	S4CR_PINC_FIX
							|	S4CR_CIRC_EN
							|	S4CR_TCIE);
	NVIC_EnableIRQ(DMA1_Stream4_IRQn);
	DMA1_Stream4->CR	|=	(S4CR_EN);
}
