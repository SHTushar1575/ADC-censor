#include <stdio.h>
#include <stdlib.h>
#include "adc.h"
int main() {
    FILE *file = fopen("adc_sensor_log.bin", "rb");

    if (file == NULL)
    {
        printf("Error: Cannot open file!\n");
        return 1;
    }
    FileHeader header;
    printf("Header Size = %zu\n", sizeof(FileHeader));
    printf("Sample Size = %zu\n", sizeof(ADCSample));

    fread(&header, sizeof(FileHeader), 1, file);
    ADCSample sample;
    while (fread(&sample, sizeof(ADCSample), 1, file) == 1)
    {
        float voltage;

        voltage = (sample.raw_value / 4095.0f) * 3.3f;

        printf("Timestamp: %.2f\n", sample.timestamp);
        printf("Channel ID: %u\n", sample.channel_id);
        printf("Raw Value: %u\n", sample.raw_value);
        printf("Voltage: %.3f V\n", voltage);
        printf("Temperature: %d\n", sample.temperature);
        printf("Status Flags: %u\n", sample.status_flags);
        printf("Sequence Number: %u\n", sample.sequence_number);

        break;
    }



    printf("Magic: %u\n", header.magic);
    printf("Version: %u\n", header.version);
    printf("Channel Count: %u\n", header.channel_count);
    printf("Record Count: %u\n", header.record_count);
    printf("Sample Rate: %u\n", header.sample_rate_hz);


    fclose(file);
    return 0;
}