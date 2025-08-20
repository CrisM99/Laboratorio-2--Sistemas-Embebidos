/*#include <stdio.h>
#include <stdlib.h>
#include "bmp.h"
#include "imgops.h"
#include "kernels.h"

static void clear_input(void) {
    int c; while ((c=getchar())!='\n' && c!=EOF) {}
}

static void print_kernel(const int k[3][3]) {
    for (int j=0;j<3;++j) {
        for (int i=0;i<3;++i) printf("%4d", k[j][i]);
        printf("\n");
    }
}

int main(void) {
    const char *outputPath = "C:\\Users\\M513\\Documents\\build-BMPLabC-Desktop_Qt_5_14_2_MinGW_64_bit-Debug";

    char inPath[256];
    printf("Ingrese nombre del BMP (24 bits, sin compresion): ");
    fgets(inPath, sizeof(inPath), stdin);
    for (char *p=inPath; *p; ++p) if (*p=='\n') { *p='\0'; break; }

    Image img = {0};
    if (!bmp_read(inPath, &img)) {
        printf("Error leyendo BMP\n");
        return 1;
    }
    printf("Imagen cargada: %dx%d\n", img.width, img.height);

    printf("\nMENU:\n");
    printf("1) Escala de grises\n");
    printf("2) Convolucion\n");
    printf("Seleccione opcion: ");
    int op; scanf("%d", &op); clear_input();

    if (op == 1) {
        to_grayscale(&img);
        int result = bmp_write("salida_gris.bmp", &img, img.topDown);
        if (result) {
            printf("Guardado: %s\\salida_gris.bmp\n", outputPath);
        } else {
            printf("Error al guardar salida_gris.bmp\n");
        }
    }
    else if (op == 2) {
        printf("\nKernels:\n");
        printf("1) Laplaciano 8-neigh\n"); // Busca bordes horizontales en todas las dirreciones
        printf("2) Sobel X\n"); // Busca bordes verticales de (izquierda - Derecha) resalta lineas que suben y bajan
        printf("3) Sobel Y\n");
        printf("4) Sharpen\n");
        printf("5) Personalizado\n");
        printf("Seleccione: ");
        int kc; scanf("%d", &kc); clear_input();

        int K[3][3]; int divisor=1, offset=0;
        const int *srcK = NULL;

        switch (kc) {
            case 1: srcK = &K_LAPLACE8[0][0]; break;
            case 2: srcK = &K_SOBEL_X[0][0]; break;
            case 3: srcK = &K_SOBEL_Y[0][0]; break;
            case 4: srcK = &K_SHARPEN[0][0]; break;
            case 5: default: break;
        }

        if (srcK) {
            for (int j=0;j<3;++j) for (int i=0;i<3;++i) K[j][i] = srcK[j*3 + i];
            printf("Kernel:\n"); print_kernel(K);
            printf("Divisor (0=auto): "); scanf("%d", &divisor); clear_input();
            printf("Offset: "); scanf("%d", &offset); clear_input();
        } else {
            printf("Ingrese 9 valores del kernel:\n");
            for (int j=0;j<3;++j) for (int i=0;i<3;++i) scanf("%d", &K[j][i]);
            clear_input();
            printf("Divisor (0=auto): "); scanf("%d", &divisor); clear_input();
            printf("Offset: "); scanf("%d", &offset); clear_input();
        }

        // DEBUG: Verificar datos de entrada
        printf("DEBUG: Datos de entrada - Width: %d, Height: %d, Data: %p\n",
               img.width, img.height, (void*)img.data);

        Image out = {0};

        // === LÍNEAS DE DEBUG ===
        printf("=== DEBUG: Verificando datos de entrada ===\n");
        printf("Imagen fuente - Width: %d, Height: %d, Data: %p\n",
               img.width, img.height, (void*)img.data);

        printf("=== DEBUG: Antes de convolve3x3 ===\n");

        convolve3x3(&img, &out, K, divisor, offset);

        printf("=== DEBUG: Despues de convolve3x3 ===\n");
        printf("Imagen destino - Width: %d, Height: %d, Data: %p\n",
               out.width, out.height, (void*)out.data);

        if (out.data == NULL) {
            printf("ERROR CRITICO: La funcion convolve3x3 no creo datos de salida\n");
            printf("Esto significa que hay un problema en la implementacion de convolve3x3\n");
            bmp_free(&img);
            return 1;
        }

        // Verificar algunos píxeles de la imagen de salida
        printf("DEBUG: Verificando pixeles de salida:\n");
        printf("  Primer pixel - R:%d G:%d B:%d\n",
               out.data[0].r, out.data[0].g, out.data[0].b);
        printf("  Ultimo pixel - R:%d G:%d B:%d\n",
               out.data[(out.width * out.height) - 1].r,
               out.data[(out.width * out.height) - 1].g,
               out.data[(out.width * out.height) - 1].b);

        printf("=== DEBUG: Intentando guardar la convolucion ===\n");

        int write_result = bmp_write("salida_conv.bmp", &out, img.topDown);

        printf("=== DEBUG: Resultado de bmp_write: %d ===\n", write_result);

        if (write_result) {
            printf("✓ ÉXITO: Guardado exitoso: salida_conv.bmp\n");
        } else {
            printf("✗ ERROR: No se pudo guardar salida_conv.bmp\n");
            printf("El problema está en la funcion bmp_write\n");
        }

        bmp_free(&out);
    }
    else {
        printf("Opcion no valida\n");
    }

    bmp_free(&img);
    return 0;
}
*/


#include <stdio.h> // Incluye la biblioteca estándar de entrada/salida (printf, scanf, etc.)
#include <stdlib.h> // Incluye utilidades estándar (malloc, free, etc.)
#include "bmp.h" // Cabecera propia: funciones/estructuras para leer/escribir BMP
#include "imgops.h" // Cabecera propia: operaciones sobre imágenes (escala de grises, convolución)
#include "kernels.h"  // Cabecera propia: matrices (kernels) predefinidas para filtros

// Limpia el buffer del teclado
static void clear_input(void) {  // Define una función estática (visible solo en este archivo) para limpiar la entrada
    int c; while ((c=getchar())!='\n' && c!=EOF) {} // Lee y descarta caracteres hasta encontrar fin de línea o fin de archivo
}

// Imprime en pantalla el kernel elegido
static void print_kernel(const int k[3][3]) { // Función para mostrar por consola una matriz 3x3 de enteros
    for (int j=0; j<3; ++j) {  // Recorre filas del kernel (j: 0..2)
        for (int i=0; i<3; ++i) { // Recorre columnas del kernel (i: 0..2)
            printf("%4d", k[j][i]);
        }
        printf("\n"); // Salto de línea al terminar cada fila
    }
}

int main(void) {  // Punto de entrada del programa
    char inPath[256];  // Buffer para guardar la ruta/nombre del archivo BMP a leer
    printf("Ingrese nombre del archivo BMP: ");
    fgets(inPath, sizeof(inPath), stdin); // Lee una línea desde stdin (incluye el '\n' si cabe)
    for (char *p=inPath; *p; ++p) if (*p=='\n') { *p='\0'; break; } // Recorre la cadena y reemplaza el '\n' final por '\0'


    // === Leer imagen BMP ===
    Image img = {0}; // Crea una estructura Image inicializada a cero
    if (!bmp_read(inPath, &img)) { // Llama a bmp_read; si devuelve 0 (falso), hubo error al leer
        printf("Error leyendo BMP\n"); // Informa del error
        return 1; // Termina el programa con código de error 1
    }
    printf("Imagen cargada: %dx%d\n", img.width, img.height); // Muestra dimensiones de la imagen cargada

    // === Menú principal ===
    printf("\nMENU:\n"); // imprime el titulo del menu
    printf("1) Escala de grises\n");
    printf("2) Convolucion (filtros)\n");
    printf("Seleccione opcion: ");  // Pide al usuario que elija una opción
    int op; scanf("%d", &op); clear_input(); // Lee la opción (entero) y limpia el buffer (quita el '\n' sobrante)

    if (op == 1) {
        // === Conversión a escala de grises ===
        to_grayscale(&img); // Aplica la operación de convertir la imagen a escala de grises (modifica 'img' in-place)
        bmp_write("salida_gris.bmp", &img, img.topDown); // Guarda la imagen resultante en un nuevo archivo BMP
        printf("Guardado: salida_gris.bmp\n");  // Informa que se guardó el archivo
    }
    else if (op == 2) { // Si el usuario eligió 2 (convolución)
        // === Menú de kernels ===
        printf("\nKernels:\n"); // Muestra submenú de filtros disponibles
        printf("1) Laplaciano 8-neigh (bordes)\n"); // Opción 1: Laplaciano (detecta bordes, 8 vecinos)
        printf("2) Sobel X (bordes verticales)\n"); // Opción 2: Sobel en X (resalta bordes verticales)
        printf("3) Sobel Y (bordes horizontales)\n"); // Opción 3: Sobel en Y (resalta bordes horizontales)
        printf("4) Sharpen (enfocar)\n"); // Opción 4: Sharpen (aumenta nitidez)
        //printf("5) Personalizado\n"); // Opción 5: Definir manualmente un kernel 3x3
        printf("Seleccione: "); // Pide seleccionar un kernel
        int kc; scanf("%d", &kc); clear_input(); // Lee la opción de kernel y limpia el buffer

        int K[3][3]; // Matriz 3x3 local donde se almacenará el kernel a aplicar
        int divisor = 1, offset = 0; // Parámetros de normalización del filtro: divisor y desplazamiento
        const int *srcK = NULL; // Puntero a datos del kernel predefinido (si se elige uno)

        // Selección del kernel
        switch (kc) {
            case 1: srcK = &K_LAPLACE8[0][0]; break; // Apunta al primer elemento del kernel Laplaciano 3x3
            case 2: srcK = &K_SOBEL_X[0][0]; break; // Apunta al primer elemento del kernel Sobel X 3x3
            case 3: srcK = &K_SOBEL_Y[0][0]; break; // Apunta al primer elemento del kernel Sobel Y 3x3
            case 4: srcK = &K_SHARPEN[0][0]; break; // Apunta al primer elemento del kernel Sharpen 3x3
            case 5: default: break; // Para "Personalizado" o valor no reconocido, no se asigna srcK (queda NULL)
        }

        // Si se eligió un kernel predefinido
        if (srcK) {
            for (int j=0; j<3; ++j) // Copia fila por fila
                for (int i=0; i<3; ++i) // Copia columna por columna
                    K[j][i] = srcK[j*3 + i]; // Convierte del arreglo lineal (puntero) al arreglo 2D local K


            printf("Kernel elegido:\n"); // Informa que se mostrará el kernel
            print_kernel(K); // Imprime la matriz 3x3 elegida

            printf("Divisor (0=auto): "); scanf("%d", &divisor); clear_input();
            printf("Offset: "); scanf("%d", &offset); clear_input();
        }
        // Si se eligió un kernel personalizado
        else {
            printf("Ingrese 9 valores del kernel:\n"); // Pide los 9 enteros del kernel, en orden fila por fila
            for (int j=0; j<3; ++j) // Para cada fila.
                for (int i=0; i<3; ++i) // Para cada columna...
                    scanf("%d", &K[j][i]); // Lee el entero y lo guarda en K
            clear_input(); // Limpia el buffer de entrada después de los 9 números

            printf("Divisor (0=auto): "); scanf("%d", &divisor); clear_input();
            printf("Offset: "); scanf("%d", &offset); clear_input();
        }

        // === Aplicar convolución ===
        Image out = {0}; // Crea una imagen de salida inicializada a cero
        convolve3x3(&img, &out, K, divisor, offset);
        bmp_write("salida_conv.bmp", &out, img.topDown);
        printf("Guardado: salida_conv.bmp\n"); // Informa dónde se guardó
        bmp_free(&out); // Libera la memoria asociada a la imagen de salida
    }
    else {
        printf("Opcion no valida\n");
    }

    bmp_free(&img);  // Libera la memoria de la imagen original (evita fugas de memoria)
    return 0;  // Termina el programa exitosamente
}
