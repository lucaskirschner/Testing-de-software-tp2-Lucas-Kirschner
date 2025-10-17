#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "errores.h"

void IOInitDriver(uint8_t * puerto_salidas);
void IOSetInputPort(volatile uint8_t * puerto_entradas);

void IOWriteOutputHigh(int out);
void IOWriteOutputLow(int out);

bool IOReadInput(int in, bool * value);
bool IOGetOutputState(int out, bool * value);
