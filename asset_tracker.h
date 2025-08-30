#ifndef ASSET_TRACKER_H
#define ASSET_TRACKER_H

#include <stdint.h>

int encode_payload(float temperature, float latitude, float longitude, uint8_t **buffer, int *len);
int parse_downlink(const char *hex_str, int *interval);

#endif