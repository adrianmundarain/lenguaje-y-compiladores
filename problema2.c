#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

typedef struct
{
    long long *coeficientes;
    int grado;
} Polinomio;

typedef struct
{
    double tiempo_ejecucion;
    int grado;
    double valor_x;
    double resultado;
} ResultadoEjecucion;

// Gestión de memoria
Polinomio *crearPolinomio(int grado)
{
    Polinomio *polinomio = (Polinomio *)malloc(sizeof(Polinomio));
    if (polinomio == NULL)
        return NULL;

    polinomio->grado = grado;
    polinomio->coeficientes = (long long *)malloc((grado + 1) * sizeof(long long));

    if (polinomio->coeficientes == NULL)
    {
        free(polinomio);
        return NULL;
    }

    return polinomio;
}

void liberarPolinomio(Polinomio *polinomio)
{
    if (polinomio != NULL)
    {
        free(polinomio->coeficientes);
        free(polinomio);
    }
}

// Cálculo de coeficientes binomiales
Polinomio *generarCoeficientesBinomiales(int grado)
{
    Polinomio *polinomio = crearPolinomio(grado);
    if (polinomio == NULL)
    {
        printf("Error: No se pudo asignar memoria para el polinomio\n");
        exit(1);
    }

    // Inicializar primer coeficiente
    polinomio->coeficientes[0] = 1;

    // Generar coeficientes usando el triángulo de Pascal
    for (int fila = 1; fila <= grado; fila++)
    {
        polinomio->coeficientes[fila] = 1;
        for (int columna = fila - 1; columna > 0; columna--)
        {
            polinomio->coeficientes[columna] += polinomio->coeficientes[columna - 1];
        }
    }

    return polinomio;
}

// Visualización del polinomio
void mostrarCoeficientes(const Polinomio *polinomio)
{
    printf("Coeficientes: ");
    for (int i = 0; i <= polinomio->grado; i++)
    {
        printf("%lld ", polinomio->coeficientes[i]);
    }
    printf("\n");
}

void mostrarPolinomioCompleto(const Polinomio *polinomio)
{
    printf("(x+1)^%d = ", polinomio->grado);

    for (int exponente = polinomio->grado; exponente >= 0; exponente--)
    {
        if (polinomio->coeficientes[exponente] != 0)
        {
            if (exponente != polinomio->grado)
            {
                printf(" + ");
            }

            printf("%lld", polinomio->coeficientes[exponente]);

            if (exponente > 1)
            {
                printf("x^%d", exponente);
            }
            else if (exponente == 1)
            {
                printf("x");
            }
        }
    }
    printf("\n");
}

// Cálculo y evaluación del polinomio
void mostrarProcesoCalculo(const Polinomio *polinomio, double x)
{
    printf("Calculando f(%.2f) = ", x);
    for (int exponente = polinomio->grado; exponente >= 0; exponente--)
    {
        if (exponente == polinomio->grado)
        {
            printf("%lld*%.2f^%d", polinomio->coeficientes[exponente], x, exponente);
        }
        else
        {
            printf(" + %lld*%.2f^%d", polinomio->coeficientes[exponente], x, exponente);
        }
    }
    printf("\n");
}

void mostrarCalculoPasoAPaso(const Polinomio *polinomio, double x)
{
    printf("Paso a paso:\n");
    for (int exponente = polinomio->grado; exponente >= 0; exponente--)
    {
        double potencia_x = pow(x, exponente);
        double termino = polinomio->coeficientes[exponente] * potencia_x;
        int numero_termino = polinomio->grado - exponente + 1;

        printf("Termino %d: %lld*%.2f^%d", numero_termino,
               polinomio->coeficientes[exponente], x, exponente);
        printf(" = %lld*%.6f = %.6f\n",
               polinomio->coeficientes[exponente], potencia_x, termino);
    }
}

double evaluarPolinomio(const Polinomio *polinomio, double x)
{
    double resultado = 0.0;

    mostrarProcesoCalculo(polinomio, x);

    for (int exponente = polinomio->grado; exponente >= 0; exponente--)
    {
        resultado += polinomio->coeficientes[exponente] * pow(x, exponente);
    }

    mostrarCalculoPasoAPaso(polinomio, x);

    return resultado;
}

double verificarResultado(double x, int grado)
{
    return pow(x + 1, grado);
}

// Gestión de archivos
void guardarResultados(const Polinomio *polinomio, double tiempo_ejecucion)
{
    FILE *archivo = fopen("resultado_c.txt", "w");
    if (archivo == NULL)
    {
        printf("Error: No se pudo crear el archivo de resultados\n");
        return;
    }

    fprintf(archivo, "Coeficientes para (x+1)^%d:\n", polinomio->grado);
    for (int i = 0; i <= polinomio->grado; i++)
    {
        fprintf(archivo, "%lld ", polinomio->coeficientes[i]);
        if ((i + 1) % 10 == 0)
        {
            fprintf(archivo, "\n");
        }
    }
    fprintf(archivo, "\n\nTiempo de ejecucion: %.4f milisegundos\n", tiempo_ejecucion);
    fclose(archivo);

    printf("Resultados guardados en 'resultado_c.txt'\n");
}

// Entrada de datos
int leerEnteroPositivo(const char *mensaje)
{
    int valor;
    printf("%s", mensaje);
    scanf("%d", &valor);

    if (valor < 0)
    {
        printf("Error: El valor debe ser no negativo\n");
        exit(1);
    }

    return valor;
}

double leerDouble(const char *mensaje)
{
    double valor;
    printf("%s", mensaje);
    scanf("%lf", &valor);
    return valor;
}

// Función principal
int main()
{
    int grado;
    double valor_x;

    // Configuración
    grado = leerEnteroPositivo("Ingrese el valor de n: ");

    // Medir tiempo de generación
    clock_t inicio = clock();
    Polinomio *polinomio = generarCoeficientesBinomiales(grado);
    clock_t fin = clock();
    double tiempo_ejecucion = ((double)(fin - inicio)) / CLOCKS_PER_SEC * 1000.0;

    // Parte a) Mostrar coeficientes y polinomio
    printf("\n--- PARTE a) ---\n");
    mostrarCoeficientes(polinomio);

    if (grado <= 10)
    {
        mostrarPolinomioCompleto(polinomio);
    }
    else
    {
        printf("(Polinomio muy grande para mostrar)\n");
    }

    // Parte b) Evaluar polinomio
    printf("\n--- PARTE b) ---\n");
    valor_x = leerDouble("Ingrese el valor de x: ");

    double resultado = evaluarPolinomio(polinomio, valor_x);
    printf("Resultado final: f(%.2f) = %.6f\n", valor_x, resultado);

    // Verificación
    double resultado_verificacion = verificarResultado(valor_x, grado);
    printf("Verificacion: (%.2f+1)^%d = %.6f\n", valor_x, grado, resultado_verificacion);

    // Guardar resultados para n=100
    if (grado == 100)
    {
        guardarResultados(polinomio, tiempo_ejecucion);
    }

    printf("Tiempo de generacion de coeficientes: %.4f milisegundos\n", tiempo_ejecucion);

    // Liberar memoria
    liberarPolinomio(polinomio);

    return 0;
}