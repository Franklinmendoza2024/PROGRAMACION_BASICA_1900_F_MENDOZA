/* FERRETERIA CONSTRU-PUMA
GRUPO 1
Franklin Omar Mendoza Sánchez     20241002543
Maynor Adalihd Valladares Avila   20221031998
Henderson Wadel Silva Funez       20231004103
Edras Celin Ramos                 20211020157
Ester Rebeca Palacios Hernandez   20171002844
 */

#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <cmath>
#include <ctime>
#include <fstream>

using namespace std;

// Definicion de vectores de cliente
vector<string> NombresClientes;
vector<string> tiposClientesRegistrados; // Se asigna automaticamente segun unidades compradas
vector<int> edadesClientes;
vector<string> sexosClientes;            // "F" o "M"

// Definicion de vectores para balde de compras / historial de cotizaciones
vector<int> baldeIndiceCliente;
vector<int> baldeCantMartillo;
vector<int> baldeCantDestornillador;
vector<int> baldeCantPala;
vector<int> baldeCantCintaMetrica;
vector<bool> baldeFacturado;

// defincion de los vectores de inventario
vector<string> nombresProductosInventario;
vector<double> preciosProductosInventario;
vector<int> existenciasProductosInventario;

// Vectores para reporte de productos y clientes
vector<string> clientesCompraronMartillo;
vector<string> clientesCompraronDestornillador;
vector<string> clientesCompraronPala;
vector<string> clientesCompraronCintaMetrica;

vector<string> clientesPagaronEfectivo;
vector<double> montosPagadosEfectivo;

// contador y acumulador para reporte de facturacion
int contadorFacturasEmitidas = 0;
double acumuladorVentasTotales = 0.0;

// dia de la semana seleccionado al inicio del programa
string diaSemanaGlobal = "";

// funcion para ayuda de minusculas y mayusculas
string convertirMinusculas(string texto) {
    for (int i = 0; i < (int)texto.length(); i++) {
        if (texto[i] >= 'A' && texto[i] <= 'Z') {
            texto[i] = texto[i] + ('a' - 'A');
        }
    }
    return texto;
}

/* nos ayuda a validar que el nombre ingresado tenga al menos
 una letra y un espacio, ademas de no estar vacio */
bool NombreValido(string nombreCompleto) {
    if (nombreCompleto.empty()) {
        cout << "El nombre no puede estar vacio." << endl;
        return false;
    }
    bool tieneLetra = false;
    bool tieneEspacio = false;
    for (int i = 0; i < (int)nombreCompleto.length(); i++) {
        if ((nombreCompleto[i] >= 'A' && nombreCompleto[i] <= 'Z') ||
            (nombreCompleto[i] >= 'a' && nombreCompleto[i] <= 'z')) {
            tieneLetra = true;
        }
        if (nombreCompleto[i] == ' ') {
            tieneEspacio = true;
        }
    }
    if (!tieneLetra) {
        cout << "El nombre debe contener al menos una letra." << endl;
        return false;
    }
    if (!tieneEspacio) {
        cout << "El nombre debe incluir al menos un espacio (nombre y apellido)." << endl;
        return false;
    }
    return true;
}

// muestra el dia y lo valida
string MenuDiaSemana(int opcionDia) {
    if (opcionDia == 1) return "lunes";
    if (opcionDia == 2) return "martes";
    if (opcionDia == 3) return "miercoles";
    if (opcionDia == 4) return "jueves";
    if (opcionDia == 5) return "viernes";
    if (opcionDia == 6) return "sabado";
    if (opcionDia == 7) return "domingo";
    return "";
}

// obtiene fecha y hora actual de la BIOS en formato dd/mm/aaaa y 24 horas
void obtenerFechaHoraBIOS(string &fechaStr, string &horaStr) {
    time_t ahora = time(0);
    tm *tiempoLocal = localtime(&ahora);

    int dia = tiempoLocal->tm_mday;
    int mes = tiempoLocal->tm_mon + 1;
    int anio = tiempoLocal->tm_year + 1900;

    int hora = tiempoLocal->tm_hour;
    int minuto = tiempoLocal->tm_min;
    int segundo = tiempoLocal->tm_sec;

    string d = (dia < 10 ? "0" : "") + to_string(dia);
    string m = (mes < 10 ? "0" : "") + to_string(mes);
    string a = to_string(anio);

    string h = (hora < 10 ? "0" : "") + to_string(hora);
    string min = (minuto < 10 ? "0" : "") + to_string(minuto);
    string seg = (segundo < 10 ? "0" : "") + to_string(segundo);

    fechaStr = d + "/" + m + "/" + a;
    horaStr = h + ":" + min + ":" + seg;
}

// pushback para añadir productos al inventario base
void inventarioBase() {
    nombresProductosInventario.push_back("Martillo");
    preciosProductosInventario.push_back(50.00);
    existenciasProductosInventario.push_back(150);

    nombresProductosInventario.push_back("Destornillador");
    preciosProductosInventario.push_back(40.00);
    existenciasProductosInventario.push_back(200);

    nombresProductosInventario.push_back("Pala");
    preciosProductosInventario.push_back(100.00);
    existenciasProductosInventario.push_back(80);

    nombresProductosInventario.push_back("Cinta metrica");
    preciosProductosInventario.push_back(30.00);
    existenciasProductosInventario.push_back(120);
}

// muestra el menu principal de la ferreteria
void mostrarMenuPrincipal() {
    cout << endl;
    cout << "======================================================" << endl;
    cout << "        FERRETERIA \"CONSTRU-PUMA\" - SISTEMA BASE      " << endl;
    cout << "======================================================" << endl;
    cout << "  1. Modulo de Clientes" << endl;
    cout << "  2. Modulo de Inventario" << endl;
    cout << "  3. Modulo Balde de Compras" << endl;
    cout << "  4. Modulo de Reportes" << endl;
    cout << "  5. Salir del programa" << endl;
    cout << "------------------------------------------------------" << endl;
    cout << "Seleccione una opcion: ";
}

// muestra el menu de clientes
void mostrarMenuClientes() {
    cout << endl;
    cout << "--- MODULO DE CLIENTES ---" << endl;
    cout << "1. Ingresar cliente" << endl;
    cout << "2. Buscar cliente por nombre" << endl;
    cout << "3. Mostrar todos los clientes" << endl;
    cout << "4. Regresar al menu principal" << endl;
    cout << "Seleccione una opcion: ";
}

// muestra el menu de dias de la semana
void mostrarMenuDiasSemana() {
    cout << "\n--- DIA DE LA SEMANA ---" << endl;
    cout << "1. Lunes" << endl;
    cout << "2. Martes" << endl;
    cout << "3. Miercoles" << endl;
    cout << "4. Jueves" << endl;
    cout << "5. Viernes" << endl;
    cout << "6. Sabado" << endl;
    cout << "7. Domingo" << endl;
    cout << "Seleccione una opcion (1-7): ";
}

// muestra el menu de reportes
void mostrarMenuReportes() {
    cout << endl;
    cout << "--- MODULO DE REPORTES ---" << endl;
    cout << "1. Clientes que compraron por tipo de producto" << endl;
    cout << "2. Clientes que pagaron en efectivo" << endl;
    cout << "3. Resumen general de ventas" << endl;
    cout << "4. Volver al menu principal" << endl;
    cout << "Seleccione una opcion: ";
}

/* el usuario ingresa los datos del cliente y se
 valida que sean correctos, luego se guardan en los vectores correspondientes */
void ingresarCliente() {
    cin.ignore();
    string nombreIngresado;
    cout << "\nIngrese el nombre completo del cliente (Nombre y Apellido): ";
    getline(cin, nombreIngresado);

    while (!NombreValido(nombreIngresado)) {
        cout << "Nombre invalido. Intente nuevamente (Nombre y Apellido): ";
        getline(cin, nombreIngresado);
    }

    // ingresa la edad del cliente y valida que este entre 14 y 90 años
    int edadIngresada = 0;
    cout << "Ingrese la edad del cliente (14 a 90): ";
    cin >> edadIngresada;

    while (edadIngresada < 14 || edadIngresada > 90) {
        cout << "Edad fuera de rango, ingrese una edad valida (entre 14 y 90): ";
        cin >> edadIngresada;
    }

    // ingresa el sexo del cliente y valida que sea F, f, M o m
    string sexoIngresado;
    cout << "Ingrese el sexo del cliente (F para Femenino / M para Masculino): ";
    cin >> sexoIngresado;
    string sexoMin = convertirMinusculas(sexoIngresado);
    while (sexoMin != "f" && sexoMin != "m") {
        cout << "Genero de cliente invalido. Ingrese 'F' para Femenino o 'M' para Masculino: ";
        cin >> sexoIngresado;
        sexoMin = convertirMinusculas(sexoIngresado);
    }

    // Agrega los datos del cliente a los vectores correspondientes
    NombresClientes.push_back(nombreIngresado);
    tiposClientesRegistrados.push_back("Pendiente");
    edadesClientes.push_back(edadIngresada);
    sexosClientes.push_back(sexoMin == "f" ? "F" : "M");

    cout << "\nCliente registrado correctamente. Codigo asignado: "
         << NombresClientes.size() << endl;
}

/* funcion para buscar un cliente por nombre o parte del nombre,
 ignorando mayusculas y minusculas */
void buscarCliente() {
    if (NombresClientes.empty()) {
        cout << "\nNo hay clientes registrados todavia." << endl;
        return;
    }

    cin.ignore();
    string nombreBuscado;
    cout << "\nIngrese el nombre o parte del nombre a buscar: ";
    getline(cin, nombreBuscado);
    string buscadoMin = convertirMinusculas(nombreBuscado);

    bool encontrado = false;
    for (int i = 0; i < (int)NombresClientes.size(); i++) {
        string actualMin = convertirMinusculas(NombresClientes[i]);
        if (actualMin.find(buscadoMin) != string::npos) {
            cout << "\n--- Cliente encontrado (Codigo #" << (i + 1) << ") ---" << endl;
            cout << "Nombre completo : " << NombresClientes[i] << endl;
            cout << "Tipo de cliente : " << tiposClientesRegistrados[i] << endl;
            cout << "Edad            : " << edadesClientes[i] << " años" << endl;
            cout << "Sexo            : " << sexosClientes[i] << endl;
            encontrado = true;
        }
    }

    if (!encontrado) {
        cout << "\nNo se encontro ningun cliente con ese nombre." << endl;
    }
}

// funcion para mostrar todos los clientes registrados en el sistema
void mostrarTodosLosClientes() {
    if (NombresClientes.empty()) {
        cout << "\nNo hay clientes registrados." << endl;
        return;
    }

    cout << "\n--- LISTADO DE CLIENTES REGISTRADOS ---" << endl;
    for (int i = 0; i < (int)NombresClientes.size(); i++) {
        cout << "Codigo " << (i + 1) << ". " << NombresClientes[i]
             << " | Tipo: " << tiposClientesRegistrados[i]
             << " | Edad: " << edadesClientes[i]
             << " | Sexo: " << sexosClientes[i] << endl;
    }
}

// funcion para gestionar el modulo de clientes
void ModuloClientes() {
    int opcionCliente = 0;
    do {
        mostrarMenuClientes();
        cin >> opcionCliente;

        if (opcionCliente == 4) {
            cout << "Regresando al menu principal..." << endl;
            break;
        }

        if (opcionCliente < 1 || opcionCliente > 4) {
            cout << "Opcion no valida. Seleccione una opcion entre 1 y 4." << endl;
            opcionCliente = 0;
            continue;
        }

        switch (opcionCliente) {
            case 1:
                ingresarCliente();
                break;
            case 2:
                buscarCliente();
                break;
            case 3:
                mostrarTodosLosClientes();
                break;
        }
    } while (opcionCliente != 4);
}

// calcula cuanto ya esta reservado en baldes / cotizaciones no facturados para un producto dado
int unidadesReservadasEnBalde(int posProducto) {
    int totalReservado = 0;
    for (int i = 0; i < (int)baldeIndiceCliente.size(); i++) {
        if (!baldeFacturado[i]) {
            if (posProducto == 0) totalReservado += baldeCantMartillo[i];
            else if (posProducto == 1) totalReservado += baldeCantDestornillador[i];
            else if (posProducto == 2) totalReservado += baldeCantPala[i];
            else if (posProducto == 3) totalReservado += baldeCantCintaMetrica[i];
        }
    }
    return totalReservado;
}

// crea un nuevo registro de cotizacion / carrito en el balde de compras para el cliente idx
int crearRegistroBalde(int idxCliente) {
    baldeIndiceCliente.push_back(idxCliente);
    baldeCantMartillo.push_back(0);
    baldeCantDestornillador.push_back(0);
    baldeCantPala.push_back(0);
    baldeCantCintaMetrica.push_back(0);
    baldeFacturado.push_back(false);
    return (int)baldeIndiceCliente.size() - 1;
}

// determina el tipo de cliente segun el total de unidades que lleva
string identificarTipoPorUnidades(int totalUnidades) {
    if (totalUnidades >= 13) return "Empresa";
    if (totalUnidades >= 6) return "Mayorista";
    return "Detalle";
}

// modulo de inventario: muestra productos y permite agregar cotizacion/carrito al balde de compras
void ModuloInventario() {
    cout << endl;
    cout << "======================================================" << endl;
    cout << "          MODULO DE INVENTARIO - CONSTRU-PUMA         " << endl;
    cout << "======================================================" << endl;
    cout << fixed << setprecision(2);
    for (int i = 0; i < (int)nombresProductosInventario.size(); i++) {
        cout << "Codigo " << (i + 1) << ". " << nombresProductosInventario[i]
             << " | Precio: L. " << preciosProductosInventario[i]
             << " | Disponibles: " << existenciasProductosInventario[i] << " unidades" << endl;
    }
    cout << "======================================================" << endl;

    int opcionInv = 0;
    cout << "\nDesea agregar producto a balde de compras? (1 = Si, 2 = No / Volver): ";
    cin >> opcionInv;
    while (opcionInv != 1 && opcionInv != 2) {
        cout << "Error. Ingrese 1 para Si o 2 para No: ";
        cin >> opcionInv;
    }

    if (opcionInv == 2) {
        return;
    }

    if (NombresClientes.empty()) {
        cout << "\nNo hay clientes registrados. Debe registrar al menos un cliente primero." << endl;
        return;
    }

    // Muestra el listado de clientes y solicita el codigo del cliente a elegir
    mostrarTodosLosClientes();
    int totalClientes = (int)NombresClientes.size();
    int codigoCliente = 0;
    cout << "\nIngrese el codigo del cliente que desea elegir para su cotizacion/factura (1 a "
         << totalClientes << "): ";
    cin >> codigoCliente;
    while (codigoCliente < 1 || codigoCliente > totalClientes) {
        cout << "Error. Codigo de cliente invalido. Ingrese un codigo entre 1 y "
             << totalClientes << ": ";
        cin >> codigoCliente;
    }

    int idxCliente = codigoCliente - 1;
    int idxBalde = crearRegistroBalde(idxCliente);

    int agregarMas = 1;
    double subtotalActual = 0.0;

    while (agregarMas == 1) {
        cout << "\n--- PRODUCTOS DISPONIBLES ---" << endl;
        for (int i = 0; i < (int)nombresProductosInventario.size(); i++) {
            int dispReal = existenciasProductosInventario[i] - unidadesReservadasEnBalde(i);
            cout << (i + 1) << ". " << nombresProductosInventario[i]
                 << " | Precio unidad: L. " << preciosProductosInventario[i]
                 << " | Disponibles: " << dispReal << endl;
        }

        int codProd = 0;
        cout << "Ingrese el codigo de producto (1 a 4): ";
        cin >> codProd;
        while (codProd < 1 || codProd > 4) {
            cout << "Error. Codigo de producto invalido (debe ser entre 1 y 4): ";
            cin >> codProd;
        }

        int posProd = codProd - 1;
        int maxDisp = existenciasProductosInventario[posProd] - unidadesReservadasEnBalde(posProd);

        int cantIngresada = 0;
        cout << "Ingrese la cantidad a agregar (Disponible: " << maxDisp << "): ";
        cin >> cantIngresada;
        while (cantIngresada <= 0 || cantIngresada > maxDisp) {
            cout << "Error. Cantidad invalida o sobrepasa las unidades disponibles (" << maxDisp << "). Intente de nuevo: ";
            cin >> cantIngresada;
        }

        if (posProd == 0) baldeCantMartillo[idxBalde] += cantIngresada;
        else if (posProd == 1) baldeCantDestornillador[idxBalde] += cantIngresada;
        else if (posProd == 2) baldeCantPala[idxBalde] += cantIngresada;
        else if (posProd == 3) baldeCantCintaMetrica[idxBalde] += cantIngresada;

        cout << "producto(s) agregado(s) exitosamente" << endl;

        double subProd = cantIngresada * preciosProductosInventario[posProd];
        cout << nombresProductosInventario[posProd]
             << " cant " << cantIngresada
             << " x precio " << preciosProductosInventario[posProd]
             << " = " << subProd << endl;

        subtotalActual = (baldeCantMartillo[idxBalde] * preciosProductosInventario[0]) +
                         (baldeCantDestornillador[idxBalde] * preciosProductosInventario[1]) +
                         (baldeCantPala[idxBalde] * preciosProductosInventario[2]) +
                         (baldeCantCintaMetrica[idxBalde] * preciosProductosInventario[3]);
        cout << "Total acumulado en cotizacion #" << (idxBalde + 1)
             << " (" << NombresClientes[idxCliente] << "): L. " << subtotalActual << endl;

        cout << "\nDesea seguir agregando mas productos? (1 = Si, 2 = No): ";
        cin >> agregarMas;
        while (agregarMas != 1 && agregarMas != 2) {
            cout << "Error. Ingrese 1 para Si o 2 para No: ";
            cin >> agregarMas;
        }
    }

    int totalUnidadesBalde = baldeCantMartillo[idxBalde] + baldeCantDestornillador[idxBalde] +
                            baldeCantPala[idxBalde] + baldeCantCintaMetrica[idxBalde];
    if (totalUnidadesBalde == 0) {
        baldeFacturado[idxBalde] = true;
        cout << "\nNo se agregaron productos. Cotizacion vacia descartada." << endl;
        return;
    }

    cout << "\n[GUARDADO] Cotizacion #" << (idxBalde + 1)
         << " guardada en el balde de compras para " << NombresClientes[idxCliente]
         << " (" << totalUnidadesBalde << " unidades)." << endl;

    int siguientePaso = 0;
    cout << "\nSeleccione siguiente paso:" << endl;
    cout << "1. Volver al menu principal (para agregar mas clientes o cotizaciones)" << endl;
    cout << "2. Ir a pagar (Modulo Facturacion)" << endl;
    cout << "Opcion (1 o 2): ";
    cin >> siguientePaso;
    while (siguientePaso != 1 && siguientePaso != 2) {
        cout << "Error. Ingrese 1 para menu principal o 2 para ir a pagar: ";
        cin >> siguientePaso;
    }

    if (siguientePaso == 2) {
        extern void facturacion(int idxBaldePreseleccionado);
        facturacion(idxBalde);
    }
}

// genera el archivo .txt de la factura emitida usando fstream
void generarArchivoFacturaTXT(int numFactura, string fechaBIOS, string horaBIOS,
                             int codigoCliente, string nombreCliente, int edadCliente, string sexoCliente,
                             string tipoIdentificado, int cantM, int cantD, int cantP, int cantC,
                             double subtotal, double descuentoPct, double montoDescuento,
                             double impuestoISV, double totalPagar, string metodoPago, double cambio) {
    string nombreArchivo = "Factura_" + to_string(numFactura) + ".txt";
    ofstream archivo(nombreArchivo.c_str());
    if (!archivo.is_open()) {
        cout << "No se pudo generar el archivo " << nombreArchivo << endl;
        return;
    }

    archivo << fixed << setprecision(2);
    archivo << "==============================================================" << endl;
    archivo << "              FERRETERIA \"CONSTRU-PUMA\" - FACTURA #" << numFactura << endl;
    archivo << "==============================================================" << endl;
    archivo << "Fecha BIOS: " << fechaBIOS << "   |   Hora BIOS (24h): " << horaBIOS << endl;
    archivo << "Codigo Cliente : " << codigoCliente << endl;
    archivo << "Nombre Cliente : " << nombreCliente << endl;
    archivo << "Edad           : " << edadCliente << " años" << endl;
    archivo << "Sexo           : " << sexoCliente << endl;
    archivo << "Tipo Cliente   : " << tipoIdentificado << endl;
    archivo << "--------------------------------------------------------------" << endl;
    archivo << left << setw(10) << "Codigo"
            << setw(22) << "Producto"
            << setw(15) << "Precio/Uni"
            << setw(10) << "Cantidad"
            << setw(12) << "Total" << endl;
    archivo << "--------------------------------------------------------------" << endl;

    if (cantM > 0) {
        archivo << left << setw(10) << 1
                << setw(22) << nombresProductosInventario[0]
                << setw(15) << preciosProductosInventario[0]
                << setw(10) << cantM
                << setw(12) << (cantM * preciosProductosInventario[0]) << endl;
    }
    if (cantD > 0) {
        archivo << left << setw(10) << 2
                << setw(22) << nombresProductosInventario[1]
                << setw(15) << preciosProductosInventario[1]
                << setw(10) << cantD
                << setw(12) << (cantD * preciosProductosInventario[1]) << endl;
    }
    if (cantP > 0) {
        archivo << left << setw(10) << 3
                << setw(22) << nombresProductosInventario[2]
                << setw(15) << preciosProductosInventario[2]
                << setw(10) << cantP
                << setw(12) << (cantP * preciosProductosInventario[2]) << endl;
    }
    if (cantC > 0) {
        archivo << left << setw(10) << 4
                << setw(22) << nombresProductosInventario[3]
                << setw(15) << preciosProductosInventario[3]
                << setw(10) << cantC
                << setw(12) << (cantC * preciosProductosInventario[3]) << endl;
    }

    archivo << "--------------------------------------------------------------" << endl;
    archivo << "Subtotal       : L. " << subtotal << endl;
    if (descuentoPct > 0.0) {
        archivo << "Descuento (" << descuentoPct << "%): -L. " << montoDescuento << endl;
    }
    archivo << "ISV (15%)      : +L. " << impuestoISV << endl;
    archivo << "Metodo de pago : " << metodoPago << endl;
    if (metodoPago == "Efectivo") {
        archivo << "Cambio         : L. " << cambio << endl;
    }
    archivo << "Total pagado   : L. " << totalPagar << endl;
    archivo << "==============================================================" << endl;
    archivo << "                  Gracias por su compra                       " << endl;
    archivo << "==============================================================" << endl;

    archivo.close();
    cout << "[ARCHIVO GENERADO] Factura guardada en " << nombreArchivo << endl;
}

// muestra las cotizaciones / registros guardados en el carrito o balde de compras
void mostrarHistorialBalde() {
    cout << fixed << setprecision(2);
    cout << "\n--- HISTORIAL DE COTIZACIONES / CARRITO DE COMPRAS ---" << endl;
    for (int i = 0; i < (int)baldeIndiceCliente.size(); i++) {
        int cIdx = baldeIndiceCliente[i];
        int totProd = baldeCantMartillo[i] + baldeCantDestornillador[i] + baldeCantPala[i] + baldeCantCintaMetrica[i];
        double subCot = (baldeCantMartillo[i] * preciosProductosInventario[0]) +
                        (baldeCantDestornillador[i] * preciosProductosInventario[1]) +
                        (baldeCantPala[i] * preciosProductosInventario[2]) +
                        (baldeCantCintaMetrica[i] * preciosProductosInventario[3]);
        cout << "Indice [" << (i + 1) << "] | Cliente: " << NombresClientes[cIdx]
             << " (Cod. " << (cIdx + 1) << ")"
             << " | Unidades: " << totProd
             << " | Subtotal: L. " << subCot
             << " | Estado: " << (baldeFacturado[i] ? "Facturado" : "Pendiente") << endl;
    }
}

// Modulo de facturacion: permite elegir cotizacion por indice, valida tipo por unidades y emite factura
void facturacion(int idxBaldePreseleccionado = -1) {
    if (NombresClientes.empty()) {
        cout << "\n======================================================" << endl;
        cout << "[FACTURACION BLOQUEADA]" << endl;
        cout << "No hay clientes registrados en el sistema." << endl;
        cout << "======================================================" << endl;
        return;
    }

    bool hayPendientes = false;
    for (int i = 0; i < (int)baldeIndiceCliente.size(); i++) {
        int tot = baldeCantMartillo[i] + baldeCantDestornillador[i] + baldeCantPala[i] + baldeCantCintaMetrica[i];
        if (!baldeFacturado[i] && tot > 0) {
            hayPendientes = true;
            break;
        }
    }

    if (!hayPendientes) {
        cout << "\nNo hay cotizaciones pendientes en el balde de compras para facturar." << endl;
        return;
    }

    int idxBalde = -1;
    if (idxBaldePreseleccionado >= 0 &&
        idxBaldePreseleccionado < (int)baldeIndiceCliente.size() &&
        !baldeFacturado[idxBaldePreseleccionado]) {
        idxBalde = idxBaldePreseleccionado;
    } else {
        mostrarHistorialBalde();
        int indiceElegido = 0;
        cout << "\nSeleccione el indice de la cotizacion/carrito a facturar (1 a "
             << baldeIndiceCliente.size() << "): ";
        cin >> indiceElegido;
        while (indiceElegido < 1 || indiceElegido > (int)baldeIndiceCliente.size() || baldeFacturado[indiceElegido - 1]) {
            cout << "Error. Seleccione un indice pendiente valido (1 a "
                 << baldeIndiceCliente.size() << "): ";
            cin >> indiceElegido;
        }
        idxBalde = indiceElegido - 1;
    }

    int idxCliente = baldeIndiceCliente[idxBalde];
    int codigoCliente = idxCliente + 1;
    string nombreCliente = NombresClientes[idxCliente];
    int edadCliente = edadesClientes[idxCliente];
    string sexoCliente = sexosClientes[idxCliente];

    int cantMartillo = baldeCantMartillo[idxBalde];
    int cantDestornillador = baldeCantDestornillador[idxBalde];
    int cantPala = baldeCantPala[idxBalde];
    int cantCintaMetrica = baldeCantCintaMetrica[idxBalde];

    int totalProductosComprados = cantMartillo + cantDestornillador + cantPala + cantCintaMetrica;
    if (totalProductosComprados <= 0) {
        cout << "\nDebe seleccionar al menos 1 producto con cantidad mayor a 0 para facturar." << endl;
        return;
    }

    // valida que no exceda existencias del inventario
    if (cantMartillo > existenciasProductosInventario[0] ||
        cantDestornillador > existenciasProductosInventario[1] ||
        cantPala > existenciasProductosInventario[2] ||
        cantCintaMetrica > existenciasProductosInventario[3]) {
        cout << "\nError: la cantidad solicitada excede las existencias disponibles en inventario." << endl;
        return;
    }

    // identifica el tipo de cliente segun las unidades llevadas
    string tipoIdentificado = identificarTipoPorUnidades(totalProductosComprados);
    tiposClientesRegistrados[idxCliente] = tipoIdentificado;

    cout << "\n--- MODULO DE FACTURACION ---" << endl;
    if (tipoIdentificado == "Detalle") {
        cout << "Cliente identificado como detalles" << endl;
    } else if (tipoIdentificado == "Mayorista") {
        cout << "Cliente identificado como mayorista" << endl;
    } else {
        cout << "Cliente identificado como empresa" << endl;
    }

    double subtotal = (cantMartillo * preciosProductosInventario[0]) +
                      (cantDestornillador * preciosProductosInventario[1]) +
                      (cantPala * preciosProductosInventario[2]) +
                      (cantCintaMetrica * preciosProductosInventario[3]);

    cout << fixed << setprecision(2);
    cout << "Subtotal a cancelar: L. " << subtotal << endl;

    // solicita metodo de pago (sin estado aprobado/rechazada en credito)
    int tipoPago = 0;
    string marcaTarjeta = "";
    string nombreMetodoPago = "";

    cout << "\n--- METODOS DE PAGO ---" << endl;
    cout << "1. Efectivo" << endl;
    cout << "2. Tarjeta de credito" << endl;
    cout << "3. Tarjeta de debito" << endl;
    cout << "Seleccione metodo de pago (1-3): ";
    cin >> tipoPago;

    while (tipoPago < 1 || tipoPago > 3) {
        cout << "Metodo de pago invalido. Seleccione 1, 2 o 3: ";
        cin >> tipoPago;
    }

    if (tipoPago == 1) {
        nombreMetodoPago = "Efectivo";
    } else if (tipoPago == 2) {
        nombreMetodoPago = "Tarjeta de credito";
        cout << "Ingrese la marca de la tarjeta de credito (Visa / Mastercard): ";
        cin >> marcaTarjeta;
        string marcaMin = convertirMinusculas(marcaTarjeta);
        while (marcaMin != "visa" && marcaMin != "mastercard") {
            cout << "Marca no valida. Solo se aceptan tarjetas Visa o Mastercard: ";
            cin >> marcaTarjeta;
            marcaMin = convertirMinusculas(marcaTarjeta);
        }
        marcaTarjeta = (marcaMin == "visa" ? "Visa" : "Mastercard");
        nombreMetodoPago = "Tarjeta de credito (" + marcaTarjeta + ")";
    } else if (tipoPago == 3) {
        if (tipoIdentificado != "Mayorista") {
            cout << "\nLa tarjeta de debito solo se acepta para clientes de tipo Mayorista (6 a 12 unidades). Compra cancelada." << endl;
            return;
        }
        nombreMetodoPago = "Tarjeta de debito";
    }

    // calculo de descuentos y muestra unicamente los que aplican
    double descuento = 0.0;
    cout << "\n--- DESCUENTOS APLICADOS ---" << endl;
    bool huboDescuento = false;

    // Detalle (1 a 5 unidades): 2% miercoles o viernes con Cinta metrica
    if (tipoIdentificado == "Detalle" && totalProductosComprados >= 1 && totalProductosComprados <= 5) {
        if ((diaSemanaGlobal == "miercoles" || diaSemanaGlobal == "viernes") && cantCintaMetrica > 0) {
            descuento += 2.0;
            huboDescuento = true;
            cout << "+2% Detalle (" << diaSemanaGlobal << " con Cinta metrica)" << endl;
        }
    }

    // Mayorista (6 a 12 unidades): 4% sabado o domingo con Martillo o Destornillador
    if (tipoIdentificado == "Mayorista" && totalProductosComprados >= 6 && totalProductosComprados <= 12) {
        if ((diaSemanaGlobal == "sabado" || diaSemanaGlobal == "domingo") && (cantMartillo > 0 || cantDestornillador > 0)) {
            descuento += 4.0;
            huboDescuento = true;
            cout << "+4% Mayorista (fin de semana con Martillo o Destornillador)" << endl;
        }
    }

    // Empresa (13 o mas unidades): 8% lunes con tarjeta de credito VISA
    if (tipoIdentificado == "Empresa" && totalProductosComprados >= 13) {
        if (diaSemanaGlobal == "lunes" && tipoPago == 2 && marcaTarjeta == "Visa") {
            descuento += 8.0;
            huboDescuento = true;
            cout << "+8% Empresa (lunes con tarjeta de credito VISA)" << endl;
        }
    }

    // Adulto mayor (> 60 años): 6% adicional
    if (edadCliente > 60) {
        descuento += 6.0;
        huboDescuento = true;
        cout << "+6% Adulto mayor (edad: " << edadCliente << " años)" << endl;
    }

    // Mujer (F) en fin de semana (sabado/domingo) con pago en efectivo: 6% adicional
    if (sexoCliente == "F" && (diaSemanaGlobal == "sabado" || diaSemanaGlobal == "domingo") && tipoPago == 1) {
        descuento += 6.0;
        huboDescuento = true;
        cout << "+6% Mujer en fin de semana con pago en efectivo" << endl;
    }

    if (!huboDescuento) {
        cout << "No aplicaron descuentos en esta compra." << endl;
    }

    double montoDescuento = subtotal * (descuento / 100.0);
    double subtotalConDescuento = subtotal - montoDescuento;
    double impuestoISV = subtotalConDescuento * 0.15;
    double totalPagar = subtotalConDescuento + impuestoISV;

    if (totalPagar < 0.0) {
        totalPagar = 0.0;
    }

    // confirmacion de compra segun metodo de pago y calculo de cambio si aplica
    double cambio = 0.0;
    if (tipoPago == 1) {
        double montoRecibido = -1.0;
        cout << "\nTotal a pagar: L. " << totalPagar << endl;
        cout << "Ingrese monto recibido en efectivo: L. ";
        cin >> montoRecibido;
        while (montoRecibido < totalPagar) {
            cout << "El efectivo recibido es insuficiente. Debe ser mayor o igual a L. "
                 << totalPagar << ". Ingrese nuevamente: L. ";
            cin >> montoRecibido;
        }
        cambio = montoRecibido - totalPagar;
        if (cambio < 0.0) {
            cambio = 0.0;
        }
        clientesPagaronEfectivo.push_back(nombreCliente);
        montosPagadosEfectivo.push_back(totalPagar);
    } else if (tipoPago == 2) {
        double montoTarjeta = -1.0;
        cout << "\nTotal a pagar: L. " << totalPagar << endl;
        cout << "Ingrese el monto exacto a cargar a tarjeta " << marcaTarjeta << ": L. ";
        cin >> montoTarjeta;
        while (fabs(montoTarjeta - totalPagar) > 0.009) {
            cout << "El monto ingresado no coincide con el total a pagar (L. "
                 << totalPagar << "). Ingrese nuevamente: L. ";
            cin >> montoTarjeta;
        }
        cout << "Compra confirmada con tarjeta " << marcaTarjeta << "." << endl;
    } else if (tipoPago == 3) {
        cout << "\nTotal a pagar: L. " << totalPagar << endl;
        cout << "Compra confirmada con tarjeta de debito." << endl;
    }

    // actualiza inventario, marca cotizacion como facturada y registra reportes
    existenciasProductosInventario[0] -= cantMartillo;
    existenciasProductosInventario[1] -= cantDestornillador;
    existenciasProductosInventario[2] -= cantPala;
    existenciasProductosInventario[3] -= cantCintaMetrica;
    baldeFacturado[idxBalde] = true;

    if (cantMartillo > 0) clientesCompraronMartillo.push_back(nombreCliente);
    if (cantDestornillador > 0) clientesCompraronDestornillador.push_back(nombreCliente);
    if (cantPala > 0) clientesCompraronPala.push_back(nombreCliente);
    if (cantCintaMetrica > 0) clientesCompraronCintaMetrica.push_back(nombreCliente);

    contadorFacturasEmitidas++;
    acumuladorVentasTotales += totalPagar;

    string fechaBIOS = "";
    string horaBIOS = "";
    obtenerFechaHoraBIOS(fechaBIOS, horaBIOS);

    // impresion de la factura completa en consola (formato tabla)
    cout << "\n==============================================================" << endl;
    cout << "               FACTURA - FERRETERIA \"CONSTRU-PUMA\"          " << endl;
    cout << "==============================================================" << endl;
    cout << "Fecha BIOS     : " << fechaBIOS << " | Hora BIOS (24h): " << horaBIOS << endl;
    cout << "Codigo Cliente : " << codigoCliente << endl;
    cout << "Nombre Cliente : " << nombreCliente << endl;
    cout << "Edad           : " << edadCliente << " años" << endl;
    cout << "Sexo           : " << sexoCliente << endl;
    cout << "Tipo Cliente   : " << tipoIdentificado << endl;
    cout << "--------------------------------------------------------------" << endl;
    cout << left << setw(10) << "Codigo"
         << setw(22) << "Producto"
         << setw(15) << "Precio/Uni"
         << setw(10) << "Cantidad"
         << setw(12) << "Total" << endl;
    cout << "--------------------------------------------------------------" << endl;

    if (cantMartillo > 0) {
        cout << left << setw(10) << 1
             << setw(22) << nombresProductosInventario[0]
             << setw(15) << preciosProductosInventario[0]
             << setw(10) << cantMartillo
             << setw(12) << (cantMartillo * preciosProductosInventario[0]) << endl;
    }
    if (cantDestornillador > 0) {
        cout << left << setw(10) << 2
             << setw(22) << nombresProductosInventario[1]
             << setw(15) << preciosProductosInventario[1]
             << setw(10) << cantDestornillador
             << setw(12) << (cantDestornillador * preciosProductosInventario[1]) << endl;
    }
    if (cantPala > 0) {
        cout << left << setw(10) << 3
             << setw(22) << nombresProductosInventario[2]
             << setw(15) << preciosProductosInventario[2]
             << setw(10) << cantPala
             << setw(12) << (cantPala * preciosProductosInventario[2]) << endl;
    }
    if (cantCintaMetrica > 0) {
        cout << left << setw(10) << 4
             << setw(22) << nombresProductosInventario[3]
             << setw(15) << preciosProductosInventario[3]
             << setw(10) << cantCintaMetrica
             << setw(12) << (cantCintaMetrica * preciosProductosInventario[3]) << endl;
    }

    cout << "--------------------------------------------------------------" << endl;
    cout << "Subtotal       : L. " << subtotal << endl;
    if (descuento > 0.0) {
        cout << "Descuento (" << descuento << "%): -L. " << montoDescuento << endl;
    }
    cout << "ISV (15%)      : +L. " << impuestoISV << endl;
    cout << "Metodo de pago : " << nombreMetodoPago << endl;
    if (tipoPago == 1) {
        cout << "Cambio         : L. " << cambio << endl;
    }
    cout << "Total pagado   : L. " << totalPagar << endl;
    cout << "==============================================================" << endl;

    generarArchivoFacturaTXT(contadorFacturasEmitidas, fechaBIOS, horaBIOS,
                           codigoCliente, nombreCliente, edadCliente, sexoCliente,
                           tipoIdentificado, cantMartillo, cantDestornillador,
                           cantPala, cantCintaMetrica, subtotal, descuento,
                           montoDescuento, impuestoISV, totalPagar, nombreMetodoPago, cambio);

    cout << "\nGracias por su compra" << endl;
}

// modulo para revisar o facturar cotizaciones guardadas en el balde de compras
void ModuloBaldeCompras() {
    if (baldeIndiceCliente.empty()) {
        cout << "\nEl balde de compras / historial de cotizaciones esta vacio." << endl;
        return;
    }

    mostrarHistorialBalde();

    int opcionBalde = 0;
    cout << "\nDesea facturar una cotizacion/carrito por indice? (1 = Si, 2 = No / Volver): ";
    cin >> opcionBalde;
    while (opcionBalde != 1 && opcionBalde != 2) {
        cout << "Error. Ingrese 1 para Si o 2 para No: ";
        cin >> opcionBalde;
    }

    if (opcionBalde == 1) {
        facturacion(-1);
    }
}

// MODULO 4: REPORTES (en formato tabla y con exportacion .txt en resumen general)

void reporteClientesPorProducto() {
    cout << "\n--- REPORTE: CLIENTES POR TIPO DE PRODUCTO ---" << endl;
    cout << left << setw(20) << "Producto" << setw(35) << "Cliente" << endl;
    cout << "-------------------------------------------------------" << endl;

    if (clientesCompraronMartillo.empty()) {
        cout << left << setw(20) << "Martillo" << setw(35) << "(Ningun cliente)" << endl;
    } else {
        for (int i = 0; i < (int)clientesCompraronMartillo.size(); i++) {
            cout << left << setw(20) << "Martillo" << setw(35) << clientesCompraronMartillo[i] << endl;
        }
    }

    if (clientesCompraronDestornillador.empty()) {
        cout << left << setw(20) << "Destornillador" << setw(35) << "(Ningun cliente)" << endl;
    } else {
        for (int i = 0; i < (int)clientesCompraronDestornillador.size(); i++) {
            cout << left << setw(20) << "Destornillador" << setw(35) << clientesCompraronDestornillador[i] << endl;
        }
    }

    if (clientesCompraronPala.empty()) {
        cout << left << setw(20) << "Pala" << setw(35) << "(Ningun cliente)" << endl;
    } else {
        for (int i = 0; i < (int)clientesCompraronPala.size(); i++) {
            cout << left << setw(20) << "Pala" << setw(35) << clientesCompraronPala[i] << endl;
        }
    }

    if (clientesCompraronCintaMetrica.empty()) {
        cout << left << setw(20) << "Cinta metrica" << setw(35) << "(Ningun cliente)" << endl;
    } else {
        for (int i = 0; i < (int)clientesCompraronCintaMetrica.size(); i++) {
            cout << left << setw(20) << "Cinta metrica" << setw(35) << clientesCompraronCintaMetrica[i] << endl;
        }
    }
}

void reporteClientesEfectivo() {
    cout << "\n--- REPORTE: CLIENTES QUE PAGARON EN EFECTIVO ---" << endl;
    cout << fixed << setprecision(2);
    if (clientesPagaronEfectivo.empty()) {
        cout << "  (No hay compras registradas en efectivo)" << endl;
        return;
    }
    cout << left << setw(8) << "N°" << setw(28) << "Cliente" << setw(15) << "Monto (L.)" << endl;
    cout << "---------------------------------------------------" << endl;
    for (int i = 0; i < (int)clientesPagaronEfectivo.size(); i++) {
        cout << left << setw(8) << (i + 1)
             << setw(28) << clientesPagaronEfectivo[i]
             << setw(15) << montosPagadosEfectivo[i] << endl;
    }
}

void reporteResumenGeneral() {
    cout << fixed << setprecision(2);
    cout << "\n--- RESUMEN GENERAL DE FACTURACION ---" << endl;
    cout << left << setw(34) << "Concepto" << setw(20) << "Valor" << endl;
    cout << "------------------------------------------------------" << endl;
    cout << left << setw(34) << "Total de clientes registrados" << setw(20) << NombresClientes.size() << endl;
    cout << left << setw(34) << "Total de facturas emitidas" << setw(20) << contadorFacturasEmitidas << endl;
    cout << left << setw(34) << "Acumulado de ventas (L.)" << setw(20) << acumuladorVentasTotales << endl;
    cout << "------------------------------------------------------" << endl;

    string fechaBIOS = "";
    string horaBIOS = "";
    obtenerFechaHoraBIOS(fechaBIOS, horaBIOS);

    ofstream archivoResumen("Resumen_General_Ventas.txt");
    if (archivoResumen.is_open()) {
        archivoResumen << fixed << setprecision(2);
        archivoResumen << "======================================================" << endl;
        archivoResumen << "       RESUMEN GENERAL DE VENTAS - CONSTRU-PUMA     " << endl;
        archivoResumen << "======================================================" << endl;
        archivoResumen << "Fecha BIOS: " << fechaBIOS << " | Hora BIOS (24h): " << horaBIOS << endl;
        archivoResumen << "------------------------------------------------------" << endl;
        archivoResumen << left << setw(34) << "Concepto" << setw(20) << "Valor" << endl;
        archivoResumen << "------------------------------------------------------" << endl;
        archivoResumen << left << setw(34) << "Total de clientes registrados" << setw(20) << NombresClientes.size() << endl;
        archivoResumen << left << setw(34) << "Total de facturas emitidas" << setw(20) << contadorFacturasEmitidas << endl;
        archivoResumen << left << setw(34) << "Acumulado de ventas (L.)" << setw(20) << acumuladorVentasTotales << endl;
        archivoResumen << "======================================================" << endl;
        archivoResumen.close();
        cout << "[ARCHIVO GENERADO] Resumen guardado en Resumen_General_Ventas.txt" << endl;
    }
}

void ModuloReportes() {
    if (contadorFacturasEmitidas <= 0) {
        cout << "\n======================================================" << endl;
        cout << "ALERTA - REPORTES NO DISPONIBLES" << endl;
        cout << "Aun no se ha realizado ninguna compra en el sistema." << endl;
        cout << "Debe emitir al menos una factura para ver los reportes." << endl;
        cout << "======================================================" << endl;
        return;
    }

    int opcionReporte = 0;
    do {
        mostrarMenuReportes();
        cin >> opcionReporte;

        if (opcionReporte == 4) {
            cout << "Volviendo al menu principal..." << endl;
            break;
        }

        if (opcionReporte < 1 || opcionReporte > 4) {
            cout << "Opcion no valida. Seleccione una opcion entre 1 y 4." << endl;
            opcionReporte = 0;
            continue;
        }

        switch (opcionReporte) {
            case 1:
                reporteClientesPorProducto();
                break;
            case 2:
                reporteClientesEfectivo();
                break;
            case 3:
                reporteResumenGeneral();
                break;
        }
    } while (opcionReporte != 4);
}

// funcion para iniciar el programa
int main() {
    inventarioBase();

    int opcionDia = 0;
    mostrarMenuDiasSemana();
    cin >> opcionDia;
    diaSemanaGlobal = MenuDiaSemana(opcionDia);
    while (diaSemanaGlobal == "") {
        cout << "Error. Dia invalido (menor que 1 o mayor que 7). Ingrese 1 a 7: ";
        cin >> opcionDia;
        diaSemanaGlobal = MenuDiaSemana(opcionDia);
    }

    int opcionPrincipal = 0;
    do {
        mostrarMenuPrincipal();
        cin >> opcionPrincipal;

        if (opcionPrincipal < 1 || opcionPrincipal > 5) {
            cout << "\nOpcion no valida. Ingrese una opcion entre 1 y 5." << endl;
            opcionPrincipal = 0;
            continue;
        }

        switch (opcionPrincipal) {
            case 1:
                ModuloClientes();
                break;
            case 2:
                ModuloInventario();
                break;
            case 3:
                ModuloBaldeCompras();
                break;
            case 4:
                ModuloReportes();
                break;
            case 5:
                cout << "\nGracias por utilizar el sistema de FERRETERIA \"CONSTRU-PUMA\"." << endl;
                break;
        }
    } while (opcionPrincipal != 5);

    return 0;
}