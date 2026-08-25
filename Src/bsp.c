//bsc.c
#include "bsp.h"
#include "gpio.h"
#include "systick.h"
#include "uart.h"
#include "tim2.h"
#include "dma.h"
#include "tim3.h"

void bsp_init(void) {
	gpio_init();
	systick_1ms_timer();
	uart2_init();
	tim2_out_comp_init();
	dma1_init();
	tim3_inp_cap_init();
}
