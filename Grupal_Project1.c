#include <stdio.h>
#include <string.h>  // Para strlen y manejo de cadenas

int main() {
    // Variables del producto
    int id;
    char nombre[100];  // Cadena para el nombre (máx. 99 caracteres + null)
    int stock = 0;     // Stock inicial en 0
    float precio = 0.0; // Precio unitario inicial en 0
    float ganancias = 0.0; // Ganancias acumuladas iniciales en 0

    int opcion;        // Para el menú
    int unidades;      // Unidades a vender o reabastecer
    int registroCompletado = 0; // Bandera para verificar si el producto está registrado

    // Bucle principal del programa (do-while para ejecutar al menos una vez)
    do {
        // Mostrar menú
        printf("\n=== GESTION DE VENTAS DE PRODUCTO ===\n");
        printf("1. Registrar datos del producto\n");
        printf("2. Vender unidades\n");
        printf("3. Reabastecer stock\n");
        printf("4. Consultar información del producto\n");
        printf("5. Mostrar ganancias totales\n");
        printf("6. Salir\n");
        printf("Seleccione una opcion: ");
        scanf("%d", &opcion);
        fflush(stdin);  // Limpiar buffer de entrada (buena práctica en algunos compiladores)

        switch (opcion) {
            case 1:  // Registrar datos del producto
                printf("Ingrese ID del producto: ");
                scanf("%d", &id);
                fflush(stdin);
                printf("Ingrese nombre del producto: ");
                fgets(nombre, sizeof(nombre), stdin);  // fgets es más seguro para cadenas
                // Eliminar salto de línea residual si existe
                if (nombre[strlen(nombre) - 1] == '\n') {
                    nombre[strlen(nombre) - 1] = '\0';
                }
                printf("Ingrese cantidad inicial en stock: ");
                scanf("%d", &stock);
                printf("Ingrese precio unitario: ");
                scanf("%f", &precio);
                registroCompletado = 1;  // Marcar como registrado
                printf("Producto registrado exitosamente.\n");
                break;

            case 2:  // Vender unidades
                if (!registroCompletado) {
                    printf("Error: Debe registrar el producto primero (opcion 1).\n");
                    break;
                }
                printf("Unidades disponibles en stock: %d\n", stock);
                printf("Ingrese cantidad a vender: ");
                scanf("%d", &unidades);
                fflush(stdin);

                // Validación: Verificar si hay suficiente stock
                if (unidades <= 0) {
                    printf("Error: La cantidad debe ser positiva.\n");
                } else if (unidades > stock) {
                    printf("Error: No hay suficiente stock. Stock actual: %d\n", stock);
                } else {
                    // Realizar venta
                    stock -= unidades;
                    ganancias += (unidades * precio);  // Actualizar ganancias
                    printf("Venta realizada: %d unidades vendidas por $%.2f cada una.\n", unidades, precio);
                    printf("Nuevo stock: %d\n", stock);
                }
                break;

            case 3:  // Reabastecer stock
                if (!registroCompletado) {
                    printf("Error: Debe registrar el producto primero (opcion 1).\n");
                    break;
                }
                printf("Stock actual: %d\n", stock);
                printf("Ingrese cantidad a reabastecer: ");
                scanf("%d", &unidades);
                fflush(stdin);

                if (unidades <= 0) {
                    printf("Error: La cantidad debe ser positiva.\n");
                } else {
                    stock += unidades;
                    printf("Reabastecimiento realizado: +%d unidades.\n", unidades);
                    printf("Nuevo stock: %d\n", stock);
                }
                break;

            case 4:  // Consultar información
                if (!registroCompletado) {
                    printf("Error: Debe registrar el producto primero (opcion 1).\n");
                    break;
                }
                printf("\n=== INFORMACION DEL PRODUCTO ===\n");
                printf("ID: %d\n", id);
                printf("Nombre: %s\n", nombre);
                printf("Stock actual: %d unidades\n", stock);
                printf("Precio unitario: $%.2f\n", precio);
                break;

            case 5:  // Mostrar ganancias
                if (!registroCompletado) {
                    printf("Error: Debe registrar el producto primero (opcion 1).\n");
                    break;
                }
                printf("Ganancias totales obtenidas: $%.2f\n", ganancias);
                break;

            case 6:  // Salir
                printf("Saliendo del programa. ¡Gracias por usar el sistema!\n");
                break;

            default:
                printf("Opcion invalida. Intente nuevamente.\n");
                break;
        }
    } while (opcion != 6);  // Continuar hasta que se seleccione salir

    return 0;
}
