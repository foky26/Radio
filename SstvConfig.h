#pragma once
// Ajustes del decodificador SSTV (entrada de audio en GPIO32 = ADC1_CH4).
#include <driver/adc.h>

// Origen del audio:
//   1 = MOVIL: salida de auriculares (jack) del movil / ordenador, sin componente continua
//   0 = RADIO: salida de audio LOUT del SI4732
#ifndef SSTV_INPUT_PHONE
#define SSTV_INPUT_PHONE 1
#endif

// Formato I2S del ADC integrado. STAND_MSB es el del ejemplo oficial de Espressif para el
// ADC por I2S. Si el log serie avisa de "formato de muestra inesperado", prueba con
// I2S_COMM_FORMAT_STAND_I2S.
#ifndef SSTV_I2S_FORMAT
#define SSTV_I2S_FORMAT I2S_COMM_FORMAT_STAND_MSB
#endif

// Atenuacion del ADC. Con la entrada polarizada a mitad de 3V3 (~1.65 V) hay que usar 11 dB.
#ifndef SSTV_ADC_ATTEN
#define SSTV_ADC_ATTEN ADC_ATTEN_DB_11
#endif

/*
  CIRCUITO DE ENTRADA PARA EL JACK DEL MOVIL (el ADC del ESP32 solo admite 0..3.3 V, y la
  salida del movil oscila alrededor de 0 V, con picos negativos; hay que acoplarla con un
  condensador y polarizarla a mitad de alimentacion):

                         Rs 10k            C 1 uF
     Jack (punta, L) ---/\/\/\/---------------||---+------------> GPIO32
                                                   |
                                         3V3 -- R1 10k --+-- R2 10k -- GND
                                                         |
                                                       (nodo de polarizacion = 1.65 V,
                                                        es el mismo nodo que va a GPIO32)
     Jack (masa) ------------------------------------------------ GND del ESP32

   - Rs + (R1 en paralelo con R2 = 5k) forman un divisor de 1/3: con el volumen del movil
     al 80-100 % la senal queda en +-0.5 V alrededor de 1.65 V, sin saturar el ADC.
     Si el movil da poca senal usa Rs = 4.7k; si satura (aviso "SATURADO") baja su volumen
     o sube Rs.
   - Si el condensador es electrolitico, el "+" va hacia GPIO32.
   - Usa solo el canal izquierdo (punta). Si la señal es estereo y quieres sumar L+R, pon una
     Rs de 10k en cada canal hacia el mismo condensador.
   - Si GPIO32 ya tiene tu modificacion del SI4732 (LOUT -> condensador -> polarizacion),
     el movil se conecta a ese mismo nodo con su Rs + condensador, y conviene que el radio
     este en silencio (o usar un conmutador) para que su ruido no se sume.

  El decodificador quita en software la pequeña continua residual (la polarizacion), asi que
  no hace falta que sea exacta.
*/
