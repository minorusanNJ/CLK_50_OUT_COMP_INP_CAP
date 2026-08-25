#ifndef __DATA_H__
#define __DATA_H__

#include <stdint.h>
#include <stddef.h>

extern volatile uint32_t	outcomp_table[];
extern volatile const size_t OUTCOMP_TABLE_SIZE;

#define CAPTURE_BUFFER_SIZE 6 // マクロの定義も共通化しておく
extern volatile uint16_t capture_buffer[];
extern volatile uint8_t capture_ready;

#endif
