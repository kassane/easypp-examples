#include "sensor/sensor.h"

#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    const SensorReading readings[] = {{"kitchen", 21}, {"garage", 14}, {"attic", 7}};
    const size_t count = sizeof readings / sizeof readings[0];
    size_t size = 0;
    uint8_t* bytes = sensor_encode(readings, count, &size);
    int64_t total = 0;
    if (!bytes || !sensor_total(bytes, size, &total)) {
        fputs("cannot encode the readings\n", stderr);
        free(bytes);
        return 1;
    }
    printf("%zu readings in %zu bytes, total %" PRId64 "\n", count, size, total);
    free(bytes);
    return 0;
}
