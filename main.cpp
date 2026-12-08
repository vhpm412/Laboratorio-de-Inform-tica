#include <iostream>
#include <string>
#include <vector>
#include <limits>

using namespace std;

class Computadora {
private:
    string codigo;
    string marca;
    int memoriaRAM;
    bool disponible;
    bool danada;

public:
    Computadora(string codigo, string marca, int ram) {
        this->codigo = codigo;
        this->marca = marca;
        this->memoriaRAM = (ram > 0) ? ram : 1;
        disponible = true;
        danada = false;
    }

    string getCodigo() const { return codigo; }
    string getMarca() const { return marca; }
    int getMemoriaRAM() const { return memoriaRAM; }
    bool getDisponible() const { return disponible; }
    bool getDanada() const { return danada; }

    void setCodigo(string c) { codigo = c; }
    void setMarca(string m) { marca = m; }
    bool setMemoriaRAM(int ram) {
        if (ram > 0) {
            memoriaRAM = ram;
            return true;
        }
        cout << "Error: la RAM debe ser mayor que cero.\n";
        return false;
    }
    void setDisponible(bool estado) {
        if (danada && estado) {
            cout << "No se puede marcar como disponible un equipo danado.\n";
            return;
        }
        disponible = estado;
    }
    void setDanada(bool estado) {
        danada = estado;
        disponible = !estado;
    }

    void asignar() {
        if (danada) {
            cout << "No se puede asignar: el equipo " << codigo << " esta danado.\n";
        } else if (!disponible) {
            cout << "No se puede asignar: el equipo " << codigo << " ya esta ocupado.\n";
        } else {
            disponible = false;
            cout << "Equipo " << codigo << " asignado correctamente.\n";
        }
    }

    void liberar() {
        if (disponible) {
            cout << "No se puede liberar: el equipo " << codigo << " no esta ocupado.\n";
        } else {
            disponible = true;
            cout << "Equipo " << codigo << " liberado correctamente.\n";
        }
    }

    void reportarDano() {
        if (danada) {
            cout << "El equipo " << codigo << " ya estaba reportado como danado.\n";
        } else {
            danada = true;
            disponible = false;
            cout << "Dano reportado en el equipo " << codigo << ".\n";
        }
    }

    void reparar() {
        if (!danada) {
            cout << "No se puede reparar: el equipo " << codigo << " no esta danado.\n";
        } else {
            danada = false;
            disponible = true;
            cout << "Equipo " << codigo << " reparado y disponible.\n";
        }
    }

    void mostrarInformacion() const {
        cout << "Codigo: " << codigo
             << " | Marca: " << marca
             << " | RAM: " << memoriaRAM << " GB"
             << " | Estado: ";
        if (danada) cout << "DANADO";
        else if (disponible) cout << "Disponible";
        else cout << "Ocupado";
        cout << "\n";
    }
};

int leerEntero(const string& mensaje) {
    int valor;
    while (true) {
        cout << mensaje;
        if (cin >> valor) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return valor;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Entrada invalida. Escriba un numero.\n";
    }
}

string leerTexto(const string& mensaje) {
    string texto;
    do {
        cout << mensaje;
        getline(cin, texto);
        if (texto.empty()) cout << "El campo no puede estar vacio.\n";
    } while (texto.empty());
    return texto;
}

int buscarEquipo(const vector<Computadora>& lista, const string& codigo) {
    for (size_t i = 0; i < lista.size(); i++) {
        if (lista[i].getCodigo() == codigo) return (int)i;
    }
    return -1;
}

void menuOperaciones(Computadora& pc) {
    int op;
    do {
        cout << "\n--- Equipo seleccionado: " << pc.getCodigo() << " ---\n";
        pc.mostrarInformacion();
        cout << "1. Asignar\n2. Liberar\n3. Reportar dano\n4. Reparar\n"
             << "5. Mostrar informacion\n6. Volver al menu principal\n";
        op = leerEntero("Opcion: ");
        switch (op) {
            case 1: pc.asignar(); break;
            case 2: pc.liberar(); break;
            case 3: pc.reportarDano(); break;
            case 4: pc.reparar(); break;
            case 5: pc.mostrarInformacion(); break;
            case 6: break;
            default: cout << "Opcion no valida.\n";
        }
    } while (op != 6);
}

int main() {
    vector<Computadora> equipos;

    cout << "=== Laboratorio de Informatica - Centro Educativo Los Sabios ===\n";
    cout << "Registro inicial de equipos (minimo 3)\n";

    char otro = 's';
    while (equipos.size() < 3 || otro == 's' || otro == 'S') {
        cout << "\nEquipo #" << equipos.size() + 1 << "\n";
        string codigo;
        while (true) {
            codigo = leerTexto("Codigo: ");
            if (buscarEquipo(equipos, codigo) == -1) break;
            cout << "Ese codigo ya existe. Use otro.\n";
        }
        string marca = leerTexto("Marca: ");
        int ram = leerEntero("Memoria RAM (GB): ");
        while (ram <= 0) {
            cout << "Error: la RAM debe ser mayor que cero.\n";
            ram = leerEntero("Memoria RAM (GB): ");
        }
        equipos.push_back(Computadora(codigo, marca, ram));

        if (equipos.size() >= 3) {
            cout << "Desea registrar otro equipo? (s/n): ";
            string resp;
            getline(cin, resp);
            otro = resp.empty() ? 'n' : resp[0];
        }
    }

    int opcion;
    do {
        cout << "\n===== MENU PRINCIPAL =====\n"
             << "1. Elegir un equipo y operar\n"
             << "2. Mostrar todos los equipos\n"
             << "3. Salir\n";
        opcion = leerEntero("Opcion: ");
        switch (opcion) {
            case 1: {
                string codigo = leerTexto("Codigo del equipo: ");
                int pos = buscarEquipo(equipos, codigo);
                if (pos == -1) cout << "No existe un equipo con el codigo " << codigo << ".\n";
                else menuOperaciones(equipos[pos]);
                break;
            }
            case 2:
                cout << "\n--- Lista de equipos ---\n";
                for (size_t i = 0; i < equipos.size(); i++) equipos[i].mostrarInformacion();
                break;
            case 3:
                cout << "Saliendo del programa. Hasta luego.\n";
                break;
            default:
                cout << "Opcion no valida.\n";
        }
    } while (opcion != 3);

    return 0;
}
