//tim3.h
#ifndef __TIM3_H__
#define __TIM3_H__

#include "stm32f4xx.h"

#define SR_CC1IF	(1U << 1)

void tim3_inp_cap_init(void);

#endif
