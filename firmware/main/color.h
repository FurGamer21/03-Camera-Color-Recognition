#pragma once
#include <stddef.h>
#include <stdint.h>
enum { COLOR_COUNT=24, COLOR_UNKNOWN=24 };
const char *color_name(unsigned color);
unsigned color_rgb(uint8_t r, uint8_t g, uint8_t b);
unsigned color_center(const uint8_t *rgb, size_t width, size_t height,
                      unsigned *agreement);
