#include <iostream>
#include <cmath>
#include <cctype> // para tolower

// Definir la estructura de un punto en 2D
struct Point
{
    double x, y;
};

// Función para calcular la distancia entre dos puntos
// Más eficiente: pasamos por referencia constante (&) para no copiar los puntos en memoria
double calcularDistancia(const Point &p1, const Point &p2)
{
    // Fórmula: sqrt((x2 - x1)^2 + (y2 - y1)^2)
    return std::sqrt(std::pow(p2.x - p1.x, 2) + std::pow(p2.y - p1.y, 2));
}

// Función para leer las coordenadas de varios puntos
void leerPuntos(Point puntos[], int n)
{
    char respuesta;
    std::cout << "¿Desea ingresar los puntos manualmente? (s/n): ";
    std::cin >> respuesta;
    respuesta = std::tolower(respuesta); // manejar mayúsculas y minúsculas

    if (respuesta == 's')
    {
        // Leer las coordenadas de cada punto
        for (int i = 0; i < n; i++)
        {
            std::cout << "Ingrese las coordenadas del punto " << i + 1 << " (x, y): ";
            std::cin >> puntos[i].x >> puntos[i].y;
        }
    }
    else
    {
        // Usar puntos predeterminados (si n < 4, se llenan los que quepan)
        std::cout << "Usando puntos predeterminados...\n";
        Point predeterminados[4] = {{0, 0}, {3, 4}, {6, 8}, {9, 12}};
        for (int i = 0; i < n && i < 4; i++)
        {
            puntos[i] = predeterminados[i];
        }
        // Si n > 4 y el usuario eligió predeterminados, las posiciones restantes quedarán con (0,0).
        for (int i = 4; i < n; ++i) {
            // opcional: inicializar el resto con (0,0)
            puntos[i] = {0, 0};
        }
    }
}

// Función para calcular la distancia más cercana desde un punto específico
double calcularDistanciaMasCercana(Point puntos[], int n, const Point &pUsuario, int &indiceMasCercano)
{
    double distanciaMinima = calcularDistancia(pUsuario, puntos[0]);
    indiceMasCercano = 0;

    for (int i = 1; i < n; i++)
    {
        double d = calcularDistancia(pUsuario, puntos[i]);
        if (d < distanciaMinima)
        {
            distanciaMinima = d;
            indiceMasCercano = i;
        }
    }

    return distanciaMinima;
}

/*BONO:
   Distancia total si se recorren los puntos en orden
*/
double calcularDistanciaTotal(Point puntos[], int n)
{
    double suma = 0;
    for (int i = 0; i < n - 1; i++)
    {
        suma += calcularDistancia(puntos[i], puntos[i + 1]);
    }
    return suma;
}

// Función para mostrar el punto más cercano y la distancia
void mostrarResultado(Point puntos[], int indiceMasCercano, double distancia)
{
    std::cout << "El punto más cercano es: (" << puntos[indiceMasCercano].x << ", " << puntos[indiceMasCercano].y << ")\n";
    std::cout << "La distancia al punto más cercano es: " << distancia << std::endl;
}

int main()
{
    int n;
    std::cout << "Ingrese el número de puntos (mínimo 2): ";
    std::cin >> n;

    if (n < 2)
    {
        std::cout << "Se necesitan al menos 2 puntos para calcular las distancias.\n";
        return 1;
    }

    Point *puntos = new Point[n]; // arreglo dinámico para soportar n puntos

    // Leer los puntos (manual o predeterminado)
    leerPuntos(puntos, n);

    // Ingresar el punto del usuario
    Point pUsuario;
    std::cout << "Ingrese las coordenadas del punto desde el que calcular la distancia (x, y): ";
    std::cin >> pUsuario.x >> pUsuario.y;

    // Calcular la distancia más cercana
    int indiceMasCercano;
    double distancia = calcularDistanciaMasCercana(puntos, n, pUsuario, indiceMasCercano);

    // Mostrar el resultado
    mostrarResultado(puntos, indiceMasCercano, distancia);

    // BONUS: calcular distancia total recorrida
    double distanciaTotal = calcularDistanciaTotal(puntos, n);
    std::cout << "La distancia total al recorrer todos los puntos en orden es: " << distanciaTotal << std::endl;

    delete[] puntos; // liberar memoria dinámica
    return 0;
}
