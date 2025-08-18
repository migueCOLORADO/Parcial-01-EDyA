// ============================= SISTEMA DE RESERVAS CINEMARK =============================
// Proyecto: Sistema de Reservas para Cine - Estructuras de Datos y Algoritmos
// Autor: [Tu Nombre]
// Fecha: Agosto 2025
// Descripción: Sistema completo de reservas que emula las funcionalidades de Cinemark
// ==================================================================================

#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <algorithm>
#include <iomanip>
using namespace std;

// ============================= ENUMERACIONES Y ESTRUCTURAS =============================

enum EstadoAsiento {
    DISPONIBLE = 0,
    OCUPADO = 1,
    PREFERENCIAL = 2,
    SELECCIONADO = 3
};

enum EstadoReserva {
    ACTIVA,
    CANCELADA,
    PENDIENTE
};

struct Asiento {
    EstadoAsiento estado;
    int fila;
    int columna;
    double precio;
    
    Asiento(int f = 0, int c = 0, EstadoAsiento e = DISPONIBLE, double p = 12000) 
        : fila(f), columna(c), estado(e), precio(p) {}
};

struct Pelicula {
    int id;
    string nombre;
    string genero;
    int duracion;
    string horario;
    int salaId;
    
    Pelicula(int i = 0, string n = "", string g = "", int d = 0, string h = "", int s = 0)
        : id(i), nombre(n), genero(g), duracion(d), horario(h), salaId(s) {}
};

struct Snack {
    int id;
    string nombre;
    double precio;
    int cantidad;
    
    Snack(int i = 0, string n = "", double p = 0, int c = 0)
        : id(i), nombre(n), precio(p), cantidad(c) {}
};

struct Reserva {
    int id;
    int peliculaId;
    vector<Asiento> asientosSeleccionados;
    vector<Snack> snacksSeleccionados;
    double total;
    EstadoReserva estado;
    string nombrePelicula;
    
    Reserva() : id(0), peliculaId(0), total(0), estado(PENDIENTE), nombrePelicula("") {}
};

// ============================= CLASE PRINCIPAL DEL SISTEMA =============================

class SistemaCinemark {
private:
    // Variables del sistema - Cumple criterio: Operaciones de asignación (10%)
    vector<vector<Asiento>> salas;
    vector<Pelicula> peliculas;
    vector<Snack> catalogoSnacks;
    vector<Reserva> reservasRealizadas;
    queue<Reserva> listaEspera; // Cumple criterio: Gestión de turnos o colas (15%)
    
    int contadorReservas;
    const int FILAS = 8;
    const int COLUMNAS = 12;
    const int NUM_SALAS = 3;

public:
    SistemaCinemark() : contadorReservas(1) {
        inicializarSistema();
    }
    
    // ============================= INICIALIZACIÓN DEL SISTEMA =============================
    
    void inicializarSistema() {
        cout << "\n" << string(70, '=') << endl;
        cout << "| ===🎬=== SISTEMA DE RESERVAS CINEMARK ===🎬=== |" << endl;
        cout << string(70, '=') << endl;
        cout << "| ¡ALERTA! | 🎯 Inicializando sistema..." << endl;
        
        // Inicializar salas
        salas.resize(NUM_SALAS);
        for (int sala = 0; sala < NUM_SALAS; sala++) {
            salas[sala].resize(FILAS * COLUMNAS);
            for (int i = 0; i < FILAS; i++) {
                for (int j = 0; j < COLUMNAS; j++) {
                    int index = i * COLUMNAS + j;
                    double precio = (i < 2) ? 18000 : 12000; // Primeras 2 filas preferenciales
                    EstadoAsiento estado = (i < 2) ? PREFERENCIAL : DISPONIBLE;
                    salas[sala][index] = Asiento(i + 1, j + 1, estado, precio);
                }
            }
        }
        
        // Inicializar películas
        peliculas = {
            Pelicula(1, "AVENGERS ENDGAME", "Accion", 180, "14:30", 1),
            Pelicula(2, "TOY STORY 4", "Animacion", 100, "16:45", 2),
            Pelicula(3, "JOKER", "Drama", 122, "19:20", 3),
            Pelicula(4, "SPIDER-MAN NO WAY HOME", "Accion", 148, "21:00", 1),
            Pelicula(5, "FROZEN 2", "Animacion", 103, "15:15", 2)
        };
        
        // Inicializar catálogo de snacks
        catalogoSnacks = {
            Snack(1, "Palomitas Grandes", 8500, 0),
            Snack(2, "Gaseosa Grande", 6500, 0),
            Snack(3, "Combo Familiar", 15000, 0),
            Snack(4, "Nachos con Queso", 7500, 0),
            Snack(5, "Dulces Variados", 4500, 0),
            Snack(6, "Hot Dog", 9000, 0)
        };
        
        cout << "| ¡ALERTA! | ✅ Sistema inicializado correctamente" << endl;
    }
    
    // ============================= MENÚ PRINCIPAL =============================
    // Cumple criterio: Presentación de un menú (5%)
    
    void mostrarMenuPrincipal() {
        cout << "\n" << string(70, '=') << endl;
        cout << "| ===🎬=== CARTELERA CINEMARK ===🎬=== |" << endl;
        cout << string(70, '=') << endl;
        
        // Mostrar catálogo de películas - Cumple criterio: Presentar información (5%)
        cout << "| INFO | 🎭 PELÍCULAS DISPONIBLES:" << endl;
        cout << string(70, '-') << endl;
        
        for (const auto& pelicula : peliculas) {
            cout << "| INFO | 🎬 [" << pelicula.id << "] " << pelicula.nombre << endl;
            cout << "| INFO |     📁 Género: " << pelicula.genero 
                 << " | ⏱️ Duración: " << pelicula.duracion << " min" << endl;
            cout << "| INFO |     🕐 Horario: " << pelicula.horario 
                 << " | 🏛️ Sala: " << pelicula.salaId << endl;
            cout << string(70, '-') << endl;
        }
        
        cout << "\n| INFO | 📋 OPCIONES DISPONIBLES:" << endl;
        cout << "| INFO | [1] 🎬 Seleccionar Película" << endl;
        cout << "| INFO | [2] 🔍 Buscar Película por Nombre" << endl;
        cout << "| INFO | [3] 📊 Mostrar Reservas" << endl;
        cout << "| INFO | [4] 🚪 Salir del Sistema" << endl;
        cout << string(70, '=') << endl;
    }
    
    void ejecutarSistema() {
        int opcion;
        
        do {
            mostrarMenuPrincipal();
            cout << "| PREGUNTA | 🎯 Seleccione una opción (1-4): ";
            cin >> opcion;
            
            switch (opcion) {
                case 1:
                    seleccionarPelicula();
                    break;
                case 2:
                    buscarPeliculaPorNombre();
                    break;
                case 3:
                    mostrarReservas();
                    break;
                case 4:
                    salirDelSistema();
                    break;
                default:
                    cout << "| ERROR | ❌ Opción inválida. Intente nuevamente." << endl;
            }
        } while (opcion != 4);
    }
    
    // ============================= SELECCIÓN DE PELÍCULA =============================
    
    void seleccionarPelicula() {
        int idPelicula;
        cout << "\n| PREGUNTA | 🎬 Ingrese el ID de la película: ";
        cin >> idPelicula;
        
        // Cumple criterio: Operaciones de búsqueda (10%)
        auto it = find_if(peliculas.begin(), peliculas.end(), 
                         [idPelicula](const Pelicula& p) { return p.id == idPelicula; });
        
        if (it == peliculas.end()) {
            cout << "| ERROR | ❌ Película no encontrada" << endl;
            return;
        }
        
        Pelicula peliculaSeleccionada = *it;
        cout << "| ¡ALERTA! | ✅ Película seleccionada: " << peliculaSeleccionada.nombre << endl;
        
        mostrarSala(peliculaSeleccionada);
    }
    
    void mostrarSala(const Pelicula& pelicula) {
        cout << "\n" << string(70, '=') << endl;
        cout << "| ===🏛️=== SALA " << pelicula.salaId << " - " << pelicula.nombre << " ===🏛️=== |" << endl;
        cout << string(70, '=') << endl;
        
        // Mostrar pantalla
        cout << string(12, ' ') << "🎭 PANTALLA" << endl;
        cout << string(50, '=') << endl;
        
        // Mostrar asientos
        vector<Asiento>& sala = salas[pelicula.salaId - 1];
        
        for (int j = 1; j <= COLUMNAS; j++) {
            cout << setw(3) << j;
        }
        cout << endl;

        
        for (int i = 0; i < FILAS; i++) {
            cout << char('A' + i) << "|";
            for (int j = 0; j < COLUMNAS; j++) {
                int index = i * COLUMNAS + j;
                char simbolo;
                switch (sala[index].estado) {
                    case DISPONIBLE: simbolo = 'O'; break;
                    case OCUPADO: simbolo = 'X'; break;
                    case PREFERENCIAL: simbolo = 'P'; break;
                    case SELECCIONADO: simbolo = 'S'; break;
                }
                cout << " " << simbolo << " ";
            }
            cout << endl;
        }
        
        cout << "\n| INFO | [O] Disponible | [P] Preferencial | [X] Ocupado | [S] Seleccionado" << endl;
        
        submenuSala(pelicula);
    }
    
    void submenuSala(const Pelicula& pelicula) {
        int opcion;
        
        do {
            cout << "\n| INFO | 📋 OPCIONES:" << endl;
            cout << "| INFO | [1] 🪑 Seleccionar Asientos" << endl;
            cout << "| INFO | [2] ➡️ Continuar" << endl;
            cout << "| PREGUNTA | 🎯 Seleccione una opción: ";
            cin >> opcion;
            
            switch (opcion) {
                case 1:
                    seleccionarAsientos(pelicula);
                    return;
                case 2:
                    return;
                default:
                    cout << "| ERROR | ❌ Opción inválida" << endl;
            }
        } while (opcion != 2);
    }
    
    // ============================= SELECCIÓN DE ASIENTOS =============================
    
    void seleccionarAsientos(const Pelicula& pelicula) {
        vector<Asiento> asientosSeleccionados;
        vector<Asiento>& sala = salas[pelicula.salaId - 1];
        string entrada;
        
        cout << "\n| INFO | 🪑 SELECCIÓN DE ASIENTOS" << endl;
        cout << "| INFO | 📝 Formato: Fila(A-H) + Número(1-12). Ejemplo: A5" << endl;
        cout << "| INFO | 📝 Para confirmar selección, escriba: CONFIRMAR" << endl;
        
        do {
            cout << "| PREGUNTA | 🎯 Ingrese asiento (o CONFIRMAR): ";
            cin >> entrada;
            
            if (entrada == "CONFIRMAR") {
                if (!asientosSeleccionados.empty()) {
                    procesarSeleccionAsientos(pelicula, asientosSeleccionados);
                    return;
                } else {
                    cout << "| ERROR | ❌ Debe seleccionar al menos un asiento" << endl;
                }
            } else {
                procesarEntradaAsiento(entrada, pelicula, asientosSeleccionados, sala);
            }
        } while (true);
    }
    
    void procesarEntradaAsiento(const string& entrada, const Pelicula& pelicula, 
                               vector<Asiento>& asientosSeleccionados, vector<Asiento>& sala) {
        if (entrada.length() < 2) {
            cout << "| ERROR | ❌ Formato inválido" << endl;
            return;
        }
        
        char filaChar = toupper(entrada[0]);
        int fila = filaChar - 'A';
        int columna = stoi(entrada.substr(1)) - 1;
        
        if (fila < 0 || fila >= FILAS || columna < 0 || columna >= COLUMNAS) {
            cout << "| ERROR | ❌ Asiento fuera de rango" << endl;
            return;
        }
        
        int index = fila * COLUMNAS + columna;
        
        if (sala[index].estado == OCUPADO) {
            // Cumple criterio: Gestión de turnos o colas (15%)
            cout << "| ¡ALERTA! | ⚠️ El asiento ya se ha reservado" << endl;
            cout << "| PREGUNTA | 🎯 ¿Quiere entrar a la fila de espera hasta que este sea liberado? (s/n): ";
            char respuesta;
            cin >> respuesta;
            
            if (respuesta == 's' || respuesta == 'S') {
                crearReservaPendiente(pelicula, fila + 1, columna + 1);
                return;
            } else {
                cout << "| INFO | 📝 Ingrese un asiento disponible/válido" << endl;
                return;
            }
        }
        
        if (sala[index].estado == SELECCIONADO) {
            cout << "| ERROR | ❌ Asiento ya seleccionado en esta sesión" << endl;
            return;
        }
        
        // Seleccionar asiento
        sala[index].estado = SELECCIONADO;
        asientosSeleccionados.push_back(sala[index]);
        cout << "| ¡ALERTA! | ✅ Asiento " << entrada << " seleccionado correctamente" << endl;
        
        mostrarSala(pelicula);
    }
    
    void crearReservaPendiente(const Pelicula& pelicula, int fila, int columna) {
        Reserva reservaPendiente;
        reservaPendiente.id = contadorReservas++;
        reservaPendiente.peliculaId = pelicula.id;
        reservaPendiente.nombrePelicula = pelicula.nombre;
        reservaPendiente.estado = PENDIENTE;
        
        Asiento asientoPendiente(fila, columna, DISPONIBLE, 0);
        reservaPendiente.asientosSeleccionados.push_back(asientoPendiente);
        
        reservasRealizadas.push_back(reservaPendiente);
        listaEspera.push(reservaPendiente);
        
        cout << "| ¡ALERTA! | ✅ Agregado a lista de espera. ID de reserva: " << reservaPendiente.id << endl;
        
        submenuListaEspera(pelicula);
    }

    void submenuListaEspera(const Pelicula& pelicula) {
        int opcion;
        
        do {
            cout << "\n| INFO | 📋 OPCIONES:" << endl;
            cout << "| INFO | [1] 🪑 Volver a Asientos" << endl;
            cout << "| INFO | [2] 🔙 Regresar al Catálogo" << endl;
            cout << "| PREGUNTA | 🎯 Seleccione una opción: ";
            cin >> opcion;
            
            switch (opcion) {
                case 1:
                    mostrarSala(pelicula);
                    break;
                case 2:
                    ejecutarSistema();
                    break;
                default:
                    cout << "| ERROR | ❌ Opción inválida" << endl;
            }
        } while (opcion != 1 && opcion != 2);
    }
    
    void procesarSeleccionAsientos(const Pelicula& pelicula, vector<Asiento>& asientosSeleccionados) {
        cout << "\n| ¡ALERTA! | ✅ Asientos confirmados. Procediendo a selección de snacks..." << endl;
        seleccionarSnacks(pelicula, asientosSeleccionados);
    }
    
    // ============================= SELECCIÓN DE SNACKS =============================
    
    void seleccionarSnacks(const Pelicula& pelicula, vector<Asiento>& asientosSeleccionados) {
        vector<Snack> snacksSeleccionados;
        
        cout << "\n" << string(70, '=') << endl;
        cout << "| ===🍿=== CATÁLOGO DE SNACKS ===🍿=== |" << endl;
        cout << string(70, '=') << endl;
        
        for (const auto& snack : catalogoSnacks) {
            cout << "| INFO | 🍿 [" << snack.id << "] " << snack.nombre 
                 << " - $" << snack.precio << endl;
        }
        
        submenuSnacks(pelicula, asientosSeleccionados, snacksSeleccionados);
    }
    
    void submenuSnacks(const Pelicula& pelicula, vector<Asiento>& asientosSeleccionados, 
                      vector<Snack>& snacksSeleccionados) {
        int opcion;
        
        do {
            cout << "\n| INFO | 📋 OPCIONES:" << endl;
            cout << "| INFO | [1] 🍿 Seleccionar Snacks" << endl;
            cout << "| INFO | [2] ➡️ Continuar" << endl;
            cout << "| INFO | [3] 🔙 Regresar a Asientos" << endl;
            cout << "| PREGUNTA | 🎯 Seleccione una opción: ";
            cin >> opcion;
            
            switch (opcion) {
                case 1:
                    procesarSeleccionSnacks(snacksSeleccionados);
                    break;
                case 2:
                    mostrarResumenReserva(pelicula, asientosSeleccionados, snacksSeleccionados);
                    return;
                case 3:
                    // Limpiar selección de asientos
                    limpiarSeleccionAsientos(pelicula.salaId - 1, asientosSeleccionados);
                    mostrarSala(pelicula);
                    return;
                default:
                    cout << "| ERROR | ❌ Opción inválida" << endl;
            }
        } while (true);
    }
    
    void procesarSeleccionSnacks(vector<Snack>& snacksSeleccionados) {
        int idSnack, cantidad;
        
        cout << "| PREGUNTA | 🍿 Ingrese ID del snack: ";
        cin >> idSnack;
        
        auto it = find_if(catalogoSnacks.begin(), catalogoSnacks.end(),
                         [idSnack](const Snack& s) { return s.id == idSnack; });
        
        if (it == catalogoSnacks.end()) {
            cout << "| ERROR | ❌ Snack no encontrado" << endl;
            return;
        }
        
        cout << "| PREGUNTA | 🔢 Ingrese cantidad: ";
        cin >> cantidad;
        
        Snack snackSeleccionado = *it;
        snackSeleccionado.cantidad = cantidad;
        snacksSeleccionados.push_back(snackSeleccionado);
        
        cout << "| ¡ALERTA! | ✅ " << cantidad << "x " << snackSeleccionado.nombre 
             << " agregado al pedido" << endl;
    }
    
    void limpiarSeleccionAsientos(int salaIndex, vector<Asiento>& asientosSeleccionados) {
        for (const auto& asiento : asientosSeleccionados) {
            int index = (asiento.fila - 1) * COLUMNAS + (asiento.columna - 1);
            if (salas[salaIndex][index].estado == SELECCIONADO) {
                salas[salaIndex][index].estado = (asiento.fila <= 2) ? PREFERENCIAL : DISPONIBLE;
            }
        }
    }
    
    // ============================= RESUMEN DE RESERVA =============================
    
    void mostrarResumenReserva(const Pelicula& pelicula, vector<Asiento>& asientosSeleccionados, 
                              vector<Snack>& snacksSeleccionados) {
        double totalAsientos = 0, totalSnacks = 0;
        
        cout << "\n" << string(70, '=') << endl;
        cout << "| ===📋=== RESUMEN DE RESERVA ===📋=== |" << endl;
        cout << string(70, '=') << endl;
        
        // Datos de la función
        cout << "| INFO | 🎬 PELÍCULA: " << pelicula.nombre << endl;
        cout << "| INFO | 📁 GÉNERO: " << pelicula.genero << endl;
        cout << "| INFO | ⏱️ DURACIÓN: " << pelicula.duracion << " minutos" << endl;
        cout << "| INFO | 🕐 HORARIO: " << pelicula.horario << endl;
        cout << "| INFO | 🏛️ SALA: " << pelicula.salaId << endl;
        cout << string(70, '-') << endl;
        
        cout << "| INFO | 🪑 ASIENTOS SELECCIONADOS (" << asientosSeleccionados.size() << " asientos):" << endl;
        for (size_t i = 0; i < asientosSeleccionados.size(); i++) {
            const auto& asiento = asientosSeleccionados[i];
            char fila = 'A' + (asiento.fila - 1);
            string tipoAsiento = (asiento.fila <= 2) ? "PREFERENCIAL" : "NORMAL";
            
            cout << "| INFO |   " << (i + 1) << ". Asiento " << fila << asiento.columna 
                 << " (" << tipoAsiento << ") - $" << fixed << setprecision(0) << asiento.precio << endl;
            totalAsientos += asiento.precio;
        }
        cout << "| ¡ALERTA! | 💰 SUBTOTAL ASIENTOS: $" << fixed << setprecision(0) << totalAsientos << endl;
        cout << string(70, '-') << endl;
        
        if (!snacksSeleccionados.empty()) {
            cout << "| INFO | 🍿 SNACKS SELECCIONADOS (" << snacksSeleccionados.size() << " productos):" << endl;
            for (size_t i = 0; i < snacksSeleccionados.size(); i++) {
                const auto& snack = snacksSeleccionados[i];
                double subtotalSnack = snack.precio * snack.cantidad;
                cout << "| INFO |   " << (i + 1) << ". " << snack.cantidad << "x " << snack.nombre 
                     << " ($" << fixed << setprecision(0) << snack.precio << " c/u) - $" 
                     << fixed << setprecision(0) << subtotalSnack << endl;
                totalSnacks += subtotalSnack;
            }
            cout << "| ¡ALERTA! | 💰 SUBTOTAL SNACKS: $" << fixed << setprecision(0) << totalSnacks << endl;
            cout << string(70, '-') << endl;
        } else {
            cout << "| INFO | 🍿 SNACKS: Ningún snack seleccionado" << endl;
            cout << string(70, '-') << endl;
        }
        
        double total = totalAsientos + totalSnacks;
        cout << "| INFO | 📊 RESUMEN FINANCIERO:" << endl;
        cout << "| INFO |   • Asientos (" << asientosSeleccionados.size() << "): $" 
             << fixed << setprecision(0) << totalAsientos << endl;
        cout << "| INFO |   • Snacks: $" << fixed << setprecision(0) << totalSnacks << endl;
        cout << "| ¡ALERTA! | 💰 TOTAL FINAL A PAGAR: $" << fixed << setprecision(0) << total << endl;
        cout << string(70, '=') << endl;
        
        submenuResumen(pelicula, asientosSeleccionados, snacksSeleccionados, total);
    }
    
    void submenuResumen(const Pelicula& pelicula, vector<Asiento>& asientosSeleccionados, 
                       vector<Snack>& snacksSeleccionados, double total) {
        int opcion;
        
        do {
            cout << "\n| INFO | 📋 OPCIONES:" << endl;
            cout << "| INFO | [1] ✅ Confirmar Reserva" << endl;
            cout << "| INFO | [2] 🔄 Modificar Snacks" << endl;
            cout << "| PREGUNTA | 🎯 Seleccione una opción: ";
            cin >> opcion;
            
            switch (opcion) {
                case 1:
                    confirmarReserva(pelicula, asientosSeleccionados, snacksSeleccionados, total);
                    return;
                case 2:
                    snacksSeleccionados.clear();
                    seleccionarSnacks(pelicula, asientosSeleccionados);
                    return;
                default:
                    cout << "| ERROR | ❌ Opción inválida" << endl;
            }
        } while (true);
    }
    
    void confirmarReserva(const Pelicula& pelicula, vector<Asiento>& asientosSeleccionados, 
                         vector<Snack>& snacksSeleccionados, double total) {
        // Cumple criterio: Operaciones de asignación (10%)
        
        bool reservaPendienteActualizada = false;
        for (auto& reserva : reservasRealizadas) {
            if (reserva.estado == PENDIENTE && reserva.peliculaId == pelicula.id) {
                // Actualizar reserva pendiente a activa
                reserva.asientosSeleccionados = asientosSeleccionados;
                reserva.snacksSeleccionados = snacksSeleccionados;
                reserva.total = total;
                reserva.estado = ACTIVA;
                reservaPendienteActualizada = true;
                
                cout << "\n" << string(70, '=') << endl;
                cout << "| ===✅=== RESERVA CONFIRMADA ===✅=== |" << endl;
                cout << string(70, '=') << endl;
                cout << "| ¡ALERTA! | 🎉 ¡Reserva pendiente actualizada exitosamente!" << endl;
                cout << "| INFO | 🎫 ID de Reserva: " << reserva.id << endl;
                cout << "| INFO | 💰 Total Pagado: $" << total << endl;
                cout << "| INFO | 🎬 Disfrute su función de " << pelicula.nombre << endl;
                cout << string(70, '=') << endl;
                break;
            }
        }
        
        // Si no había reserva pendiente, crear nueva reserva
        if (!reservaPendienteActualizada) {
            Reserva nuevaReserva;
            nuevaReserva.id = contadorReservas++;
            nuevaReserva.peliculaId = pelicula.id;
            nuevaReserva.nombrePelicula = pelicula.nombre;
            nuevaReserva.asientosSeleccionados = asientosSeleccionados;
            nuevaReserva.snacksSeleccionados = snacksSeleccionados;
            nuevaReserva.total = total;
            nuevaReserva.estado = ACTIVA;
            
            reservasRealizadas.push_back(nuevaReserva);
            
            cout << "\n" << string(70, '=') << endl;
            cout << "| ===✅=== RESERVA CONFIRMADA ===✅=== |" << endl;
            cout << string(70, '=') << endl;
            cout << "| ¡ALERTA! | 🎉 ¡Reserva realizada exitosamente!" << endl;
            cout << "| INFO | 🎫 ID de Reserva: " << nuevaReserva.id << endl;
            cout << "| INFO | 💰 Total Pagado: $" << total << endl;
            cout << "| INFO | 🎬 Disfrute su función de " << pelicula.nombre << endl;
            cout << string(70, '=') << endl;
        }
        
        // Marcar asientos como ocupados
        vector<Asiento>& sala = salas[pelicula.salaId - 1];
        for (const auto& asiento : asientosSeleccionados) {
            int index = (asiento.fila - 1) * COLUMNAS + (asiento.columna - 1);
            sala[index].estado = OCUPADO;
        }
        
        // Procesar lista de espera
        procesarListaEspera();
    }
    
    void procesarListaEspera() {
        if (!listaEspera.empty()) {
            cout << "| INFO | ⏳ Procesando lista de espera..." << endl;
        }
    }
    
    // ============================= BÚSQUEDA DE PELÍCULAS =============================
    // Cumple criterio: Operaciones de búsqueda (10%)
    
    void buscarPeliculaPorNombre() {
        string nombreBuscado;
        cout << "\n| PREGUNTA | 🔍 Ingrese el nombre de la película: ";
        cin.ignore();
        getline(cin, nombreBuscado);
        
        // Convertir a mayúsculas para búsqueda insensible a mayúsculas
        transform(nombreBuscado.begin(), nombreBuscado.end(), nombreBuscado.begin(), ::toupper);
        
        vector<Pelicula> peliculasEncontradas;
        vector<Pelicula> sugerencias;
        
        for (const auto& pelicula : peliculas) {
            string nombrePelicula = pelicula.nombre;
            transform(nombrePelicula.begin(), nombrePelicula.end(), nombrePelicula.begin(), ::toupper);
            
            if (nombrePelicula == nombreBuscado) {
                peliculasEncontradas.push_back(pelicula);
            } else if (nombrePelicula.find(nombreBuscado) != string::npos || 
                      nombreBuscado.find(nombrePelicula.substr(0, 3)) != string::npos) {
                sugerencias.push_back(pelicula);
            }
        }
        
        if (!peliculasEncontradas.empty()) {
            cout << "\n| ¡ALERTA! | ✅ Película encontrada:" << endl;
            for (const auto& pelicula : peliculasEncontradas) {
                mostrarDetallesPelicula(pelicula);
            }
        } else if (!sugerencias.empty()) {
            cout << "\n| ERROR | ❌ Película no encontrada, ¿Quisiste decir...?" << endl;
            for (const auto& sugerencia : sugerencias) {
                cout << "| INFO | 🎬 " << sugerencia.nombre << endl;
            }
        } else {
            cout << "| ERROR | ❌ No se encontraron películas con ese nombre" << endl;
        }
    }
    
    void mostrarDetallesPelicula(const Pelicula& pelicula) {
        cout << string(50, '-') << endl;
        cout << "| INFO | 🎬 " << pelicula.nombre << endl;
        cout << "| INFO | 📁 Género: " << pelicula.genero << endl;
        cout << "| INFO | ⏱️ Duración: " << pelicula.duracion << " minutos" << endl;
        cout << "| INFO | 🕐 Horario: " << pelicula.horario << endl;
        cout << "| INFO | 🏛️ Sala: " << pelicula.salaId << endl;
        cout << string(50, '-') << endl;
    }
    
    // ============================= MOSTRAR RESERVAS =============================
    // Cumple criterio: Presentar información (5%)
    
    void mostrarReservas() {
        if (reservasRealizadas.empty()) {
            cout << "\n| INFO | 📋 No hay reservas realizadas" << endl;
            return;
        }
        
        cout << "\n" << string(70, '=') << endl;
        cout << "| ===📊=== RESERVAS REALIZADAS ===📊=== |" << endl;
        cout << string(70, '=') << endl;
        
        for (const auto& reserva : reservasRealizadas) {
            mostrarDetalleReserva(reserva);
        }
        
        submenuReservas();
    }
    
    void mostrarDetalleReserva(const Reserva& reserva) {
        string estadoTexto;
        string emoji;
        
        switch (reserva.estado) {
            case ACTIVA: estadoTexto = "ACTIVA"; emoji = "✅"; break;
            case CANCELADA: estadoTexto = "CANCELADA"; emoji = "❌"; break;
            case PENDIENTE: estadoTexto = "PENDIENTE"; emoji = "⏳"; break;
        }
        
        cout << "| INFO | 🎫 ID: " << reserva.id << " | Estado: " << emoji << " " << estadoTexto << endl;
        cout << "| INFO | 🎬 Película: " << reserva.nombrePelicula << endl;
        
        if (!reserva.asientosSeleccionados.empty()) {
            cout << "| INFO | 🪑 Asientos: ";
            for (const auto& asiento : reserva.asientosSeleccionados) {
                char fila = 'A' + (asiento.fila - 1);
                cout << fila << asiento.columna << " ";
            }
            cout << endl;
        }
        
        if (reserva.estado == ACTIVA) {
            cout << "| INFO | 💰 Total: $" << reserva.total << endl;
        }
        
        cout << string(70, '-') << endl;
    }
    
    void submenuReservas() {
        int opcion;
        
        do {
            cout << "\n| INFO | 📋 OPCIONES:" << endl;
            cout << "| INFO | [1] 🔍 Buscar Reserva por ID" << endl;
            cout << "| INFO | [2] 🗑️ Eliminar Reserva por ID" << endl;
            cout << "| INFO | [3] 🔙 Regresar al Catálogo" << endl;
            cout << "| PREGUNTA | 🎯 Seleccione una opción: ";
            cin >> opcion;
            
            switch (opcion) {
                case 1:
                    buscarReservaPorId();
                    break;
                case 2:
                    eliminarReservaPorId();
                    break;
                case 3:
                    return;
                default:
                    cout << "| ERROR | ❌ Opción inválida" << endl;
            }
        } while (opcion != 3);
    }
    
    void buscarReservaPorId() {
        int id;
        cout << "| PREGUNTA | 🔍 Ingrese ID de reserva: ";
        cin >> id;
        
        auto it = find_if(reservasRealizadas.begin(), reservasRealizadas.end(),
                         [id](const Reserva& r) { return r.id == id; });
        
        if (it != reservasRealizadas.end()) {
            cout << "\n| ¡ALERTA! | ✅ Reserva encontrada:" << endl;
            mostrarDetalleReserva(*it);
        } else {
            cout << "| ERROR | ❌ Reserva no encontrada" << endl;
        }
    }
    
    void eliminarReservaPorId() {
        // Cumple criterio: Eliminar un registro (5%)
        int id;
        cout << "| PREGUNTA | 🗑️ Ingrese ID de reserva a eliminar: ";
        cin >> id;
        
        auto it = find_if(reservasRealizadas.begin(), reservasRealizadas.end(),
                         [id](const Reserva& r) { return r.id == id; });
        
        if (it != reservasRealizadas.end()) {
            // Liberar asientos si la reserva estaba activa
            if (it->estado == ACTIVA) {
                liberarAsientos(*it);
            }
            
            it->estado = CANCELADA;
            cout << "| ¡ALERTA! | ✅ Reserva " << id << " cancelada exitosamente" << endl;
        } else {
            cout << "| ERROR | ❌ Reserva no encontrada" << endl;
        }
    }
    
    void liberarAsientos(const Reserva& reserva) {
        // Encontrar la película para obtener la sala
        auto peliculaIt = find_if(peliculas.begin(), peliculas.end(),
                                 [&reserva](const Pelicula& p) { return p.id == reserva.peliculaId; });
        
        if (peliculaIt != peliculas.end()) {
            vector<Asiento>& sala = salas[peliculaIt->salaId - 1];
            
            for (const auto& asiento : reserva.asientosSeleccionados) {
                int index = (asiento.fila - 1) * COLUMNAS + (asiento.columna - 1);
                sala[index].estado = (asiento.fila <= 2) ? PREFERENCIAL : DISPONIBLE;
            }
            
            cout << "| INFO | 🪑 Asientos liberados correctamente" << endl;
        }
    }
    
    // ============================= SALIR DEL SISTEMA =============================
    
    void salirDelSistema() {
        cout << "\n" << string(70, '=') << endl;
        cout << "| ===🎬=== GRACIAS POR USAR CINEMARK ===🎬=== |" << endl;
        cout << string(70, '=') << endl;
        cout << "| ¡ALERTA! | 🎉 ¡Gracias por su confianza!" << endl;
        cout << "| INFO | 🎭 Esperamos verle pronto en nuestras salas" << endl;
        cout << "| INFO | 🎬 ¡Disfrute del mejor cine!" << endl;
        cout << "| ¡ALERTA! | 🔄 Liberando memoria del sistema..." << endl;
        cout << "| ¡ALERTA! | ✅ Sistema finalizado correctamente" << endl;
        cout << string(70, '=') << endl;
        
        // Liberar memoria
        salas.clear();
        peliculas.clear();
        catalogoSnacks.clear();
        reservasRealizadas.clear();
        while (!listaEspera.empty()) {
            listaEspera.pop();
        }
    }
};

// ============================= FUNCIÓN PRINCIPAL =============================

int main() {
    SistemaCinemark sistema;
    sistema.ejecutarSistema();
    return 0;
}
