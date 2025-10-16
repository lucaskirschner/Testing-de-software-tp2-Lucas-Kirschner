/**
 * inicializar el driver y verificar que todas las salidas estén en estado lógico "apagado"
 * escribir nivel lógico alto en una salida configurada como activo-alto y comprobar que en HW se
 *setea HIGH escribir nivel lógico alto en una salida configurada como activo-bajo y comprobar que
 *en HW se setea LOW leer una entrada activo-alto en nivel HIGH y comprobar que la API devuelve true
 * leer una entrada activo-bajo en nivel LOW y comprobar que la API devuelve true (inversión
 *correcta) alternar (toggle) una salida activo-alto apagada y comprobar que queda encendida
 * alternar (toggle) una salida activo-alto encendida y comprobar que queda apagada
 * intentar escribir un canal fuera de rango y comprobar que se devuelve un error
 * intentar leer un canal fuera de rango y comprobar que se devuelve un error
 * intentar escribir sobre un canal configurado como entrada y comprobar que se devuelve un error
 * consultar el estado de una salida encendida y verificar que devuelve true
 * consultar el estado de una salida apagada y verificar que devuelve false
 * escribir el mismo valor (true) varias veces sobre una salida y verificar que permanece encendida
 * escribir el mismo valor (false) varias veces sobre una salida y verificar que permanece apagada
 **/

#include "unity.h"
#include "io.h"

static uint8_t puerto_virtual;

void setUp(void) {
}

void tearDown(void) {
}

// inicializar el driver y verificar que todas las salidas estén en estado lógico "apagado"
void test_inicializar_driver_y_verificar_salidas_apagadas(void) {
    uint8_t puerto_virtual = 0xFF; // como tiene el mismo nombre que la variable global
                                   // puerto_virtual, la funció la usa sobre la global

    IOInitDriver(&puerto_virtual);
    TEST_ASSERT_EQUAL_HEX8(0x00, puerto_virtual);
}
