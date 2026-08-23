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
