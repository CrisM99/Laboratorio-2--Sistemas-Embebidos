#ifndef BMP_H
#define BMP_H

#include <stdio.h>
#include <stdint.h>

typedef struct {
    uint8_t b, g, r; // formato BGR
} Pixel;

typedef struct {
    int width; //tamaño de la imagen.
    int height; //tamaño de la imagen.
    int topDown;  // indica cómo están guardadas las filas en el BMP.
    Pixel *data;  // arreglo lineal de píxeles
} Image;

#pragma pack(push, 1)
typedef struct {
    uint16_t bfType;
    uint32_t bfSize;
    uint16_t bfReserved1;
    uint16_t bfReserved2;
    uint32_t bfOffBits;
} BITMAPFILEHEADER;

typedef struct {
    uint32_t biSize;
    int32_t  biWidth;
    int32_t  biHeight;
    uint16_t biPlanes;
    uint16_t biBitCount;
    uint32_t biCompression;
    uint32_t biSizeImage;
    int32_t  biXPelsPerMeter;
    int32_t  biYPelsPerMeter;
    uint32_t biClrUsed;
    uint32_t biClrImportant;
} BITMAPINFOHEADER;
#pragma pack(pop)

// Sin estas funciones, no se podría abrir ni guardar imágenes.
int bmp_read(const char *path, Image *out); //Carga la imagen BMP desde el archivo.
int bmp_write(const char *path, const Image *img, int topDownLikeSource); //Guarda la imagen procesada en un nuevo archivo.
void bmp_free(Image *img); // libera la memoria (muy importante para no tener errores de memoria).

#endif // BMP_H
