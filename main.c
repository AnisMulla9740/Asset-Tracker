#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdint.h>
#include "asset_tracker.h"

#define DEBUG 1  // Set to 0 to disable debug prints

// Convert raw bytes to hex string for logging
char* bytes_to_hex_string(const uint8_t *data, size_t len) {
    if (len == 0) {
        char *str = (char*)malloc(1);
        if (str) *str = '\0';
        return str;
    }

    char *hex_str = (char*)malloc(2 * len + 1);
    if (!hex_str) return NULL;

    for (size_t i = 0; i < len; i++) {
        sprintf(hex_str + 2 * i, "%02X", data[i]);
    }
    hex_str[2 * len] = '\0';
    return hex_str;
}

// Decode payload to human-readable format for debug
void print_payload_debug(const uint8_t *data, size_t len) {
    if (!data || len != 10) {
        printf("[DEBUG] Invalid payload size: %zu bytes\n", len);
        return;
    }

    // Extract temperature
    int16_t temp = (data[0] << 8) | data[1];
    float temp_c = temp / 10.0f;

    // Extract latitude
    int32_t lat = ((int32_t)data[2] << 24) |
                  ((int32_t)data[3] << 16) |
                  ((int32_t)data[4] << 8) |
                  data[5];
    float latitude = lat / 1000000.0f;

    // Extract longitude
    int32_t lon = ((int32_t)data[6] << 24) |
                  ((int32_t)data[7] << 16) |
                  ((int32_t)data[8] << 8) |
                  data[9];
    float longitude = lon / 1000000.0f;

    printf("\n[DEBUG] Decoded Payload Structure:\n");
    printf("  Temperature: %02X%02X → %d → %.1f°C\n", data[0], data[1], temp, temp_c);
    printf("  Latitude:    %02X%02X%02X%02X → %d → %.6f\n", data[2], data[3], data[4], data[5], lat, latitude);
    printf("  Longitude:   %02X%02X%02X%02X → %d → %.6f\n", data[6], data[7], data[8], data[9], lon, longitude);
    printf("  Field Sizes: Temp(%zub), Lat(%zub), Lon(%zub)\n\n",
           sizeof(int16_t), sizeof(int32_t), sizeof(int32_t));
}

// Generate random float in a range
float rand_float(float min, float max) {
    float scale = rand() / (float)RAND_MAX;
    return min + scale * (max - min);
}

int main() {
    srand((unsigned int)time(NULL));

    // Generate random sensor data
    float temperature = rand_float(-20.0f, 50.0f);
    float latitude = rand_float(-90.0f, 90.0f);
    float longitude = rand_float(-180.0f, 180.0f);

    printf("Generated Sensor Data:\n");
    printf("  Temperature: %.2f°C\n", temperature);
    printf("  Latitude:    %.6f\n", latitude);
    printf("  Longitude:   %.6f\n\n", longitude);

    // Encode payload
    uint8_t *payload = NULL;
    int payload_len = 0;
    if (encode_payload(temperature, latitude, longitude, &payload, &payload_len) != 0) {
        fprintf(stderr, "ERROR: Failed to encode payload.\n");
        return 1;
    }

    // Convert to hex string and print
    char *hex_payload = bytes_to_hex_string(payload, payload_len);
    if (!hex_payload) {
        fprintf(stderr, "ERROR: Failed to convert payload to hex.\n");
        free(payload);
        return 1;
    }

    printf("Encoded Payload (Hex): %s\n", hex_payload);

    // Optional Debug Decode
    #if DEBUG
        print_payload_debug(payload, payload_len);
    #endif

    free(hex_payload);
    free(payload);

    // Simulate Downlink Message Parsing
    const char *test_downlinks[] = {
        "01020304",   // Normal (60s)
        "000000FF",   // Max value test (255s)
        "INVALID",    // Invalid hex
        "0102",       // Short payload (30s)
        "00000001",   // Minimum interval (1s)
        "00000384",   // 900s (hex 0x384)
        "FFFFFFFF",   // Overflow or custom value
        NULL
    };

    printf("\n--- Downlink Command Parsing ---\n");

    for (int i = 0; test_downlinks[i] != NULL; i++) {
        int interval = 0;
        printf("Downlink [%d]: \"%s\"\n", i + 1, test_downlinks[i]);
        if (parse_downlink(test_downlinks[i], &interval) == 0) {
            printf("  Parsed interval: %d seconds\n", interval);
        } else {
            printf("  ERROR: Invalid downlink format\n");
        }
        printf("\n");
    }

    return 0;
}
