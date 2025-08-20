#include "imgops.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

// Función para clampear valores entre 0 y 255 (un “guardia” que corrige los valores que se salen de ese rango)
unsigned char clampi(int v) {
    if (v < 0) return 0;
    if (v > 255) return 255;
    return (unsigned char)v;
}

// Convertir a escala de grises
void to_grayscale(Image *img) {
    if (!img || !img->data) return;

    for (int i = 0; i < img->width * img->height; i++) {
        // Fórmula estándar para escala de grises
        unsigned char gray = (unsigned char)(
            0.299f * img->data[i].r +
            0.587f * img->data[i].g +
            0.114f * img->data[i].b
        );
        img->data[i].r = gray;
        img->data[i].g = gray;
        img->data[i].b = gray;
    }
}

// Aplicar convolución 3x3
void convolve3x3(const Image *src, Image *dst, const int k[3][3], int divisor, int offset) {
    if (!src || !src->data || !dst) {
        printf("ERROR: Parámetros inválidos en convolve3x3\n");
        return;
    }

    printf("DEBUG: Iniciando convolve3x3...\n");

    // Inicializar la imagen de destino
    dst->width = src->width;
    dst->height = src->height;
    dst->topDown = src->topDown;

    // Asignar memoria para los píxeles de destino
    dst->data = malloc(src->width * src->height * sizeof(Pixel));
    if (!dst->data) {
        printf("ERROR: No se pudo asignar memoria para imagen de destino\n");
        dst->width = dst->height = 0;
        return;
    }

    printf("DEBUG: Memoria asignada para imagen %dx%d\n", dst->width, dst->height);

    // Variables para facilitar el acceso
    int w = src->width;
    int h = src->height;

    // Calcular divisor automático si es 0
    if (divisor == 0) {
        divisor = 0;
        for (int j = 0; j < 3; j++) {
            for (int i = 0; i < 3; i++) {
                divisor += k[j][i];
            }
        }
        if (divisor == 0) divisor = 1; // Evitar división por cero
    }

    printf("DEBUG: Usando divisor = %d, offset = %d\n", divisor, offset);

    // Copiar la imagen original primero (para manejar los bordes)
    memcpy(dst->data, src->data, w * h * sizeof(Pixel));

    printf("DEBUG: Comenzando convolución...\n");

    // Aplicar convolución solo en píxeles internos (evitar bordes)
    for (int y = 1; y < h - 1; y++) {
        for (int x = 1; x < w - 1; x++) {
            int sumR = 0, sumG = 0, sumB = 0;

            // Aplicar kernel 3x3
            for (int ky = -1; ky <= 1; ky++) {
                for (int kx = -1; kx <= 1; kx++) {
                    int pixelIndex = (y + ky) * w + (x + kx);
                    sumR += src->data[pixelIndex].r * k[ky + 1][kx + 1];
                    sumG += src->data[pixelIndex].g * k[ky + 1][kx + 1];
                    sumB += src->data[pixelIndex].b * k[ky + 1][kx + 1];
                }
            }

            // Aplicar divisor y offset, luego clampear
            int dstIndex = y * w + x;
            dst->data[dstIndex].r = clampi((sumR / divisor) + offset);
            dst->data[dstIndex].g = clampi((sumG / divisor) + offset);
            dst->data[dstIndex].b = clampi((sumB / divisor) + offset);
        }

        // Mostrar progreso cada 50 filas
        if (y % 50 == 0) {
            printf("DEBUG: Procesando fila %d de %d\n", y, h);
        }
    }

    printf("DEBUG: Convolución completada exitosamente\n");
}
