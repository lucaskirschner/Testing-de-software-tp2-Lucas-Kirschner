/**
 * inicializar el driver y verificar que todas las salidas estén en estado lógico "apagado"
 * escribir nivel lógico alto en una salida y comprobar que en HW se setea HIGH
 * escribir nivel lógico bajo en una salida y comprobar que en HW se setea LOW
 * leer una entrada en nivel HIGH y comprobar que la API devuelve true
 * leer una entrada en nivel LOW y comprobar que la API devuelve false
 * intentar escribir un canal de salida fuera de rango superior y comprobar que se devuelve un error
 * intentar escribir un canal de salida fuera de rango inferior y comprobar que se devuelve un error
 * intentar leer un canal de entrada fuera de rango superior y comprobar que se devuelve un error
 * intentar leer un canal de entrada fuera de rango inferior y comprobar que se devuelve un error
 * consultar el estado de una salida encendida y verificar que devuelve true
 * consultar el estado de una salida apagada y verificar que devuelve false
 * encender varias veces una salida y verificar que permanece encendida
 * apagar varias veces una salida y verificar que permanece apagada
 **/

#include "unity.h"
#include "io.h"
#include "mock_errores.h"

static uint8_t puerto_entradas;
static uint8_t puerto_salidas;

void setUp(void) {
    IOInitDriver(&puerto_salidas);
    IOSetInputPort(&puerto_entradas);
}

void tearDown(void) {
}

// inicializar el driver y verificar que todas las salidas estén en estado lógico "apagado"
void test_inicializar_driver_y_verificar_salidas_apagadas(void) {
    uint8_t puerto_salidas = 0xFF; // como tiene el mismo nombre que la variable global
                                   // puerto_virtual, la funció la usa sobre la global

    IOInitDriver(&puerto_salidas);
    TEST_ASSERT_EQUAL_HEX8(0x00, puerto_salidas);
}

// escribir nivel lógico alto en una salida y comprobar que en HW se setea HIGH
void test_encender_salida_y_verificar(void) {
    IOWriteOutputHigh(1);
    TEST_ASSERT_BIT_HIGH(1 - 1, puerto_salidas);
}

// escribir nivel lógico bajo en una salida y comprobar que en HW se setea LOW
void test_apagar_salida_y_verificar(void) {
    IOWriteOutputHigh(8); // usamos funcion ya probada
    IOWriteOutputLow(8);
    TEST_ASSERT_BIT_LOW(8 - 1, puerto_salidas);
}

// leer una entrada en nivel HIGH y comprobar que la API devuelve true
void test_leer_true_en_entrada_en_high(void) {
    bool valor = false;

    puerto_entradas = (1 << (1 - 1));

    TEST_ASSERT_TRUE(IOReadInput(1, &valor));
    TEST_ASSERT_TRUE(valor);
}

// leer una entrada en nivel LOW y comprobar que la API devuelve false
void test_leer_false_en_entrada_en_low(void) {
    bool valor = false;

    puerto_entradas = (0 << (8 - 1));

    TEST_ASSERT_TRUE(IOReadInput(8, &valor));
    TEST_ASSERT_FALSE(valor);
}

// intentar encender una salida fuera de rango superior y comprobar que se devuelve un error
void test_encender_salida_fuera_de_rango_superior_y_comprobar_que_se_genera_un_error(void) {
    RegistrarMensaje_ExpectAnyArgs();
    IOWriteOutputHigh(9);
    TEST_ASSERT_EQUAL_HEX8(0x00, puerto_salidas);
}

// intentar encender una salida fuera de rango inferior y comprobar que se devuelve un error
void test_encender_salida_fuera_de_rango_inferior_y_comprobar_que_se_genera_un_error(void) {
    RegistrarMensaje_ExpectAnyArgs();
    IOWriteOutputHigh(0);
    TEST_ASSERT_EQUAL_HEX8(0x00, puerto_salidas);
}

// intentar leer un canal de entrada fuera de rango superior y comprobar que se devuelve un error
void test_leer_entrada_fuera_de_rango_superior_y_comprobar_que_se_genera_un_error(void) {
    bool valor = true;
    RegistrarMensaje_ExpectAnyArgs();
    TEST_ASSERT_FALSE(IOReadInput(9, &valor));
}

// intentar leer un canal de entrada fuera de rango inferior y comprobar que se devuelve un error
void test_leer_entrada_fuera_de_rango_inferior_y_comprobar_que_se_genera_un_error(void) {
    bool valor = true;
    RegistrarMensaje_ExpectAnyArgs();
    TEST_ASSERT_FALSE(IOReadInput(0, &valor));
}

// consultar el estado de una salida encendida y verificar que devuelve true
void test_estado_de_salida_encendida_devuelve_true(void) {
    bool estado = false;

    IOWriteOutputHigh(2);
    TEST_ASSERT_TRUE(IOGetOutputState(2, &estado));
    TEST_ASSERT_TRUE(estado);
}

// consultar el estado de una salida apagada y verificar que devuelve false
void test_estado_de_salida_apagada_devuelve_false(void) {
    bool estado = true;
    IOWriteOutputLow(4);
    TEST_ASSERT_TRUE(IOGetOutputState(4, &estado));
    TEST_ASSERT_FALSE(estado);
}

// encender varias veces una salida y verificar que permanece encendida
void test_encender_varias_veces_una_salida_y_permanece_encendida(void) {
    bool estado = false;

    IOWriteOutputHigh(3);
    IOWriteOutputHigh(3);

    TEST_ASSERT_TRUE(IOGetOutputState(3, &estado));
    TEST_ASSERT_TRUE(estado);
}

// apagar varias veces una salida y verificar que permanece apagada
void test_apagar_varias_veces_una_salida_y_permanece_apagada(void) {
    bool estado = true;

    IOWriteOutputLow(7);
    IOWriteOutputLow(7);

    TEST_ASSERT_TRUE(IOGetOutputState(7, &estado));
    TEST_ASSERT_FALSE(estado);
}
