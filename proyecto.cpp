#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_font.h>

#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
#include <set>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <cstring>
#include <string>
#include <cstdio>
#include <algorithm>

using namespace std;

//  Maneja la matriz 3x3 del juego y las reglas de movimiento
class Tablero {
private:
    int matriz[3][3] = {};
    int filaCero = 2;
    int colCero = 2;

    // Busca donde quedo el 0 (espacio vacio) y guarda su fila y columna
    void actualizarPosicionCero() {
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (this->matriz[i][j] == 0) {
                    this->filaCero = i;
                    this->colCero = j;
                    return;
                }
            }
        }
    }

    // Cuenta cuantos pares de fichas estan desordenados (ignora el 0)
    int contarInversiones(const int datos[3][3]) const {
        int lista[9] = {};
        int cont = 0;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (datos[i][j] != 0) {
                    lista[cont++] = datos[i][j];
                }
            }
        }
        int inversiones = 0;
        for (int i = 0; i < cont - 1; i++) {
            for (int j = i + 1; j < cont; j++) {
                if (lista[i] > lista[j]) {
                    inversiones++;
                }
            }
        }
        return inversiones;
    }

public:
    // Constructor: llena el tablero en orden del 1 al 8 y pone el 0 al final
    Tablero() {
        int num = 1;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (i == 2 && j == 2) {
                    this->matriz[i][j] = 0;
                }
                else {
                    this->matriz[i][j] = num++;
                }
            }
        }
        this->filaCero = 2;
        this->colCero = 2;
    }

    // Copia una matriz externa dentro del tablero y actualiza donde esta el 0
    void setMatriz(const int nuevaMatriz[3][3]) {
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                this->matriz[i][j] = nuevaMatriz[i][j];
            }
        }
        this->actualizarPosicionCero();
    }

    // Guarda el contenido actual de la matriz en otro arreglo 3x3
    void getMatriz(int destino[3][3]) const {
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                destino[i][j] = this->matriz[i][j];
            }
        }
    }

    // Mezcla los numeros al azar hasta obtener un tablero que si tenga solucion
    void generarAleatorioResoluble(const Tablero& meta) {
        int numeros[9] = { 0, 1, 2, 3, 4, 5, 6, 7, 8 };
        do {
            for (int i = 8; i > 0; i--) {
                int j = rand() % (i + 1);
                int temp = numeros[i];
                numeros[i] = numeros[j];
                numeros[j] = temp;
            }
            int idx = 0;
            for (int i = 0; i < 3; i++) {
                for (int j = 0; j < 3; j++) {
                    this->matriz[i][j] = numeros[idx++];
                }
            }
            this->actualizarPosicionCero();
        } while (!this->esResolubleHacia(meta) || this->esIgualA(meta));
    }

    // Revisa si ambos tableros tienen la misma paridad de inversiones para saber si hay solucion
    bool esResolubleHacia(const Tablero& meta) const {
        int invInicio = this->contarInversiones(this->matriz);
        int invMeta = this->contarInversiones(meta.matriz);
        return (invInicio % 2) == (invMeta % 2);
    }

    // Mueve una ficha (1 al 8) al espacio vacio solo si esta pegada a el
    bool moverFicha(int ficha) {
        if (ficha < 1 || ficha > 8) return false;

        int filaFicha = -1;
        int colFicha = -1;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (this->matriz[i][j] == ficha) {
                    filaFicha = i;
                    colFicha = j;
                }
            }
        }

        if (filaFicha == -1 || colFicha == -1) return false;

        int dist = abs(filaFicha - this->filaCero) + abs(colFicha - this->colCero);
        if (dist == 1) {
            this->matriz[this->filaCero][this->colCero] = ficha;
            this->matriz[filaFicha][colFicha] = 0;
            this->filaCero = filaFicha;
            this->colCero = colFicha;
            return true;
        }
        return false;
    }

    // Calcula la distancia Manhattan total de todas las fichas respecto al tablero meta
    int calcularManhattan(const Tablero& meta) const {
        int distanciaTotal = 0;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                int valor = this->matriz[i][j];
                if (valor != 0) {
                    for (int mi = 0; mi < 3; mi++) {
                        for (int mj = 0; mj < 3; mj++) {
                            if (meta.matriz[mi][mj] == valor) {
                                distanciaTotal += abs(i - mi) + abs(j - mj);
                            }
                        }
                    }
                }
            }
        }
        return distanciaTotal;
    }

    // Compara casilla por casilla si dos tableros son iguales
    bool esIgualA(const Tablero& otro) const {
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (this->matriz[i][j] != otro.matriz[i][j]) return false;
            }
        }
        return true;
    }

    // Convierte el tablero en un numero entero de 9 digitos para identificar estados repetidos
    long long obtenerFirma() const {
        long long firma = 0;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                firma = firma * 10 + this->matriz[i][j];
            }
        }
        return firma;
    }

    // Devuelve la fila del espacio vacio
    int getFilaCero() const { return this->filaCero; }

    // Devuelve la columna del espacio vacio
    int getColCero() const { return this->colCero; }

    // Devuelve el numero guardado en una posicion (f, c)
    int getValorEn(int f, int c) const { return this->matriz[f][c]; }
};

// Guarda cada estado del tablero dentro del arbol de busqueda
struct NodoAStar {
    Tablero estado;
    int g = 0;                  // Movimientos realizados hasta este nodo
    int h = 0;                  // Distancia Manhattan estimada a la meta
    int f = 0;                  // Costo total f = g + h
    int fichaMovida = -1;
    int primerMovimiento = -1;  // Primera ficha movida desde el inicio (para sugerencias)
    vector<Tablero> camino;     // Lista de tableros desde el inicio hasta este estado

    // Permite que la cola de prioridad ordene primero los nodos con menor f
    bool operator>(const NodoAStar& otro) const {
        if (this->f == otro.f) {
            return this->h > otro.h;
        }
        return this->f > otro.f;
    }
};

// Encuentra el camino mas corto usando A* y Manhattan
class SolucionadorAStar {
public:
    // Busca la ruta optima desde inicio hasta meta y devuelve la primera ficha a mover
    static bool resolver(const Tablero& inicio, const Tablero& meta,
        vector<Tablero>& caminoSolucion, int& fichaSugerida,
        int limiteProfundidad = -1) {
        if (!inicio.esResolubleHacia(meta)) {
            return false;
        }

        priority_queue<NodoAStar, vector<NodoAStar>, greater<NodoAStar>> abiertos;
        set<long long> cerrados;

        NodoAStar raiz;
        raiz.estado = inicio;
        raiz.g = 0;
        raiz.h = inicio.calcularManhattan(meta);
        raiz.f = raiz.g + raiz.h;
        raiz.fichaMovida = -1;
        raiz.primerMovimiento = -1;
        raiz.camino.push_back(inicio);

        abiertos.push(raiz);
        NodoAStar mejorNodoAcotado = raiz;

        int dFila[4] = { -1, 1, 0, 0 };
        int dCol[4] = { 0, 0, -1, 1 };

        while (!abiertos.empty()) {
            NodoAStar actual = abiertos.top();
            abiertos.pop();

            if (actual.h < mejorNodoAcotado.h && actual.g > 0) {
                mejorNodoAcotado = actual;
            }

            if (actual.estado.esIgualA(meta)) {
                caminoSolucion = actual.camino;
                fichaSugerida = actual.primerMovimiento;
                return true;
            }

            long long firmaActual = actual.estado.obtenerFirma();
            if (cerrados.count(firmaActual)) {
                continue;
            }
            cerrados.insert(firmaActual);

            if (limiteProfundidad != -1 && actual.g >= limiteProfundidad) {
                continue;
            }

            int f0 = actual.estado.getFilaCero();
            int c0 = actual.estado.getColCero();

            for (int dir = 0; dir < 4; dir++) {
                int nf = f0 + dFila[dir];
                int nc = c0 + dCol[dir];

                if (nf >= 0 && nf < 3 && nc >= 0 && nc < 3) {
                    int ficha = actual.estado.getValorEn(nf, nc);
                    Tablero siguiente = actual.estado;
                    siguiente.moverFicha(ficha);

                    if (!cerrados.count(siguiente.obtenerFirma())) {
                        NodoAStar hijo;
                        hijo.estado = siguiente;
                        hijo.g = actual.g + 1;
                        hijo.h = siguiente.calcularManhattan(meta);
                        hijo.f = hijo.g + hijo.h;
                        hijo.fichaMovida = ficha;
                        hijo.primerMovimiento = (actual.g == 0) ? ficha : actual.primerMovimiento;
                        hijo.camino = actual.camino;
                        hijo.camino.push_back(siguiente);

                        abiertos.push(hijo);
                    }
                }
            }
        }

        if (limiteProfundidad != -1 && mejorNodoAcotado.primerMovimiento != -1) {
            fichaSugerida = mejorNodoAcotado.primerMovimiento;
            caminoSolucion = mejorNodoAcotado.camino;
            return true;
        }

        return false;
    }
};

// ============================================================================
// ESTRUCTURAS Y CLASE PARA ARCHIVOS BINARIOS (Partidas y Puntajes)
// ============================================================================

// Datos que se guardan por cada partida en el archivo binario
struct RegistroPartida {
    bool activa = false;
    char alias[30] = {};
    int tipoModo = 1;       // 1 = Manual, 2 = Inteligente
    int movimientos = 0;
    int matrizActual[3][3] = {};
    int matrizMeta[3][3] = {};
};

// Datos que se guardan por cada record en la tabla de puntajes
struct RegistroPuntaje {
    bool activo = false;
    char alias[30] = {};
    int movimientos = 0;
    int puntos = 0;
};

// Clase encargada de leer y escribir partidas y puntajes en disco
class GestorArchivos {
private:
    const char* nombreArchivoPartidas = "partidas.bin";
    const char* nombreArchivoPuntajes = "puntajes.bin";
    RegistroPartida ranuras[3];
    RegistroPuntaje topPuntajes[5];

    // Pone las 3 ranuras de partidas como vacias por defecto
    void inicializarVacio() {
        for (int i = 0; i < 3; i++) {
            this->ranuras[i].activa = false;
            snprintf(this->ranuras[i].alias, sizeof(this->ranuras[i].alias), "Vacia");
            this->ranuras[i].tipoModo = 1;
            this->ranuras[i].movimientos = 0;
        }
    }

    // Pone los 5 lugares del ranking de puntajes como vacios
    void inicializarPuntajesVacios() {
        for (int i = 0; i < 5; i++) {
            this->topPuntajes[i].activo = false;
            snprintf(this->topPuntajes[i].alias, sizeof(this->topPuntajes[i].alias), "---");
            this->topPuntajes[i].movimientos = 0;
            this->topPuntajes[i].puntos = 0;
        }
    }

public:
    // Constructor: carga automaticamente las partidas y puntajes guardados
    GestorArchivos() {
        this->cargarDesdeArchivo();
        this->cargarPuntajes();
    }

    // Lee las 3 ranuras desde partidas.bin (si no existe, crea el archivo)
    void cargarDesdeArchivo() {
        ifstream archivo(this->nombreArchivoPartidas, ios::binary);
        if (!archivo.is_open()) {
            this->inicializarVacio();
            this->guardarEnArchivo();
            return;
        }
        archivo.read(reinterpret_cast<char*>(this->ranuras), sizeof(this->ranuras));
        archivo.close();
        for (int i = 0; i < 3; i++) this->ranuras[i].alias[29] = '\0';
    }

    // Escribe el arreglo de 3 ranuras en partidas.bin
    void guardarEnArchivo() {
        ofstream archivo(this->nombreArchivoPartidas, ios::binary | ios::trunc);
        if (archivo.is_open()) {
            archivo.write(reinterpret_cast<const char*>(this->ranuras), sizeof(this->ranuras));
            archivo.close();
        }
    }

    // Lee los 5 mejores puntajes desde puntajes.bin
    void cargarPuntajes() {
        ifstream archivo(this->nombreArchivoPuntajes, ios::binary);
        if (!archivo.is_open()) {
            this->inicializarPuntajesVacios();
            this->guardarPuntajes();
            return;
        }
        archivo.read(reinterpret_cast<char*>(this->topPuntajes), sizeof(this->topPuntajes));
        archivo.close();
        for (int i = 0; i < 5; i++) this->topPuntajes[i].alias[29] = '\0';
    }

    // Guarda el arreglo de puntajes en puntajes.bin
    void guardarPuntajes() {
        ofstream archivo(this->nombreArchivoPuntajes, ios::binary | ios::trunc);
        if (archivo.is_open()) {
            archivo.write(reinterpret_cast<const char*>(this->topPuntajes), sizeof(this->topPuntajes));
            archivo.close();
        }
    }

    // Calcula puntos segun movimientos y los inserta ordenados de mayor a menor en el Top 5
    void registrarPuntaje(const string& alias, int movs) {
        int puntosCalc = max(100, 1000 - movs * 15);
        RegistroPuntaje nuevo;
        nuevo.activo = true;
        snprintf(nuevo.alias, sizeof(nuevo.alias), "%s", alias.c_str());
        nuevo.movimientos = movs;
        nuevo.puntos = puntosCalc;

        for (int i = 0; i < 5; i++) {
            if (!this->topPuntajes[i].activo || nuevo.puntos > this->topPuntajes[i].puntos) {
                for (int j = 4; j > i; j--) {
                    this->topPuntajes[j] = this->topPuntajes[j - 1];
                }
                this->topPuntajes[i] = nuevo;
                this->guardarPuntajes();
                break;
            }
        }
    }

    // Devuelve el registro de puntaje en la posicion indicada (0 a 4)
    RegistroPuntaje obtenerPuntaje(int indice) const {
        return this->topPuntajes[indice];
    }

    // Busca una ranura desocupada (0 a 2) o regresa -1 si todas estan llenas
    int buscarRanuraLibre() const {
        for (int i = 0; i < 3; i++) {
            if (!this->ranuras[i].activa) return i;
        }
        return -1;
    }

    // Borra los datos de una ranura y actualiza el archivo binario
    void eliminarRanura(int indice) {
        if (indice >= 0 && indice < 3) {
            this->ranuras[indice].activa = false;
            snprintf(this->ranuras[indice].alias, sizeof(this->ranuras[indice].alias), "Vacia");
            this->ranuras[indice].movimientos = 0;
            this->guardarEnArchivo();
        }
    }

    // Guarda una partida en la ranura elegida
    void guardarPartidaEnRanura(int indice, const RegistroPartida& datos) {
        if (indice >= 0 && indice < 3) {
            this->ranuras[indice] = datos;
            this->ranuras[indice].activa = true;
            this->guardarEnArchivo();
        }
    }

    // Devuelve la informacion almacenada en una ranura
    RegistroPartida obtenerRanura(int indice) const {
        return this->ranuras[indice];
    }
};

// Elementos y funciones auxiliares para Allegro 5
const int ANCHO_PANTALLA = 800;
const int ALTO_PANTALLA = 600;

// Estados posibles de la ventana del juego
enum Pantalla {
    MENU_PRINCIPAL,
    SUBMENU_JUGAR,
    CARGAR_PARTIDA,
    BORRAR_RANURA,
    NUEVA_PARTIDA_CONFIG,
    JUEGO_MANUAL,
    CONFIG_INTELIGENTE,
    JUEGO_INTELIGENTE,
    PUNTAJES
};

// Estructura para representar un boton rectangular con su texto y colores
struct Boton {
    Boton(float x_ = 0.0f, float y_ = 0.0f, float w_ = 0.0f, float h_ = 0.0f, const string& t_ = "",
        ALLEGRO_COLOR cf = { 0.0f, 0.0f, 0.0f, 1.0f }, ALLEGRO_COLOR ct = { 1.0f, 1.0f, 1.0f, 1.0f })
        : x(x_), y(y_), w(w_), h(h_), texto(t_), colorFondo(cf), colorTexto(ct) {
    }
    float x = 0.0f;
    float y = 0.0f;
    float w = 0.0f;
    float h = 0.0f;
    string texto = "";
    ALLEGRO_COLOR colorFondo = { 0.0f, 0.0f, 0.0f, 1.0f };
    ALLEGRO_COLOR colorTexto = { 1.0f, 1.0f, 1.0f, 1.0f };
};

// Verifica si las coordenadas (px, py) estan dentro de un rectangulo
static bool puntoEnRectangulo(float px, float py, float x, float y, float w, float h) {
    return (px >= x && px <= x + w && py >= y && py <= y + h);
}

// Verifica si se hizo clic dentro de un boton
static bool clicEnBoton(float mx, float my, const Boton& b) {
    return puntoEnRectangulo(mx, my, b.x, b.y, b.w, b.h);
}

// Escala la fuente integrada de Allegro y ajusta el tamano si el texto es muy ancho
static void dibujarTextoEscalado(ALLEGRO_FONT* font, ALLEGRO_COLOR color, float x, float y, float escala, int flags, const string& texto) {
    float anchoBase = static_cast<float>(al_get_text_width(font, texto.c_str()));
    float anchoMaximo = 760.0f;
    if (anchoBase * escala > anchoMaximo && anchoBase > 0.0f) {
        escala = anchoMaximo / anchoBase;
    }

    ALLEGRO_TRANSFORM trans, prev;
    al_copy_transform(&prev, al_get_current_transform());
    al_identity_transform(&trans);
    al_scale_transform(&trans, escala, escala);
    al_use_transform(&trans);
    al_draw_text(font, color, x / escala, y / escala, flags, texto.c_str());
    al_use_transform(&prev);
}

// Dibuja un boton con su relleno, borde y texto centrado ajustado al ancho
static void dibujarBoton(ALLEGRO_FONT* font, const Boton& b, ALLEGRO_COLOR colorBorde) {
    al_draw_filled_rectangle(b.x, b.y, b.x + b.w, b.y + b.h, b.colorFondo);
    al_draw_rectangle(b.x, b.y, b.x + b.w, b.y + b.h, colorBorde, 2.0f);

    float escala = 2.0f;
    float anchoTextoBase = static_cast<float>(al_get_text_width(font, b.texto.c_str()));
    float margenInterno = 12.0f;

    if (anchoTextoBase * escala > b.w - margenInterno) {
        escala = (b.w - margenInterno) / anchoTextoBase;
    }

    float altoTexto = 8.0f * escala;
    dibujarTextoEscalado(font, b.colorTexto, b.x + b.w / 2.0f, b.y + (b.h - altoTexto) / 2.0f, escala, ALLEGRO_ALIGN_CENTER, b.texto);
}

// Dibuja la cuadricula 3x3 de un tablero, resaltando una ficha si hay sugerencia
static void dibujarTablero(ALLEGRO_FONT* font, const Tablero& tablero, float xInicio, float yInicio, float tamCelda,
    ALLEGRO_COLOR cBorde, ALLEGRO_COLOR cHueco, ALLEGRO_COLOR cFicha,
    ALLEGRO_COLOR cFichaSug, ALLEGRO_COLOR cTexto, ALLEGRO_COLOR cOscuro,
    int fichaResaltada = -1) {
    float margen = 4.0f;
    float tamTotal = tamCelda * 3.0f + margen * 4.0f;

    al_draw_filled_rectangle(xInicio, yInicio, xInicio + tamTotal, yInicio + tamTotal, cBorde);
    al_draw_rectangle(xInicio, yInicio, xInicio + tamTotal, yInicio + tamTotal, cTexto, 2.0f);

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            int val = tablero.getValorEn(i, j);
            float cx = xInicio + margen + j * (tamCelda + margen);
            float cy = yInicio + margen + i * (tamCelda + margen);

            if (val == 0) {
                al_draw_filled_rectangle(cx, cy, cx + tamCelda, cy + tamCelda, cHueco);
            }
            else {
                ALLEGRO_COLOR colorActual = (val == fichaResaltada) ? cFichaSug : cFicha;
                ALLEGRO_COLOR colorNumero = (val == fichaResaltada) ? cOscuro : cTexto;

                al_draw_filled_rectangle(cx, cy, cx + tamCelda, cy + tamCelda, colorActual);
                al_draw_rectangle(cx, cy, cx + tamCelda, cy + tamCelda, cTexto, 1.5f);

                float escala = (tamCelda >= 90.0f) ? 4.0f : 3.0f;
                float altoTexto = 8.0f * escala;
                dibujarTextoEscalado(font, colorNumero, cx + tamCelda / 2.0f, cy + (tamCelda - altoTexto) / 2.0f,
                    escala, ALLEGRO_ALIGN_CENTER, to_string(val));
            }
        }
    }
}

// Clase interfaz grafica: Controla la ventana, eventos y flujo del juego

class InterfazGrafica {
private:
    ALLEGRO_DISPLAY* display = nullptr;
    ALLEGRO_EVENT_QUEUE* colaEventos = nullptr;
    ALLEGRO_FONT* fuente = nullptr;

    ALLEGRO_COLOR cFondo{ 0.0f, 0.0f, 0.0f, 1.0f };
    ALLEGRO_COLOR cAviso{ 0.0f, 0.0f, 0.0f, 1.0f };
    ALLEGRO_COLOR cBorde{ 0.0f, 0.0f, 0.0f, 1.0f };
    ALLEGRO_COLOR cBoton{ 0.0f, 0.0f, 0.0f, 1.0f };
    ALLEGRO_COLOR cBotonHover{ 0.0f, 0.0f, 0.0f, 1.0f };
    ALLEGRO_COLOR cBotonOff{ 0.0f, 0.0f, 0.0f, 1.0f };
    ALLEGRO_COLOR cError{ 0.0f, 0.0f, 0.0f, 1.0f };
    ALLEGRO_COLOR cExito{ 0.0f, 0.0f, 0.0f, 1.0f };
    ALLEGRO_COLOR cFicha{ 0.0f, 0.0f, 0.0f, 1.0f };
    ALLEGRO_COLOR cFichaSug{ 0.0f, 0.0f, 0.0f, 1.0f };
    ALLEGRO_COLOR cHueco{ 0.0f, 0.0f, 0.0f, 1.0f };
    ALLEGRO_COLOR cOscuro{ 0.0f, 0.0f, 0.0f, 1.0f };
    ALLEGRO_COLOR cSeleccion{ 0.0f, 0.0f, 0.0f, 1.0f };
    ALLEGRO_COLOR cTenue{ 0.0f, 0.0f, 0.0f, 1.0f };
    ALLEGRO_COLOR cTexto{ 0.0f, 0.0f, 0.0f, 1.0f };

    GestorArchivos gestor;
    Pantalla pantallaActual = MENU_PRINCIPAL;
    bool ejecutando = true;
    bool necesitaRedibujar = true;

    Tablero tableroActual;
    Tablero tableroMeta;
    string aliasJugador = "Jugador1";
    int movimientos = 0;
    int indiceRanuraActual = 0;
    int modoSeleccionado = 1;
    int fichaSugerida = -1;
    string mensajeEstado = "";

    int matrizEditInicial[3][3] = {};
    int matrizEditMeta[3][3] = {};
    int siguienteNumInicial = 1;
    int siguienteNumMeta = 1;

    vector<Tablero> caminoSolucion;
    size_t pasoActualSolucion = 0;

    // Define los colores RGB que se usaran en toda la interfaz
    void inicializarPaleta() {
        cFondo = al_map_rgb(24, 34, 45);
        cAviso = al_map_rgb(241, 196, 15);
        cBorde = al_map_rgb(44, 62, 80);
        cBoton = al_map_rgb(41, 128, 185);
        cBotonHover = al_map_rgb(52, 152, 219);
        cBotonOff = al_map_rgb(85, 98, 112);
        cError = al_map_rgb(192, 57, 43);
        cExito = al_map_rgb(39, 174, 96);
        cFicha = al_map_rgb(52, 152, 219);
        cFichaSug = al_map_rgb(241, 196, 15);
        cHueco = al_map_rgb(30, 42, 54);
        cOscuro = al_map_rgb(20, 20, 20);
        cSeleccion = al_map_rgb(39, 174, 96);
        cTenue = al_map_rgb(189, 195, 199);
        cTexto = al_map_rgb(255, 255, 255);
    }

    // Limpia las matrices de configuracion del modo inteligente poniendolas en 0
    void reiniciarMatricesEditor() {
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                matrizEditInicial[i][j] = 0;
                matrizEditMeta[i][j] = 0;
            }
        }
        siguienteNumInicial = 1;
        siguienteNumMeta = 1;
    }

    // Revisa que una matriz tenga los numeros del 0 al 8 completos y sin repetir
    bool validarMatrizCompleta(const int m[3][3]) const {
        bool vistos[9] = { false };
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                int v = m[i][j];
                if (v < 0 || v > 8 || vistos[v]) return false;
                vistos[v] = true;
            }
        }
        return true;
    }

    // Guarda el estado actual de la partida en la ranura activa del archivo binario
    void guardarProgresoActual() {
        RegistroPartida reg;
        reg.activa = true;
        snprintf(reg.alias, sizeof(reg.alias), "%s", aliasJugador.c_str());
        reg.tipoModo = modoSeleccionado;
        reg.movimientos = movimientos;
        tableroActual.getMatriz(reg.matrizActual);
        tableroMeta.getMatriz(reg.matrizMeta);
        gestor.guardarPartidaEnRanura(indiceRanuraActual, reg);
    }

    // Ejecuta el algoritmo A* para resolver el tablero y prepara los pasos en pantalla
    void ejecutarSolucionInteligente() {
        mensajeEstado = "";
        caminoSolucion.clear();
        pasoActualSolucion = 0;

        if (!tableroActual.esResolubleHacia(tableroMeta)) {
            mensajeEstado = "NO EXISTE SOLUCION POSIBLE (paridad de inversiones distinta).";
            gestor.eliminarRanura(indiceRanuraActual);
            pantallaActual = JUEGO_INTELIGENTE;
            return;
        }

        int primeraFicha = -1;
        if (SolucionadorAStar::resolver(tableroActual, tableroMeta, caminoSolucion, primeraFicha, -1)) {
            mensajeEstado = "Solucion optima encontrada en " + to_string(caminoSolucion.size() - 1) + " pasos.";
            gestor.eliminarRanura(indiceRanuraActual);
        }
        else {
            mensajeEstado = "No se pudo encontrar una ruta de solucion.";
        }
        pantallaActual = JUEGO_INTELIGENTE;
    }

    // Dibuja en pantalla los botones, textos y tableros segun la pantalla actual
    void dibujar() {
        al_clear_to_color(cFondo);

        if (pantallaActual == MENU_PRINCIPAL) {
            dibujarTextoEscalado(fuente, cTexto, 400, 80, 4.0f, ALLEGRO_ALIGN_CENTER, "8 - P U Z Z L E");

            dibujarBoton(fuente, { 250, 200, 300, 50, "Jugar", cExito, cTexto }, cTenue);
            dibujarBoton(fuente, { 250, 270, 300, 50, "Mejores Puntajes", cBoton, cTexto }, cTenue);
            dibujarBoton(fuente, { 250, 340, 300, 50, "Salir", cError, cTexto }, cTenue);
        }
        else if (pantallaActual == SUBMENU_JUGAR) {
            dibujarTextoEscalado(fuente, cTexto, 400, 90, 3.0f, ALLEGRO_ALIGN_CENTER, "SUBMENU DE PARTIDAS");

            dibujarBoton(fuente, { 220, 210, 360, 55, "Cargar partida guardada", cBoton, cTexto }, cTenue);
            dibujarBoton(fuente, { 220, 290, 360, 55, "Generar nueva partida", cExito, cTexto }, cTenue);
            dibujarBoton(fuente, { 220, 370, 360, 55, "Volver al menu", cBotonOff, cTexto }, cTenue);

            if (!mensajeEstado.empty()) {
                dibujarTextoEscalado(fuente, cAviso, 400, 470, 1.6f, ALLEGRO_ALIGN_CENTER, mensajeEstado);
            }
        }
        else if (pantallaActual == CARGAR_PARTIDA || pantallaActual == BORRAR_RANURA) {
            string titulo = (pantallaActual == CARGAR_PARTIDA)
                ? "SELECCIONE RANURA A CARGAR"
                : "RANURAS LLENAS: ELIMINE UNA";
            dibujarTextoEscalado(fuente, cTexto, 400, 70, 2.5f, ALLEGRO_ALIGN_CENTER, titulo);

            for (int i = 0; i < 3; i++) {
                RegistroPartida reg = gestor.obtenerRanura(i);
                string etiqueta;
                ALLEGRO_COLOR col = cBotonOff;

                if (reg.activa) {
                    string modoStr = (reg.tipoModo == 1) ? "Manual" : "Inteligente";
                    etiqueta = "Ranura " + to_string(i + 1) + ": " + string(reg.alias) + " (" + modoStr + " | Mov: " + to_string(reg.movimientos) + ")";
                    col = (pantallaActual == CARGAR_PARTIDA) ? cBoton : cError;
                }
                else {
                    etiqueta = "Ranura " + to_string(i + 1) + ": <ESPACIO DISPONIBLE>";
                }
                dibujarBoton(fuente, { 120, 160.0f + i * 85.0f, 560, 60, etiqueta, col, cTexto }, cTenue);
            }

            dibujarBoton(fuente, { 275, 450, 250, 50, "Cancelar", cBotonOff, cTexto }, cTenue);
            if (!mensajeEstado.empty()) {
                dibujarTextoEscalado(fuente, cAviso, 400, 525, 1.6f, ALLEGRO_ALIGN_CENTER, mensajeEstado);
            }
        }
        else if (pantallaActual == NUEVA_PARTIDA_CONFIG) {
            dibujarTextoEscalado(fuente, cTexto, 400, 70, 2.8f, ALLEGRO_ALIGN_CENTER, "CONFIGURAR NUEVA PARTIDA");

            dibujarTextoEscalado(fuente, cTenue, 400, 145, 1.8f, ALLEGRO_ALIGN_CENTER, "Escribe tu alias con el teclado:");
            al_draw_filled_rectangle(220, 175, 580, 225, cBorde);
            al_draw_rectangle(220, 175, 580, 225, cTexto, 2.0f);
            dibujarTextoEscalado(fuente, cAviso, 400, 190, 2.2f, ALLEGRO_ALIGN_CENTER, aliasJugador + "_");

            dibujarTextoEscalado(fuente, cTenue, 400, 260, 1.8f, ALLEGRO_ALIGN_CENTER, "Selecciona el modo de juego:");
            ALLEGRO_COLOR colM1 = (modoSeleccionado == 1) ? cSeleccion : cBotonOff;
            ALLEGRO_COLOR colM2 = (modoSeleccionado == 2) ? cSeleccion : cBotonOff;
            dibujarBoton(fuente, { 160, 295, 220, 55, "Modo Manual", colM1, cTexto }, cTenue);
            dibujarBoton(fuente, { 420, 295, 220, 55, "Inteligente A*", colM2, cTexto }, cTenue);

            dibujarBoton(fuente, { 180, 410, 200, 55, "Iniciar", cBoton, cTexto }, cTenue);
            dibujarBoton(fuente, { 420, 410, 200, 55, "Volver", cBotonOff, cTexto }, cTenue);
        }
        else if (pantallaActual == JUEGO_MANUAL) {
            dibujarTextoEscalado(fuente, cTexto, 40, 25, 2.2f, ALLEGRO_ALIGN_LEFT,
                "MODO MANUAL | Jugador: " + aliasJugador + " | Movimientos: " + to_string(movimientos));

            dibujarTablero(fuente, tableroActual, 50, 100, 114, cBorde, cHueco, cFicha, cFichaSug, cTexto, cOscuro, fichaSugerida);

            dibujarTextoEscalado(fuente, cTenue, 595, 80, 1.6f, ALLEGRO_ALIGN_CENTER, "Tablero Meta:");
            dibujarTablero(fuente, tableroMeta, 515, 105, 50, cBorde, cHueco, cFicha, cFichaSug, cTexto, cOscuro, -1);

            dibujarBoton(fuente, { 470, 290, 250, 48, "Sugerir (A*)", cBoton, cTexto }, cTenue);
            dibujarBoton(fuente, { 470, 352, 250, 48, "Nuevo Tablero", cBotonOff, cTexto }, cTenue);
            dibujarBoton(fuente, { 470, 414, 250, 48, "Guardar y Salir", cExito, cTexto }, cTenue);

            if (tableroActual.esIgualA(tableroMeta)) {
                al_draw_filled_rectangle(50, 485, 750, 565, cExito);
                dibujarTextoEscalado(fuente, cTexto, 400, 505, 2.0f, ALLEGRO_ALIGN_CENTER,
                    "FELICIDADES " + aliasJugador + ", GANASTE EN " + to_string(movimientos) + " MOVIMIENTOS!");
                dibujarTextoEscalado(fuente, cTexto, 400, 535, 1.5f, ALLEGRO_ALIGN_CENTER,
                    "Presiona 'Guardar y Salir' para volver al menu.");
            }
            else if (!mensajeEstado.empty()) {
                dibujarTextoEscalado(fuente, cAviso, 400, 510, 1.8f, ALLEGRO_ALIGN_CENTER, mensajeEstado);
            }
            else {
                dibujarTextoEscalado(fuente, cTenue, 400, 510, 1.6f, ALLEGRO_ALIGN_CENTER,
                    "Haz clic sobre una pieza adyacente al hueco para deslizarla.");
            }
        }
        else if (pantallaActual == CONFIG_INTELIGENTE) {
            dibujarTextoEscalado(fuente, cTexto, 400, 25, 2.3f, ALLEGRO_ALIGN_CENTER, "MODO INTELIGENTE: CONFIGURAR TABLEROS");
            dibujarTextoEscalado(fuente, cTenue, 400, 48, 1.5f, ALLEGRO_ALIGN_CENTER, "Haz clic en una celda para poner el siguiente");
            dibujarTextoEscalado(fuente, cTenue, 400, 64, 1.5f, ALLEGRO_ALIGN_CENTER, "numero (1 al 8). La celda sin numero es el hueco.");

            Tablero tempIni, tempMeta;
            tempIni.setMatriz(matrizEditInicial);
            tempMeta.setMatriz(matrizEditMeta);

            dibujarTextoEscalado(fuente, cTexto, 220, 95, 1.8f, ALLEGRO_ALIGN_CENTER, "TABLERO INICIAL");
            dibujarTablero(fuente, tempIni, 85, 125, 85, cBorde, cHueco, cFicha, cFichaSug, cTexto, cOscuro, -1);
            dibujarBoton(fuente, { 120, 410, 200, 40, "Limpiar Inicial", cBotonOff, cTexto }, cTenue);

            dibujarTextoEscalado(fuente, cTexto, 580, 95, 1.8f, ALLEGRO_ALIGN_CENTER, "TABLERO META");
            dibujarTablero(fuente, tempMeta, 445, 125, 85, cBorde, cHueco, cFicha, cFichaSug, cTexto, cOscuro, -1);
            dibujarBoton(fuente, { 480, 410, 200, 40, "Limpiar Meta", cBotonOff, cTexto }, cTenue);

            dibujarBoton(fuente, { 180, 485, 210, 50, "Resolver con A*", cExito, cTexto }, cTenue);
            dibujarBoton(fuente, { 420, 485, 200, 50, "Cancelar", cError, cTexto }, cTenue);

            if (!mensajeEstado.empty()) {
                dibujarTextoEscalado(fuente, cError, 400, 555, 1.6f, ALLEGRO_ALIGN_CENTER, mensajeEstado);
            }
        }
        else if (pantallaActual == JUEGO_INTELIGENTE) {
            dibujarTextoEscalado(fuente, cTexto, 400, 25, 2.3f, ALLEGRO_ALIGN_CENTER, "MODO INTELIGENTE (ALGORITMO A* + MANHATTAN)");
            dibujarTextoEscalado(fuente, cAviso, 400, 65, 1.7f, ALLEGRO_ALIGN_CENTER, mensajeEstado);

            if (!caminoSolucion.empty()) {
                Tablero& estadoPaso = caminoSolucion[pasoActualSolucion];
                int hVal = estadoPaso.calcularManhattan(tableroMeta);

                string infoPaso = "Paso " + to_string(pasoActualSolucion) + " de " + to_string(caminoSolucion.size() - 1)
                    + "  |  Heuristica h(n) = " + to_string(hVal);
                dibujarTextoEscalado(fuente, cTexto, 240, 105, 1.7f, ALLEGRO_ALIGN_CENTER, infoPaso);
                dibujarTablero(fuente, estadoPaso, 85, 135, 100, cBorde, cHueco, cFicha, cFichaSug, cTexto, cOscuro, -1);

                dibujarTextoEscalado(fuente, cTenue, 595, 105, 1.7f, ALLEGRO_ALIGN_CENTER, "Estado Meta:");
                dibujarTablero(fuente, tableroMeta, 485, 135, 70, cBorde, cHueco, cFicha, cFichaSug, cTexto, cOscuro, -1);

                dibujarBoton(fuente, { 465, 385, 120, 45, "< Anterior", cBoton, cTexto }, cTenue);
                dibujarBoton(fuente, { 605, 385, 120, 45, "Siguiente >", cBoton, cTexto }, cTenue);
            }
            else {
                dibujarTablero(fuente, tableroActual, 110, 140, 85, cBorde, cHueco, cFicha, cFichaSug, cTexto, cOscuro, -1);
                dibujarTablero(fuente, tableroMeta, 430, 140, 85, cBorde, cHueco, cFicha, cFichaSug, cTexto, cOscuro, -1);
            }

            dibujarBoton(fuente, { 275, 500, 250, 50, "Volver al Menu", cBotonOff, cTexto }, cTenue);
        }
        else if (pantallaActual == PUNTAJES) {
            dibujarTextoEscalado(fuente, cTexto, 400, 70, 3.0f, ALLEGRO_ALIGN_CENTER, "MEJORES PUNTAJES");

            for (int i = 0; i < 5; i++) {
                RegistroPuntaje rp = gestor.obtenerPuntaje(i);
                string fila;
                if (rp.activo) {
                    fila = to_string(i + 1) + ". " + string(rp.alias) + "  -  " + to_string(rp.puntos) + " pts (" + to_string(rp.movimientos) + " movs)";
                }
                else {
                    fila = to_string(i + 1) + ". <SIN REGISTRO>";
                }
                al_draw_filled_rectangle(150, 150.0f + i * 55.0f, 650, 195.0f + i * 55.0f, cBorde);
                dibujarTextoEscalado(fuente, rp.activo ? cAviso : cTenue, 400, 165.0f + i * 55.0f, 1.8f, ALLEGRO_ALIGN_CENTER, fila);
            }

            dibujarBoton(fuente, { 275, 460, 250, 55, "Volver", cBoton, cTexto }, cTenue);
        }

        al_flip_display();
        necesitaRedibujar = false;
    }

    // Procesa los clics del raton dependiendo de la pantalla activa
    void manejarClicRaton(float mx, float my) {
        mensajeEstado = "";

        if (pantallaActual == MENU_PRINCIPAL) {
            if (clicEnBoton(mx, my, { 250, 200, 300, 50 })) {
                pantallaActual = SUBMENU_JUGAR;
            }
            else if (clicEnBoton(mx, my, { 250, 270, 300, 50 })) {
                pantallaActual = PUNTAJES;
            }
            else if (clicEnBoton(mx, my, { 250, 340, 300, 50 })) {
                ejecutando = false;
            }
        }
        else if (pantallaActual == SUBMENU_JUGAR) {
            if (clicEnBoton(mx, my, { 220, 210, 360, 55 })) {
                pantallaActual = CARGAR_PARTIDA;
            }
            else if (clicEnBoton(mx, my, { 220, 290, 360, 55 })) {
                int libre = gestor.buscarRanuraLibre();
                if (libre == -1) {
                    pantallaActual = BORRAR_RANURA;
                }
                else {
                    indiceRanuraActual = libre;
                    pantallaActual = NUEVA_PARTIDA_CONFIG;
                }
            }
            else if (clicEnBoton(mx, my, { 220, 370, 360, 55 })) {
                pantallaActual = MENU_PRINCIPAL;
            }
        }
        else if (pantallaActual == CARGAR_PARTIDA || pantallaActual == BORRAR_RANURA) {
            for (int i = 0; i < 3; i++) {
                if (clicEnBoton(mx, my, { 120, 160.0f + i * 85.0f, 560, 60 })) {
                    RegistroPartida reg = gestor.obtenerRanura(i);
                    if (pantallaActual == CARGAR_PARTIDA) {
                        if (!reg.activa) {
                            mensajeEstado = "Esa ranura esta vacia.";
                        }
                        else {
                            indiceRanuraActual = i;
                            aliasJugador = reg.alias;
                            movimientos = reg.movimientos;
                            modoSeleccionado = reg.tipoModo;
                            tableroActual.setMatriz(reg.matrizActual);
                            tableroMeta.setMatriz(reg.matrizMeta);
                            fichaSugerida = -1;

                            if (reg.tipoModo == 1) {
                                pantallaActual = JUEGO_MANUAL;
                            }
                            else {
                                ejecutarSolucionInteligente();
                            }
                        }
                    }
                    else {
                        gestor.eliminarRanura(i);
                        indiceRanuraActual = i;
                        pantallaActual = NUEVA_PARTIDA_CONFIG;
                    }
                    break;
                }
            }
            if (clicEnBoton(mx, my, { 275, 450, 250, 50 })) {
                pantallaActual = SUBMENU_JUGAR;
            }
        }
        else if (pantallaActual == NUEVA_PARTIDA_CONFIG) {
            if (clicEnBoton(mx, my, { 160, 295, 220, 55 })) {
                modoSeleccionado = 1;
            }
            else if (clicEnBoton(mx, my, { 420, 295, 220, 55 })) {
                modoSeleccionado = 2;
            }
            else if (clicEnBoton(mx, my, { 180, 410, 200, 55 })) {
                if (aliasJugador.empty()) aliasJugador = "Jugador";
                movimientos = 0;
                fichaSugerida = -1;
                tableroMeta = Tablero();

                if (modoSeleccionado == 1) {
                    tableroActual.generarAleatorioResoluble(tableroMeta);
                    guardarProgresoActual();
                    pantallaActual = JUEGO_MANUAL;
                }
                else {
                    reiniciarMatricesEditor();
                    pantallaActual = CONFIG_INTELIGENTE;
                }
            }
            else if (clicEnBoton(mx, my, { 420, 410, 200, 55 })) {
                pantallaActual = SUBMENU_JUGAR;
            }
        }
        else if (pantallaActual == JUEGO_MANUAL) {
            float x0 = 50.0f, y0 = 100.0f, tam = 114.0f, margen = 4.0f;
            if (!tableroActual.esIgualA(tableroMeta)) {
                int candF = -1;
                int candC = -1;
                for (int i = 0; i < 3; i++) {
                    for (int j = 0; j < 3; j++) {
                        float cx = x0 + margen + j * (tam + margen);
                        float cy = y0 + margen + i * (tam + margen);
                        if (puntoEnRectangulo(mx, my, cx, cy, tam, tam)) {
                            candF = i;
                            candC = j;
                        }
                    }
                }

                if (candF != -1 && candC != -1) {
                    int ficha = tableroActual.getValorEn(candF, candC);
                    if (ficha != 0 && tableroActual.moverFicha(ficha)) {
                        movimientos++;
                        fichaSugerida = -1;
                        guardarProgresoActual();
                        if (tableroActual.esIgualA(tableroMeta)) {
                            gestor.registrarPuntaje(aliasJugador, movimientos);
                            gestor.eliminarRanura(indiceRanuraActual);
                        }
                    }
                    else if (ficha != 0) {
                        mensajeEstado = "Movimiento no permitido: la pieza no es adyacente al espacio vacio.";
                    }
                }
            }

            if (clicEnBoton(mx, my, { 470, 290, 250, 48 })) {
                vector<Tablero> ruta;
                int sug = -1;
                if (SolucionadorAStar::resolver(tableroActual, tableroMeta, ruta, sug, -1)) {
                    fichaSugerida = sug;
                    mensajeEstado = "Sugerencia A*: Mueve la pieza marcada en amarillo (" + to_string(sug) + ").";
                }
                else {
                    mensajeEstado = "No se pudo calcular sugerencia.";
                }
            }
            else if (clicEnBoton(mx, my, { 470, 352, 250, 48 })) {
                tableroActual.generarAleatorioResoluble(tableroMeta);
                movimientos = 0;
                fichaSugerida = -1;
                guardarProgresoActual();
                mensajeEstado = "Nuevo tablero resoluble generado.";
            }
            else if (clicEnBoton(mx, my, { 470, 414, 250, 48 })) {
                if (!tableroActual.esIgualA(tableroMeta)) {
                    guardarProgresoActual();
                }
                pantallaActual = MENU_PRINCIPAL;
            }
        }
        else if (pantallaActual == CONFIG_INTELIGENTE) {
            for (int i = 0; i < 3; i++) {
                for (int j = 0; j < 3; j++) {
                    float cx = 85.0f + 4.0f + j * 89.0f;
                    float cy = 125.0f + 4.0f + i * 89.0f;
                    if (puntoEnRectangulo(mx, my, cx, cy, 85.0f, 85.0f)) {
                        if (matrizEditInicial[i][j] == 0 && siguienteNumInicial <= 8) {
                            matrizEditInicial[i][j] = siguienteNumInicial++;
                        }
                    }
                }
            }
            for (int i = 0; i < 3; i++) {
                for (int j = 0; j < 3; j++) {
                    float cx = 445.0f + 4.0f + j * 89.0f;
                    float cy = 125.0f + 4.0f + i * 89.0f;
                    if (puntoEnRectangulo(mx, my, cx, cy, 85.0f, 85.0f)) {
                        if (matrizEditMeta[i][j] == 0 && siguienteNumMeta <= 8) {
                            matrizEditMeta[i][j] = siguienteNumMeta++;
                        }
                    }
                }
            }

            if (clicEnBoton(mx, my, { 120, 410, 200, 40 })) {
                for (int i = 0; i < 3; i++)
                    for (int j = 0; j < 3; j++) matrizEditInicial[i][j] = 0;
                siguienteNumInicial = 1;
            }
            else if (clicEnBoton(mx, my, { 480, 410, 200, 40 })) {
                for (int i = 0; i < 3; i++)
                    for (int j = 0; j < 3; j++) matrizEditMeta[i][j] = 0;
                siguienteNumMeta = 1;
            }
            else if (clicEnBoton(mx, my, { 180, 485, 210, 50 })) {
                if (!validarMatrizCompleta(matrizEditInicial) || !validarMatrizCompleta(matrizEditMeta)) {
                    mensajeEstado = "Error: Debes colocar los numeros del 1 al 8 en ambos tableros.";
                }
                else {
                    tableroActual.setMatriz(matrizEditInicial);
                    tableroMeta.setMatriz(matrizEditMeta);
                    guardarProgresoActual();
                    ejecutarSolucionInteligente();
                }
            }
            else if (clicEnBoton(mx, my, { 420, 485, 200, 50 })) {
                pantallaActual = SUBMENU_JUGAR;
            }
        }
        else if (pantallaActual == JUEGO_INTELIGENTE) {
            if (!caminoSolucion.empty()) {
                if (clicEnBoton(mx, my, { 465, 385, 120, 45 })) {
                    if (pasoActualSolucion > 0) pasoActualSolucion--;
                }
                else if (clicEnBoton(mx, my, { 605, 385, 120, 45 })) {
                    if (pasoActualSolucion + 1 < caminoSolucion.size()) pasoActualSolucion++;
                }
            }
            if (clicEnBoton(mx, my, { 275, 500, 250, 50 })) {
                pantallaActual = MENU_PRINCIPAL;
            }
        }
        else if (pantallaActual == PUNTAJES) {
            if (clicEnBoton(mx, my, { 275, 460, 250, 55 })) {
                pantallaActual = MENU_PRINCIPAL;
            }
        }

        necesitaRedibujar = true;
    }

    // Procesa las teclas presionadas para escribir el alias o cambiar de paso con flechas
    void manejarTeclado(const ALLEGRO_EVENT& ev) {
        if (pantallaActual == NUEVA_PARTIDA_CONFIG) {
            if (ev.keyboard.keycode == ALLEGRO_KEY_BACKSPACE) {
                if (!aliasJugador.empty()) {
                    aliasJugador.pop_back();
                    necesitaRedibujar = true;
                }
            }
            else if (ev.keyboard.unichar >= 32 && ev.keyboard.unichar <= 126) {
                if (aliasJugador.size() < 20) {
                    aliasJugador.push_back(static_cast<char>(ev.keyboard.unichar));
                    necesitaRedibujar = true;
                }
            }
        }
        else if (pantallaActual == JUEGO_INTELIGENTE && !caminoSolucion.empty()) {
            if (ev.keyboard.keycode == ALLEGRO_KEY_LEFT && pasoActualSolucion > 0) {
                pasoActualSolucion--;
                necesitaRedibujar = true;
            }
            else if (ev.keyboard.keycode == ALLEGRO_KEY_RIGHT && pasoActualSolucion + 1 < caminoSolucion.size()) {
                pasoActualSolucion++;
                necesitaRedibujar = true;
            }
        }
    }

public:
    // Inicializa Allegro 5, los complementos, la ventana, el raton, el teclado y los eventos
    bool inicializar() {
        if (!al_init()) return false;
        if (!al_init_primitives_addon()) return false;
        al_init_font_addon();

        if (!al_install_mouse()) return false;
        if (!al_install_keyboard()) return false;

        display = al_create_display(ANCHO_PANTALLA, ALTO_PANTALLA);
        if (!display) return false;
        al_set_window_title(display, "8-Puzzle - Allegro 5");

        fuente = al_create_builtin_font();
        if (!fuente) return false;

        colaEventos = al_create_event_queue();
        if (!colaEventos) return false;

        inicializarPaleta();

        al_register_event_source(colaEventos, al_get_display_event_source(display));
        al_register_event_source(colaEventos, al_get_mouse_event_source());
        al_register_event_source(colaEventos, al_get_keyboard_event_source());

        return true;
    }

    // Bucle principal del programa que espera eventos y actualiza la pantalla
    void ejecutar() {
        while (ejecutando) {
            if (necesitaRedibujar && al_is_event_queue_empty(colaEventos)) {
                dibujar();
            }

            ALLEGRO_EVENT ev = {};
            al_wait_for_event(colaEventos, &ev);

            if (ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE) {
                ejecutando = false;
            }
            else if (ev.type == ALLEGRO_EVENT_DISPLAY_EXPOSE) {
                necesitaRedibujar = true;
            }
            else if (ev.type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN && ev.mouse.button == 1) {
                manejarClicRaton(static_cast<float>(ev.mouse.x), static_cast<float>(ev.mouse.y));
            }
            else if (ev.type == ALLEGRO_EVENT_KEY_CHAR) {
                manejarTeclado(ev);
            }
        }
    }

    // Libera la memoria de la fuente, la cola de eventos y la ventana al cerrar
    void liberar() {
        if (fuente) al_destroy_font(fuente);
        if (colaEventos) al_destroy_event_queue(colaEventos);
        if (display) al_destroy_display(display);
    }
};


int main() {
    srand(static_cast<unsigned int>(time(nullptr)));

    InterfazGrafica app;
    if (!app.inicializar()) {
        cerr << "Error al inicializar Allegro 5." << endl;
        return -1;
    }

    app.ejecutar();
    app.liberar();
    return 0;
}