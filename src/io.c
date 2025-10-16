#include "io.h"

static uint8_t * puerto;

void IOInitDriver(uint8_t * puerto_virtual){
    *puerto_virtual = 0x00;     // Apagar todas las salidas
}