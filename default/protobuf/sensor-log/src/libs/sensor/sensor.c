#include "sensor.h"

#include "reading.pb-c.h"

#include <stdlib.h>

uint8_t* sensor_encode(const SensorReading* readings, size_t count, size_t* size)
{
    uint8_t* bytes = nullptr;
    Sensor__Reading* messages = calloc(count + 1, sizeof *messages);
    Sensor__Reading** pointers = (Sensor__Reading**)calloc(count + 1, sizeof *pointers);
    if (messages && pointers) {
        for (size_t i = 0; i < count; i++) {
            sensor__reading__init(&messages[i]);
            // protobuf-c only reads the string while packing the message.
            messages[i].name = (char*)readings[i].name;
            messages[i].value = readings[i].value;
            pointers[i] = &messages[i];
        }
        Sensor__Log log = SENSOR__LOG__INIT;
        log.n_readings = count;
        log.readings = pointers;
        *size = sensor__log__get_packed_size(&log);
        bytes = malloc(*size + 1);
        if (bytes) {
            sensor__log__pack(&log, bytes);
        }
    }
    free((void*)pointers);
    free(messages);
    return bytes;
}

int sensor_total(const uint8_t* bytes, size_t size, int64_t* total)
{
    Sensor__Log* log = sensor__log__unpack(nullptr, size, bytes);
    if (!log) {
        return 0;
    }
    *total = 0;
    for (size_t i = 0; i < log->n_readings; i++) {
        *total += log->readings[i]->value;
    }
    sensor__log__free_unpacked(log, nullptr);
    return 1;
}
