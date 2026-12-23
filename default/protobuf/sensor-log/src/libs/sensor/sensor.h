#pragma once

#include <stddef.h>
#include <stdint.h>

typedef struct {
    const char* name;
    int32_t value;
} SensorReading;

// Encodes the readings. The caller frees the result, which is null on failure.
uint8_t* sensor_encode(const SensorReading* readings, size_t count, size_t* size);

// Adds up the readings in an encoded log. Returns 0 if the bytes are damaged.
int sensor_total(const uint8_t* bytes, size_t size, int64_t* total);
