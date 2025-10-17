#include "io.h"

#define ALL_OUT_OFF       0x00
#define FIRST_BIT         1
#define OUT_TO_BIT_OFFSET 1

static volatile uint8_t * puerto_in = NULL;
static uint8_t * puerto_out;

static uint8_t OutToMask(int out) {
    return FIRST_BIT << (out - OUT_TO_BIT_OFFSET);
}

static bool IsOutValid(int out) {
    bool result = out >= 1 && out <= 8;
    if (!result) {
        Alerta("La salida no es valida");
    }

    return result;
}

static bool IsInValid(int in) {
    if ((in < 1) || (in > 8)) {
        Alerta("La entrada no es valida");
        return false;
    }
    return true;
}

void IOInitDriver(uint8_t * puerto_salidas) {
    puerto_out = puerto_salidas;
    *puerto_out = ALL_OUT_OFF; // Apagar todas las salidas
}

void IOSetInputPort(volatile uint8_t * puerto_entradas) {
    puerto_in = puerto_entradas;
}

void IOWriteOutputHigh(int out) {
    if (!IsOutValid(out)) {
        return;
    }

    *puerto_out |= OutToMask(out);
}

void IOWriteOutputLow(int out) {
    if (!IsOutValid(out)) {
        return;
    }

    *puerto_out &= ~OutToMask(out);
}

bool IOGetOutputState(int out, bool * value) {
    if (!IsOutValid(out) || (puerto_out == NULL)) {
        Alerta("No se puede leer estado de salida");
        return false;
    }
    uint8_t mask = (uint8_t)(1 << (out - 1));
    bool bit = ((*puerto_out & mask) != 0);
    if (value) {
        *value = bit;
    }
    return true;
}

bool IOReadInput(int in, bool * value) {
    if (!IsInValid(in) || (puerto_in == NULL)) {
        return false;
    }

    uint8_t mask = (uint8_t)(1 << (in - 1));
    bool logical = ((*puerto_in & mask) != 0);

    if (value) {
        *value = logical;
    }
    return true;
}
