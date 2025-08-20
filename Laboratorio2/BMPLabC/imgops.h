#ifndef IMGOPS_H
#define IMGOPS_H

#include "bmp.h"
#include <stdlib.h>

unsigned char clampi(int v); // guarda valores de 0 a 255 (1 byte). color R, G, B
void to_grayscale(Image *img);
void convolve3x3(const Image *src, Image *dst, const int k[3][3], int divisor, int offset);

#endif
