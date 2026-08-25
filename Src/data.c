#include "data.h"

volatile uint32_t	outcomp_table[]	=
{
	    100,
	    900,
	    1700,
	    2100,
	    2900,
	    3700

};

volatile const size_t OUTCOMP_TABLE_SIZE = sizeof(outcomp_table) / sizeof(outcomp_table[0]);



volatile uint16_t capture_buffer[CAPTURE_BUFFER_SIZE];
volatile uint8_t	capture_ready	= 	0;
