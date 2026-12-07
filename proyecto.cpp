#include <iostream>
using namespace std;
#include <fstream>
#include <vector>
#include <queue>
#include <set>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <cstring>
#include <limits>

// ============================================================================
// CLASE TABLERO: Representa un estado 3x3 del 8-Puzzle y sus operaciones
// ============================================================================
class Tablero {
private:
    int matriz[3][3];
    int filaCero;
    int colCero;

    // Método auxiliar para localizar dónde quedó el espacio vacío (0)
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

    // Cuenta las inversiones en un arreglo linealizado (ignorando el 0)
    int contarInversiones(const int datos[3][3]) const {
        int lista[9];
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
    // Constructor por defecto: inicializa en estado meta estándar (1..8, 0)
    Tablero() {
        int num = 1;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (i == 2 && j == 2) {
                    this->matriz[i][j] = 0;
                } else {
                    this->matriz[i][j] = num++;
                }
            }
        }
        this->filaCero = 2;
        this->colCero = 2;
    }

    // Establece una matriz específica en el tablero
    void setMatriz(const int nuevaMatriz[3][3]) {
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                this->matriz[i][j] = nuevaMatriz[i][j];
            }
        }
        this->actualizarPosicionCero();
    }

    // Copia la matriz actual hacia un arreglo externo
    void getMatriz(int destino[3][3]) const {
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                destino[i][j] = this->matriz[i][j];
            }
        }
    }

    // Genera un tablero aleatorio garantizando que sea resoluble hacia la meta
    void generarAleatorioResoluble(const Tablero& meta) {
        int numeros[9] = {0, 1, 2, 3, 4, 5, 6, 7, 8};
        do {
            // Mezcla Fisher-Yates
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

    // Verifica si este tablero puede alcanzar el tablero meta (misma paridad de inversiones)
    bool esResolubleHacia(const Tablero& meta) const {
        int invInicio = this->contarInversiones(this->matriz);
        int invMeta = this->contarInversiones(meta.matriz);
        return (invInicio % 2) == (invMeta % 2);
    }

    // Desliza la ficha indicada (1-8) hacia el espacio vacío si es adyacente
    bool moverFicha(int ficha) {
        if (ficha < 1 || ficha > 8) return false;

        int filaFicha = -1, colFicha = -1;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (this->matriz[i][j] == ficha) {
                    filaFicha = i;
                    colFicha = j;
                }
            }
        }

        // Verificar adyacencia ortogonal (Distancia Manhattan == 1 respecto al 0)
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

    // Calcula la heurística h(n) mediante Distancia de Manhattan respecto a un estado meta
    int calcularManhattan(const Tablero& meta) const {
        int distanciaTotal = 0;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                int valor = this->matriz[i][j];
                if (valor != 0) {
                    // Buscar posición objetivo en la matriz meta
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

    // Compara si dos tableros son idénticos
    bool esIgualA(const Tablero& otro) const {
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (this->matriz[i][j] != otro.matriz[i][j]) return false;
            }
        }
        return true;
    }

    // Genera una firma numérica única de 9 dígitos para evitar estados repetidos en A*
    long long obtenerFirma() const {
        long long firma = 0;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                firma = firma * 10 + this->matriz[i][j];
            }
        }
        return firma;
    }

    // Muestra el tablero formateado en consola
    void imprimir() const {
        cout << "\n  +---+---+---+\n";
        for (int i = 0; i < 3; i++) {
            cout << "  |";
            for (int j = 0; j < 3; j++) {
                if (this->matriz[i][j] == 0) {
                    cout << "   |";
                } else {
                    cout << " " << this->matriz[i][j] << " |";
                }
            }
            cout << "\n  +---+---+---+\n";
        }
    }

    int getFilaCero() const { return this->filaCero; }
    int getColCero() const { return this->colCero; }
    int getValorEn(int f, int c) const { return this->matriz[f][c]; }
};

// ============================================================================
// ESTRUCTURAS Y CLASE PARA EL ALGORITMO A* (A-Star)
// ============================================================================
struct NodoAStar {
    Tablero estado;
    int g;                  // Costo real (profundidad / movimientos realizados)
    int h;                  // Heurística (Distancia Manhattan)
    int f;                  // f(n) = g(n) + h(n)
    int fichaMovida;        // Ficha que se deslizó para llegar a este nodo
    int primerMovimiento;   // Raíz del árbol (qué ficha mover desde el inicio)
    vector<Tablero> camino; // Traza de tableros desde el inicio hasta este nodo

    // Operador para que priority_queue ordene de menor a mayor f(n)
    bool operator>(const NodoAStar& otro) const {
        if (this->f == otro.f) {
            return this->h > otro.h; // Desempate por menor heurística
        }
        return this->f > otro.f;
    }
};

class SolucionadorAStar {
public:
    // Ejecuta A*. Si limiteProfundidad > 0, acota el árbol (ideal para sugerencias rápidas)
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

        // Para búsqueda acotada (sugerencia), guardamos el mejor nodo alcanzado
        NodoAStar mejorNodoAcotado = raiz;

        int dFila[4] = {-1, 1, 0, 0};
        int dCol[4] = {0, 0, -1, 1};

        while (!abiertos.empty()) {
            NodoAStar actual = abiertos.top();
            abiertos.pop();

            // Actualizar mejor nodo cercano en caso de usar límite de altura
            if (actual.h < mejorNodoAcotado.h && actual.g > 0) {
                mejorNodoAcotado = actual;
            }

            // Si llegamos a la meta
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

            // Control de altura del árbol si está activado
            if (limiteProfundidad != -1 && actual.g >= limiteProfundidad) {
                continue;
            }

            int f0 = actual.estado.getFilaCero();
            int c0 = actual.estado.getColCero();

            // Expandir sucesores (4 direcciones posibles)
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

        // Si hubo límite de profundidad y no se llegó a la meta exacta, devolver la mejor raíz
        if (limiteProfundidad != -1 && mejorNodoAcotado.primerMovimiento != -1) {
            fichaSugerida = mejorNodoAcotado.primerMovimiento;
            caminoSolucion = mejorNodoAcotado.camino;
            return true;
        }

        return false;
    }
};

// ============================================================================
// PERSISTENCIA EN ARCHIVO BINARIO (.bin) PARA MÁXIMO 3 PARTIDAS GUARDADAS
// ============================================================================
struct RegistroPartida {
    bool activa;
    char alias[30];
    int tipoModo;       // 1 = Manual, 2 = Inteligente
    int movimientos;
    int matrizActual[3][3];
    int matrizMeta[3][3];
};

class GestorArchivos {
private:
    const char* nombreArchivo = "partidas.bin";
    RegistroPartida ranuras[3];

    void inicializarVacio() {
        for (int i = 0; i < 3; i++) {
            this->ranuras[i].activa = false;
            strcpy(this->ranuras[i].alias, "Vacia");
            this->ranuras[i].tipoModo = 1;
            this->ranuras[i].movimientos = 0;
        }
    }

public:
    GestorArchivos() {
        this->cargarDesdeArchivo();
    }

    void cargarDesdeArchivo() {
        ifstream archivo(this->nombreArchivo, ios::binary);
        if (!archivo.is_open()) {
            this->inicializarVacio();
            this->guardarEnArchivo();
            return;
        }
        archivo.read(reinterpret_cast<char*>(this->ranuras), sizeof(this->ranuras));
        archivo.close();
    }

    void guardarEnArchivo() {
        ofstream archivo(this->nombreArchivo, ios::binary | ios::trunc);
        if (archivo.is_open()) {
            archivo.write(reinterpret_cast<const char*>(this->ranuras), sizeof(this->ranuras));
            archivo.close();
        }
    }

    int buscarRanuraLibre() const {
        for (int i = 0; i < 3; i++) {
            if (!this->ranuras[i].activa) return i;
        }
        return -1; // Todas las ranuras ocupadas
    }

    void mostrarRanuras() const {
        cout << "\n=== RANURAS DE PARTIDAS GUARDADAS (MAX. 3) ===\n";
        for (int i = 0; i < 3; i++) {
            cout << "[" << (i + 1) << "] ";
            if (this->ranuras[i].activa) {
                cout << "Jugador: " << this->ranuras[i].alias
                     << " | Modo: " << (this->ranuras[i].tipoModo == 1 ? "Manual" : "Inteligente")
                     << " | Movimientos: " << this->ranuras[i].movimientos << "\n";
            } else {
                cout << "<ESPACIO DISPONIBLE>\n";
            }
        }
    }

    void eliminarRanura(int indice) {
        if (indice >= 0 && indice < 3) {
            this->ranuras[indice].activa = false;
            strcpy(this->ranuras[indice].alias, "Vacia");
            this->ranuras[indice].movimientos = 0;
            this->guardarEnArchivo();
        }
    }

    void guardarPartidaEnRanura(int indice, const RegistroPartida& datos) {
        if (indice >= 0 && indice < 3) {
            this->ranuras[indice] = datos;
            this->ranuras[indice].activa = true;
            this->guardarEnArchivo();
        }
    }

    RegistroPartida obtenerRanura(int indice) const {
        return this->ranuras[indice];
    }
};

// ============================================================================
// JERARQUÍA DE MODOS DE JUEGO (Abstracción, Herencia y Polimorfismo)
// ============================================================================
class ModoJuego {
protected:
    Tablero tableroActual;
    Tablero tableroMeta;
    string aliasJugador;
    int movimientos;
    int indiceRanura;
    GestorArchivos* gestor;

public:
    ModoJuego(GestorArchivos* gestor, int indiceRanura, string alias) {
        this->gestor = gestor;
        this->indiceRanura = indiceRanura;
        this->aliasJugador = alias;
        this->movimientos = 0;
    }

    virtual ~ModoJuego() {}

    // Método virtual puro para polimorfismo
    virtual void iniciar() = 0;

    void guardarProgreso(int tipoModo) {
        RegistroPartida reg;
        reg.activa = true;
        strncpy(reg.alias, this->aliasJugador.c_str(), 29);
        reg.alias[29] = '\0';
        reg.tipoModo = tipoModo;
        reg.movimientos = this->movimientos;
        this->tableroActual.getMatriz(reg.matrizActual);
        this->tableroMeta.getMatriz(reg.matrizMeta);
        this->gestor->guardarPartidaEnRanura(this->indiceRanura, reg);
    }
};

// ----------------------------------------------------------------------------
// MODO MANUAL
// ----------------------------------------------------------------------------
class ModoManual : public ModoJuego {
public:
    // Constructor para partida nueva
    ModoManual(GestorArchivos* gestor, int indiceRanura, string alias)
        : ModoJuego(gestor, indiceRanura, alias) {
        this->tableroActual.generarAleatorioResoluble(this->tableroMeta);
        this->guardarProgreso(1);
    }

    // Constructor para partida cargada
    ModoManual(GestorArchivos* gestor, int indiceRanura, const RegistroPartida& reg)
        : ModoJuego(gestor, indiceRanura, reg.alias) {
        this->movimientos = reg.movimientos;
        this->tableroActual.setMatriz(reg.matrizActual);
        this->tableroMeta.setMatriz(reg.matrizMeta);
    }

    void iniciar() override {
        int opcion = 0;
        while (true) {
            cout << "\n----------------------------------------\n";
            cout << "MODO MANUAL | Jugador: " << this->aliasJugador
                 << " | Movimientos: " << this->movimientos << "\n";
            this->tableroActual.imprimir();

            if (this->tableroActual.esIgualA(this->tableroMeta)) {
                cout << "\n*** FELICIDADES " << this->aliasJugador
                     << ", HAS GANADO EN " << this->movimientos << " MOVIMIENTOS! ***\n";
                this->gestor->eliminarRanura(this->indiceRanura);
                break;
            }

            cout << "\nOpciones:\n";
            cout << "1. Mover una pieza (1-8)\n";
            cout << "2. Sugerir movimiento (Algoritmo A*)\n";
            cout << "3. Generar nuevo tablero aleatorio\n";
            cout << "4. Guardar y salir al menu principal\n";
            cout << "Seleccione una opcion: ";

            if (!(cin >> opcion)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Entrada invalida. Intente de nuevo.\n";
                continue;
            }

            if (opcion == 1) {
                int ficha;
                cout << "Ingrese el numero de la pieza a deslizar (1-8): ";
                if (!(cin >> ficha)) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Numero invalido.\n";
                    continue;
                }
                if (this->tableroActual.moverFicha(ficha)) {
                    this->movimientos++;
                    this->guardarProgreso(1);
                } else {
                    cout << "Movimiento no permitido: la pieza no es adyacente al espacio vacio.\n";
                }
            } else if (opcion == 2) {
                vector<Tablero> ruta;
                int fichaSugerida = -1;
                // Búsqueda A* acotada a profundidad 12 para respuesta inmediata
                if (SolucionadorAStar::resolver(this->tableroActual, this->tableroMeta, ruta, fichaSugerida, 12)) {
                    cout << "\n[SUGERENCIA A*]: Deberias mover la pieza [" << fichaSugerida << "] hacia el espacio libre.\n";
                } else {
                    cout << "\nNo se pudo calcular una sugerencia en este momento.\n";
                }
            } else if (opcion == 3) {
                this->tableroActual.generarAleatorioResoluble(this->tableroMeta);
                this->movimientos = 0;
                this->guardarProgreso(1);
                cout << "Nuevo tablero resoluble generado.\n";
            } else if (opcion == 4) {
                this->guardarProgreso(1);
                cout << "Partida guardada correctamente en la ranura " << (this->indiceRanura + 1) << ".\n";
                break;
            } else {
                cout << "Opcion fuera de rango.\n";
            }
        }
    }
};

// ----------------------------------------------------------------------------
// MODO INTELIGENTE
// ----------------------------------------------------------------------------
class ModoInteligente : public ModoJuego {
private:
    // Permite al usuario capturar una matriz 3x3 validando números únicos del 0 al 8
    void capturarTableroUsuario(Tablero& destino, const string& titulo) {
        int temp[3][3];
        bool usados[9];

        while (true) {
            for (int k = 0; k < 9; k++) usados[k] = false;
            bool valido = true;

            cout << "\n--- Configuracion de " << titulo << " ---\n";
            cout << "Ingrese los 9 numeros (0 al 8, donde 0 es el espacio vacio):\n";

            for (int i = 0; i < 3; i++) {
                for (int j = 0; j < 3; j++) {
                    cout << "Fila " << (i + 1) << ", Columna " << (j + 1) << ": ";
                    if (!(cin >> temp[i][j]) || temp[i][j] < 0 || temp[i][j] > 8) {
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        valido = false;
                        break;
                    }
                    if (usados[temp[i][j]]) {
                        valido = false;
                    } else {
                        usados[temp[i][j]] = true;
                    }
                }
                if (!valido) break;
            }

            if (valido) {
                destino.setMatriz(temp);
                break;
            } else {
                cout << "Error: Debe ingresar todos los numeros del 0 al 8 sin repetir. Intente de nuevo.\n";
            }
        }
    }

public:
    // Constructor para partida nueva
    ModoInteligente(GestorArchivos* gestor, int indiceRanura, string alias)
        : ModoJuego(gestor, indiceRanura, alias) {
        this->capturarTableroUsuario(this->tableroActual, "TABLERO INICIAL");
        this->capturarTableroUsuario(this->tableroMeta, "TABLERO META");
        this->guardarProgreso(2);
    }

    // Constructor para partida cargada
    ModoInteligente(GestorArchivos* gestor, int indiceRanura, const RegistroPartida& reg)
        : ModoJuego(gestor, indiceRanura, reg.alias) {
        this->movimientos = reg.movimientos;
        this->tableroActual.setMatriz(reg.matrizActual);
        this->tableroMeta.setMatriz(reg.matrizMeta);
    }

    void iniciar() override {
        cout << "\n=== MODO INTELIGENTE (ALGORITMO A* + MANHATTAN) ===\n";
        cout << "Estado Inicial:";
        this->tableroActual.imprimir();
        cout << "Estado Meta:";
        this->tableroMeta.imprimir();

        // 1. Verificar existencia de solución mediante paridad de inversiones
        if (!this->tableroActual.esResolubleHacia(this->tableroMeta)) {
            cout << "\n[RESULTADO]: NO EXISTE SOLUCION POSIBLE entre el tablero inicial y la meta indicada.\n";
            cout << "(Las paridades de inversiones de ambos tableros no coinciden).\n";
            this->gestor->eliminarRanura(this->indiceRanura);
            return;
        }

        cout << "\nCalculando ruta optima con A*...\n";
        vector<Tablero> caminoSolucion;
        int primeraFicha = -1;

        if (SolucionadorAStar::resolver(this->tableroActual, this->tableroMeta, caminoSolucion, primeraFicha, -1)) {
            cout << "\nSolucion encontrada en " << (caminoSolucion.size() - 1) << " pasos optimos!\n";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            for (size_t paso = 0; paso < caminoSolucion.size(); paso++) {
                cout << "\nPaso " << paso << " de " << (caminoSolucion.size() - 1)
                     << " | h(n) Manhattan = " << caminoSolucion[paso].calcularManhattan(this->tableroMeta);
                caminoSolucion[paso].imprimir();

                if (paso < caminoSolucion.size() - 1) {
                    cout << "Presione ENTER para ver el siguiente paso...";
                    cin.get();
                }
            }
            cout << "\n*** META ALCANZADA EXITOSAMENTE ***\n";
            this->gestor->eliminarRanura(this->indiceRanura);
        } else {
            cout << "\nNo se encontro una traza de solucion.\n";
        }
    }
};

// ============================================================================
// CLASE CONTROLADORA DEL JUEGO Y MENÚS PRINCIPALES
// ============================================================================
class Juego8Puzzle {
private:
    GestorArchivos gestor;

    void gestionarSubmenuJugar() {
        int opcion = 0;
        while (true) {
            cout << "\n=== SUBMENU DE PARTIDAS ===\n";
            cout << "1. Cargar partida guardada\n";
            cout << "2. Generar nueva partida\n";
            cout << "3. Volver al menu principal\n";
            cout << "Seleccione una opcion: ";

            if (!(cin >> opcion)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Entrada invalida.\n";
                continue;
            }

            if (opcion == 1) {
                this->gestor.mostrarRanuras();
                cout << "Seleccione el numero de ranura a cargar (1-3) o 0 para cancelar: ";
                int sel;
                if (!(cin >> sel) || sel < 0 || sel > 3) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Seleccion invalida.\n";
                    continue;
                }
                if (sel == 0) continue;

                RegistroPartida reg = this->gestor.obtenerRanura(sel - 1);
                if (!reg.activa) {
                    cout << "Esa ranura esta vacia. Seleccione una partida existente.\n";
                    continue;
                }

                ModoJuego* partida = nullptr;
                if (reg.tipoModo == 1) {
                    partida = new ModoManual(&this->gestor, sel - 1, reg);
                } else {
                    partida = new ModoInteligente(&this->gestor, sel - 1, reg);
                }
                partida->iniciar();
                delete partida;

            } else if (opcion == 2) {
                int ranuraLibre = this->gestor.buscarRanuraLibre();

                // Si las 3 ranuras están llenas, obligar a borrar una primero
                if (ranuraLibre == -1) {
                    cout << "\n[AVISO]: No hay espacios disponibles (maximo 3 partidas guardadas).\n";
                    cout << "Debes borrar una partida antes de poder generar una nueva.\n";
                    this->gestor.mostrarRanuras();
                    cout << "Seleccione cual ranura desea borrar (1-3) o 0 para cancelar: ";
                    int borrar;
                    if (!(cin >> borrar) || borrar < 1 || borrar > 3) {
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        cout << "Operacion cancelada.\n";
                        continue;
                    }
                    this->gestor.eliminarRanura(borrar - 1);
                    ranuraLibre = borrar - 1;
                    cout << "Ranura " << borrar << " liberada.\n";
                }

                string alias;
                cout << "Ingrese su alias de jugador: ";
                cin >> alias;

                int modoSel = 0;
                cout << "\nSeleccione el modo de juego:\n";
                cout << "1. Modo Manual\n";
                cout << "2. Modo Inteligente (A*)\n";
                cout << "Opcion: ";
                if (!(cin >> modoSel) || (modoSel != 1 && modoSel != 2)) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Modo invalido.\n";
                    continue;
                }

                ModoJuego* nuevaPartida = nullptr;
                if (modoSel == 1) {
                    nuevaPartida = new ModoManual(&this->gestor, ranuraLibre, alias);
                } else {
                    nuevaPartida = new ModoInteligente(&this->gestor, ranuraLibre, alias);
                }
                nuevaPartida->iniciar();
                delete nuevaPartida;

            } else if (opcion == 3) {
                break;
            } else {
                cout << "Opcion no valida.\n";
            }
        }
    }

public:
    void ejecutar() {
        int opcion = 0;
        while (true) {
            cout << "\n========================================\n";
            cout << "              8 - P U Z Z L E           \n";
            cout << "========================================\n";
            cout << "1. Jugar\n";
            cout << "2. Creditos\n";
            cout << "3. Salir\n";
            cout << "Seleccione una opcion: ";

            if (!(cin >> opcion)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Por favor ingrese un numero valido.\n";
                continue;
            }

            if (opcion == 1) {
                this->gestionarSubmenuJugar();
            } else if (opcion == 2) {
                cout << "\n[Apartado de Creditos en construccion]\n";
            } else if (opcion == 3) {
                cout << "Saliendo del programa...\n";
                break;
            } else {
                cout << "Opcion no valida.\n";
            }
        }
    }
};

// ============================================================================
// PUNTO DE ENTRADA
// ============================================================================
int main() {
    srand(static_cast<unsigned int>(time(nullptr)));
    Juego8Puzzle juego;
    juego.ejecutar();
    return 0;
}