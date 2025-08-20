#include "bmp.h"        // Incluye la definición de las estructuras y funciones relacionadas con BMP
#include <stdlib.h>     // Para malloc, free, calloc
#include <string.h>     // Para memset

// ----------------------------------------------------------
// Función auxiliar: calcula el tamaño en bytes de una fila de píxeles
// en un archivo BMP (incluye el relleno para múltiplos de 4 bytes).
// ----------------------------------------------------------
static int row_size_bytes(int width, int bitsPerPixel) {
    int bytesPerRowNoPad = (width * bitsPerPixel + 7) / 8; // Bytes sin relleno
    return (bytesPerRowNoPad + 3) & ~3; // Ajusta al múltiplo de 4 más cercano
}

// ----------------------------------------------------------
// Función: bmp_read
// Lee un archivo BMP de 24 bits, sin compresión, y lo carga en memoria.
// ----------------------------------------------------------
int bmp_read(const char *path, Image *out) {
    memset(out, 0, sizeof(*out));                // Limpia la estructura "out" en memoria
    FILE *f = fopen(path, "rb");                 // Abre el archivo en modo lectura binaria
    if (!f) { perror("fopen"); return 0; }       // Error si no se pudo abrir

    BITMAPFILEHEADER fh;                         // Cabecera del archivo BMP
    BITMAPINFOHEADER ih;                         // Cabecera de información del BMP
    fread(&fh, sizeof(fh), 1, f);                // Lee la cabecera de archivo
    fread(&ih, sizeof(ih), 1, f);                // Lee la cabecera de información

    // Verifica que el archivo sea BMP válido de 24 bits sin compresión
    if (fh.bfType != 0x4D42 || ih.biBitCount != 24 || ih.biCompression != 0) {
        fclose(f); return 0;
    }

    int width = ih.biWidth;                      // Ancho de la imagen
    int heightAbs = ih.biHeight < 0 ? -ih.biHeight : ih.biHeight; // Altura absoluta
    int topDown = (ih.biHeight < 0);             // Si la altura es negativa, es "top-down"
    int rowSize = row_size_bytes(width, ih.biBitCount); // Tamaño de fila con relleno

    Pixel *data = malloc(width * heightAbs * sizeof(Pixel)); // Reserva memoria para los píxeles
    if (!data) { fclose(f); return 0; }          // Error si no hay memoria

    fseek(f, fh.bfOffBits, SEEK_SET);            // Salta hasta donde empiezan los datos de píxeles
    uint8_t *row = malloc(rowSize);              // Buffer temporal para leer una fila
    if (!row) { free(data); fclose(f); return 0; }

    // Lee cada fila de la imagen
    for (int fileRow = 0; fileRow < heightAbs; ++fileRow) {
        fread(row, 1, rowSize, f);                         // Lee una fila completa
        int dstRow = topDown ? fileRow : (heightAbs - 1 - fileRow); // Ajusta top-down o bottom-up
        Pixel *dst = data + dstRow * width;                // Apunta a la fila en memoria
        for (int x = 0; x < width; ++x) {                  // Recorre los píxeles de la fila
            dst[x].b = row[x*3 + 0]; // Canal azul
            dst[x].g = row[x*3 + 1]; // Canal verde
            dst[x].r = row[x*3 + 2]; // Canal rojo
        }
    }

    free(row);                                // Libera buffer temporal
    fclose(f);                                // Cierra archivo
    out->width = width;                       // Guarda ancho
    out->height = heightAbs;                  // Guarda altura
    out->topDown = topDown;                   // Guarda orientación
    out->data = data;                         // Guarda píxeles en estructura
    return 1;                                 // Éxito
}

// ----------------------------------------------------------
// Función: bmp_write
// Escribe una imagen en memoria a un archivo BMP de 24 bits.
// ----------------------------------------------------------
int bmp_write(const char *path, const Image *img, int topDownLikeSource) {
    FILE *f = fopen(path, "wb");              // Abre archivo en modo escritura binaria
    if (!f) { perror("fopen"); return 0; }

    int width = img->width;
    int height = img->height;
    int bpp = 24;                             // Bits por píxel
    int rowSize = row_size_bytes(width, bpp); // Tamaño de fila con relleno
    uint32_t pixelArraySize = rowSize * height; // Tamaño de datos de imagen

    BITMAPFILEHEADER fh = {0};                // Inicializa cabecera de archivo
    BITMAPINFOHEADER ih = {0};                // Inicializa cabecera de información

    fh.bfType = 0x4D42;                       // "BM" en ASCII
    fh.bfOffBits = sizeof(fh) + sizeof(ih);   // Offset donde empiezan los píxeles
    fh.bfSize = fh.bfOffBits + pixelArraySize;// Tamaño total del archivo

    ih.biSize = sizeof(ih);                   // Tamaño de cabecera de información
    ih.biWidth = width;                       // Ancho
    ih.biHeight = topDownLikeSource ? -height : height; // Negativo si es top-down
    ih.biPlanes = 1;                          // Siempre 1
    ih.biBitCount = 24;                       // 24 bits
    ih.biCompression = 0;                     // Sin compresión
    ih.biSizeImage = pixelArraySize;          // Tamaño de datos de imagen

    fwrite(&fh, sizeof(fh), 1, f);            // Escribe cabecera de archivo
    fwrite(&ih, sizeof(ih), 1, f);            // Escribe cabecera de información

    uint8_t *row = calloc(rowSize, 1);        // Reserva memoria para una fila con padding
    for (int fileRow = 0; fileRow < height; ++fileRow) {
        int srcRow = topDownLikeSource ? fileRow : (height - 1 - fileRow); // Ajusta orientación
        const Pixel *src = img->data + srcRow * width; // Obtiene fila de píxeles
        for (int x = 0; x < width; ++x) {     // Copia píxeles a buffer
            row[x*3 + 0] = src[x].b;          // Azul
            row[x*3 + 1] = src[x].g;          // Verde
            row[x*3 + 2] = src[x].r;          // Rojo
        }
        fwrite(row, 1, rowSize, f);           // Escribe fila en el archivo
    }

    free(row);                                // Libera buffer temporal
    fclose(f);                                // Cierra archivo
    return 1;                                 // Éxito
}

// ----------------------------------------------------------
// Función: bmp_free
// Libera la memoria de una imagen cargada en memoria.
// ----------------------------------------------------------
void bmp_free(Image *img) {
    free(img->data);    // Libera la memoria reservada para los píxeles
    img->data = NULL;   // Evita apuntar a memoria basura
}

