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
