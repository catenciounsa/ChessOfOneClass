#include <iostream>
#include <iomanip>

class AjedrezCompacto {
private:
    // Cada int guarda 8 casillas (4 bits cada una = 32 bits)
    int tablero[8];

public:
    AjedrezCompacto() {
        // Inicializar todo el tablero como "Vacío" (valor 12)
        for(int i = 0; i < 8; i++) {
            tablero[i] = 0;
            for(int c = 0; c < 8; c++) {
                set(i, c, 12);
            }
        }
    }

    // Función SET: Guarda el valor (0-12) en la coordenada (x, y)
    // x = fila, y = columna
    void set(int x, int y, int valor) {
        int desplazamiento = y * 4;
        // 1. Limpiar los 4 bits actuales en esa posición
        tablero[x] &= ~(0xF << desplazamiento);
        // 2. Colocar el nuevo valor (asegurando que sea de 4 bits con & 0xF)
        tablero[x] |= ((valor & 0xF) << desplazamiento);
    }

    // Función GET: Extrae el valor basado en lo que guarda cada sección de bits
    int get(int x, int y) {
        int desplazamiento = y * 4;
        // Desplazamos los bits a la derecha y aislamos los últimos 4 con una máscara
        return (tablero[x] >> desplazamiento) & 0xF;
    }

    void inicializarPartida() {
        // Piezas mayores: Torre=3/9, Caballo=1/7, Alfil=2/8, Reina=4/10, Rey=5/11
        int ordenB[] = {3, 1, 2, 4, 5, 2, 1, 3};
        int ordenN[] = {9, 7, 8, 10, 11, 8, 7, 9};

        for (int i = 0; i < 8; i++) {
            set(0, i, ordenB[i]); // Fila 0: Blancas mayores
            set(1, i, 0);        // Fila 1: Peones blancos (0)
            set(6, i, 6);        // Fila 6: Peones negros (6)
            set(7, i, ordenN[i]); // Fila 7: Negras mayores
        }
    }

    void dibujar() {
        std::cout << "   0  1  2  3  4  5  6  7 (Y)" << std::endl;
        std::cout << "  -------------------------" << std::endl;
        for (int x = 7; x >= 0; x--) {
            std::cout << x << "|";
            for (int y = 0; y < 8; y++) {
                int v = get(x, y);
                if (v == 12) std::cout << " . "; // Representación visual de vacío
                else std::cout << std::setw(2) << v << " ";
            }
            std::cout << "|" << std::endl;
        }
        std::cout << "  -------------------------" << std::endl;
        std::cout << "(X)" << std::endl;
    }
};

int main() {
    AjedrezCompacto miTablero;
    miTablero.inicializarPartida();
    
    // Ejemplo de uso de get(x, y)
    std::cout << "Valor en (0, 4) [Rey Blanco]: " << miTablero.get(0, 4) << std::endl;
    
    miTablero.dibujar();

    return 0;
}
