#pragma once

#include <stddef.h>

#include "Reading.h"

/**
 * @brief Serializa una lectura al JSON compartido por /api y MQTT.
 *
 * @param reading Lectura a serializar.
 * @param buffer Destino del texto JSON.
 * @param size Tamaño del buffer en bytes.
 * @return Cantidad de caracteres escritos, o 0 si el JSON no cabe en el buffer.
 */
size_t formatReadingJson(const Reading& reading, char* buffer, size_t size);