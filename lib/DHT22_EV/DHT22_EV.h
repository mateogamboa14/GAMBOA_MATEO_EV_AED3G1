#ifndef DHT22_EV_H
#define DHT22_EV_H

#include "stm32f103xb.h"
#include <stdint.h>
#include <stdbool.h>

typedef struct {
    // --- Configuración (Definida por el usuario) ---
    GPIO_TypeDef* port;       // Puerto GPIO donde se conecta el sensor (ej. GPIOA)
    uint16_t      pin_num;    // Número de pin (ej. 5 para PA5)
    
    // --- Datos (Rellenados por la librería) ---
    float         temperature; // Temperatura en °C
    float         humidity;    // Humedad en %RH
} dht22_t;

void dht22_init(dht22_t* sensor);
bool dht22_read(dht22_t* sensor);

#endif 