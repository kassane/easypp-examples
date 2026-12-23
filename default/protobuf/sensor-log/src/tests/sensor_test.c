#include "sensor/sensor.h"

#include <stdlib.h>

int main(void)
{
    const SensorReading readings[] = {{"inside", 40}, {"outside", -2}};
    size_t size = 0;
    uint8_t* bytes = sensor_encode(readings, 2, &size);
    int64_t total = 0;
    const int passed
        = bytes && sensor_total(bytes, size, &total) && total == 38 && !sensor_total(bytes, size - 1, &total);
    free(bytes);
    return passed ? 0 : 1;
}
