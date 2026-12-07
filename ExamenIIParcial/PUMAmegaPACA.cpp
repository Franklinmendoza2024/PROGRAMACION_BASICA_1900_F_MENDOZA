/*
  UNIVERSIDAD NACIONAL AUTÓNOMA DE HONDURAS
  FACULTAD DE CIENCIAS ECONÓMICAS
  DEPARTAMENTO DE INFORMÁTICA ADMINISTRATIVA
 
  EXAMEN II PARCIAL
  FRANKLIN OMAR MENDOZA SANCHEZ
  20241002543

  No se agregaron matrices, en el pdf lo solicita, dado que el
  tema de matrices no se vio en clase y no estoy familiarizado 
  con las matrices se dejo solamente con vectores y funciones
*/
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <fstream>
#include <cmath>
#include <ctime>
#include <windows.h>

using namespace std;

// valores que ayudan a calcular el total de la factura y el total en USD
const double TASA_USD = 26.42;
const double TASA_ISV = 0.15;
const double RECARGO_TARJETA = 0.03;
const double COMISION_ACH = 40.00;

// ============================================================================
// VECTORES DEL SISTEMA (SIN MATRICES)
// ============================================================================

// vectores de productos, su código, categoría, nombre, precio, inventario y puntos por producto
vector<int> codigosProd;
vector<string> categoriasProd;
vector<string> nombresProd;
vector<double> preciosProd;
vector<int> inventarioProd;
vector<int> puntosProd;

// Acumuladores por producto
// ayudan a calcular las estadísticas de ventas por producto
vector<int> unidadesVendidasProd;
vector<double> ingresoBrutoProd;
vector<double> descuentoAcumuladoProd;
vector<int> puntosGeneradosProd;

// Categorías y vectores paralelos por categoría:
// usado para el reporte de estadísticas y para calcular descuentos por categoría
vector<string> listaCategorias = {
    "Ropa Casual",
    "Ropa de Oficina",
    "Calzado",
    "Accesorios"
};

// aqui se almacenan las unidades vendidas, ganancia y descuento por categoría
vector<int> unidadesCategoria = {0, 0, 0, 0};
vector<double> gananciaCategoria = {0.0, 0.0, 0.0, 0.0};
vector<double> descuentoCategoria = {0.0, 0.0, 0.0, 0.0};

// Vectores de historial de ventas (una posición por factura emitida)
vector<double> ventasSubtotal;
vector<double> ventasDescuentos;
vector<double> ventasCanjeLps;
vector<double> ventasISV;
vector<double> ventasTotalLps;
vector<double> ventasTotalUsd;
vector<int> ventasPuntosGanados;
vector<int> ventasPuntosCanjeados;
vector<double> ventasRecargoTarjeta;
vector<int> ventasMetodoPago;

// Vector de indicadores del día (14 elementos correspondientes a las 14 estadísticas)
vector<double> indicadoresDia(14, 0.0);

// Nombres y montos acumulados por tipo de descuento aplicado (solo > 0.0 se muestran)
vector<string> conceptosDescuento = {
    "Tipo de cliente",
    "Género",
    "Cantidad > 3 und. por producto",
    "Combos de prendas",
    "Edad (>= 60 años)",
    "Monto de compra",
    "Variedad de categorías (>= 3)",
    "Canje de puntos"
};
vector<double> descuentosDiaConcepto(8, 0.0);

// Datos de clientes y métodos de pago
vector<string> nombresClientes;
vector<int> edadesClientes;
vector<string> generosClientes;
vector<string> tiposClientes;
vector<int> contadorMetodoPago = {0, 0, 0}; // 0: Efectivo, 1: Transferencia, 2: Tarjeta

// Totales acumulados globales del día (para el reporte final)
double totalDescuentosGlobal = 0.0;
double totalDescuentosFinancierosGlobal = 0.0;
double totalISVGlobal = 0.0;
double totalVendidoLpsGlobal = 0.0;
double totalVendidoUsdGlobal = 0.0;
int totalPuntosGeneradosGlobal = 0;
int totalPuntosCanjeadosGlobal = 0;
double totalRecargosTarjetaGlobal = 0.0;

// Declaraciones adelantadas
void ingresarDatosCliente(string &nombre, int &edad, string &genero);
void facturarCliente(
    string nombreCliente,
    int edad,
    string genero,
    int tipoCliente,
    string nombreTipo,
    const vector<int> &carritoCantidades
);

// Configura la consola de Windows para mostrar y leer correctamente la 'ñ', tildes y símbolos
void configurarConsolaUTF8() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
}

// Limpia el estado de cin si el usuario ingresa caracteres no numéricos
void limpiarEntradaInvalida() {
    if (cin.fail()) {
        cin.clear();
        string basura;
        getline(cin, basura);
    }
}

// Convierte un string a minúsculas para comparaciones y validaciones
string convertirMinusculas(string texto) {
    for (int i = 0; i < (int)texto.length(); i++) {
        if (texto[i] >= 'A' && texto[i] <= 'Z') {
            texto[i] = texto[i] + ('a' - 'A');
        }
    }
    return texto;
}

// Valida que el nombre ingresado tenga al menos una letra y un espacio
bool NombreValido(string nombreCompleto) {
    if (nombreCompleto.empty()) {
        cout << "El nombre no puede estar vacío." << endl;
        return false;
    }
    bool tieneLetra = false;
    bool tieneEspacio = false;
    for (int i = 0; i < (int)nombreCompleto.length(); i++) {
        if ((nombreCompleto[i] >= 'A' && nombreCompleto[i] <= 'Z') ||
            (nombreCompleto[i] >= 'a' && nombreCompleto[i] <= 'z') ||
            nombreCompleto[i] == 'ñ' || nombreCompleto[i] == 'Ñ') {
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

// Obtiene fecha y hora actual del sistema en formato dd/mm/aaaa y 24 horas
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

// Carga los 12 productos de PUMA MEGAPACA en vectores
void inventarioBase() {
    // cods = codigo de producto
    int cods[12]   = {101, 102, 103, 201, 202, 203, 301, 302, 303, 401, 402, 403};
    string cats[12] = {
        "Ropa Casual", "Ropa Casual", "Ropa Casual",
        "Ropa de Oficina", "Ropa de Oficina", "Ropa de Oficina",
        "Calzado", "Calzado", "Calzado",
        "Accesorios", "Accesorios", "Accesorios"
    };

    // noms = nombre de producto
    string noms[12] = {
        "Camiseta básica", "Jeans clásico", "Sudadera",
        "Camisa formal", "Pantalón de vestir", "Blazer",
        "Tenis deportivos", "Zapatos formales", "Sandalias",
        "Cinturón", "Gorra", "Bolso"
    };

    // precs = precio de producto
    double precs[12] = {180.0, 450.0, 520.0, 650.0, 750.0, 1200.0, 980.0, 1100.0, 420.0, 220.0, 160.0, 850.0};
    // invs = inventario inicial
    int invs[12]     = {40, 30, 20, 18, 15, 10, 16, 12, 25, 35, 30, 14};
    // pts = puntos por producto
    int pts[12]      = {10, 25, 30, 40, 45, 70, 60, 65, 20, 12, 8, 50};

    // ciclo para llenar los vectores de productos y sus acumuladores
    // push_back agrega elementos al final del vector
    for (int i = 0; i < 12; i++) {
        codigosProd.push_back(cods[i]);
        categoriasProd.push_back(cats[i]);
        nombresProd.push_back(noms[i]);
        preciosProd.push_back(precs[i]);
        inventarioProd.push_back(invs[i]);
        puntosProd.push_back(pts[i]);

        unidadesVendidasProd.push_back(0);
        ingresoBrutoProd.push_back(0.0);
        descuentoAcumuladoProd.push_back(0.0);
        puntosGeneradosProd.push_back(0);
    }
}

/* Identifica el tipo de cliente según el total de unidades compradas
 (1-5 Regular, 6-12 Premium, mas de 13 Mayorista)*/
int identificarTipoPorUnidades(int totalUnidades, string &nombreTipo) {
    if (totalUnidades >= 13) {
        nombreTipo = "Mayorista";
        return 3;
    }
    if (totalUnidades >= 6) {
        nombreTipo = "Premium";
        return 2;
    }
    nombreTipo = "Regular";
    return 1;
}

// Muestra el menú principal del sistema
void mostrarMenuPrincipal() {
    cout << endl;
    cout << "+------------------------------------------------------+\n";
    cout << "|          TIENDA DE ROPA \"PUMA MEGAPACA\"              |\n";
    cout << "+------------------------------------------------------+\n";
    cout << "| 1. Registrar cliente                                 |\n";
    cout << "| 2. Ver inventario actual                             |\n";
    cout << "| 3. Reportes de ventas                                |\n";
    cout << "| 4. Salir del programa                                |\n";
    cout << "+------------------------------------------------------+\n";
    cout << "Seleccione una opción: ";
}

// Busca un producto por su código en el vector codigosProd
int buscarProductoPorCodigo(int codigoBuscado) {
    for (int i = 0; i < (int)codigosProd.size(); i++) {
        if (codigosProd[i] == codigoBuscado) {
            return i;
        }
    }
    return -1;
}

// Busca el índice de categoría en listaCategorias
int buscarIndiceCategoria(string nombreCat) {
    for (int i = 0; i < (int)listaCategorias.size(); i++) {
        if (listaCategorias[i] == nombreCat) {
            return i;
        }
    }
    return -1;
}

// Muestra el menú de productos con formato de tabla y fila 0 para regresar
void mostrarMenuProductos() {
    cout << fixed << setprecision(2);
    cout << "\n+--------+-------------------+----------------------+-------------+------------+--------+\n";
    cout << "| CODIGO |     CATEGORIA     |       PRODUCTO       | PRECIO (L.) | INVENTARIO | PUNTOS |\n";
    cout << "+--------+-------------------+----------------------+-------------+------------+--------+\n";
    for (int i = 0; i < (int)codigosProd.size(); i++) {
        string invTexto = (inventarioProd[i] == 0) ? "AGOTADO" : to_string(inventarioProd[i]);
        cout << "| " << setw(7) << left << codigosProd[i]
             << "| " << setw(18) << left << categoriasProd[i]
             << "| " << setw(21) << left << nombresProd[i]
             << "| L. " << setw(9) << left << preciosProd[i]
             << "| " << setw(11) << left << invTexto
             << "| " << setw(7) << left << puntosProd[i] << "|\n";
        cout << "+--------+-------------------+----------------------+-------------+------------+--------+\n";
    }
    cout << "| " << setw(7) << left << 0
         << "| " << setw(18) << left << "Regresar"
         << "| " << setw(21) << left << "Regresar a menú ant."
         << "| " << setw(12) << left << "-"
         << "| " << setw(11) << left << "-"
         << "| " << setw(7) << left << "-" << "|\n";
    cout << "+--------+-------------------+----------------------+-------------+------------+--------+\n";
}

// Solicita y valida los datos de un cliente
void ingresarDatosCliente(string &nombre, int &edad, string &genero) {
    cin.ignore();
    cout << "\nIngrese el nombre completo del cliente (Nombre y Apellido): ";
    getline(cin, nombre);
    while (!NombreValido(nombre)) {
        cout << "Nombre inválido. Intente nuevamente (Nombre y Apellido): ";
        getline(cin, nombre);
    }

    cout << "Ingrese la edad del cliente (14 a 90): ";
    cin >> edad;
    limpiarEntradaInvalida();
    while (edad < 14 || edad > 90) {
        cout << "Edad inválida. Ingrese una edad entre 14 y 90: ";
        cin >> edad;
        limpiarEntradaInvalida();
    }

    string genIngresado;
    cout << "Ingrese el género del cliente (F para Femenino / M para Masculino): ";
    cin >> genIngresado;
    string genMin = convertirMinusculas(genIngresado);
    while (genMin != "f" && genMin != "m") {
        cout << "Género inválido. Ingrese 'F' para Femenino o 'M' para Masculino: ";
        cin >> genIngresado;
        genMin = convertirMinusculas(genIngresado);
    }
    genero = (genMin == "f") ? "F" : "M";
}

// Permite al cliente seleccionar productos por código y 0 para regresar al menú anterior
void registrarCompraCliente(vector<int> &carritoCantidades) {
    carritoCantidades.assign(codigosProd.size(), 0);
    char agregarMas = 'S';

    do {
        mostrarMenuProductos();
        int codigoProd = 0;
        cout << "Ingrese el código del producto (o 0 para regresar al menú anterior): ";
        cin >> codigoProd;
        limpiarEntradaInvalida();

        if (codigoProd == 0) {
            cout << "Regresando al menú anterior..." << endl;
            break;
        }

        int idx = buscarProductoPorCodigo(codigoProd);
        if (idx == -1) {
            cout << "Código no encontrado en el catálogo." << endl;
        } else if (inventarioProd[idx] <= 0) {
            cout << "Producto agotado" << endl;
        } else {
            int cantidad = 0;
            cout << "Producto seleccionado: " << nombresProd[idx]
                 << " (Disponible: " << inventarioProd[idx] << ") | Cantidad (o 0 para cancelar): ";
            cin >> cantidad;
            limpiarEntradaInvalida();

            if (cantidad == 0) {
                cout << "Selección de producto cancelada." << endl;
            } else if (cantidad < 0) {
                cout << "La cantidad debe ser mayor que cero." << endl;
            } else if (cantidad > inventarioProd[idx]) {
                cout << "Stock insuficiente" << endl;
            } else {
                carritoCantidades[idx] += cantidad;
                inventarioProd[idx] -= cantidad;
                cout << "Agregado al carrito: " << cantidad << " x " << nombresProd[idx] << "." << endl;
                if (inventarioProd[idx] == 0) {
                    cout << "Producto agotado" << endl;
                }
            }
        }

        cout << "¿Desea agregar otro producto? (S/N): ";
        cin >> agregarMas;
        agregarMas = toupper(agregarMas);
        while (agregarMas != 'S' && agregarMas != 'N') {
            cout << "Entrada inválida. Ingrese 'S' para Sí o 'N' para No: ";
            cin >> agregarMas;
            agregarMas = toupper(agregarMas);
        }
    } while (agregarMas == 'S');
}

// Sección de inventario: muestra tabla con 0 para regresar, permite 1=Sí / 2=No y envía a facturación/pago
void ModuloInventario() {
    mostrarMenuProductos();

    int opcionAgregar = 0;
    cout << "\n¿Desea agregar producto al carrito? (1 = Sí / 2 = No / 0 = Regresar al menú anterior): ";
    cin >> opcionAgregar;
    limpiarEntradaInvalida();
    while (opcionAgregar != 0 && opcionAgregar != 1 && opcionAgregar != 2) {
        cout << "Opción inválida. Ingrese 1 para Sí, 2 para No o 0 para regresar: ";
        cin >> opcionAgregar;
        limpiarEntradaInvalida();
    }

    if (opcionAgregar == 0 || opcionAgregar == 2) {
        cout << "Regresando al menú anterior..." << endl;
        return;
    }

    vector<int> carritoTemp(codigosProd.size(), 0);
    char continuarAgregando = 'S';

    do {
        mostrarMenuProductos();
        int codigoProd = 0;
        cout << "Ingrese el código del producto (o 0 para regresar al menú anterior): ";
        cin >> codigoProd;
        limpiarEntradaInvalida();

        if (codigoProd == 0) {
            cout << "Regresando al menú anterior..." << endl;
            break;
        }

        int idx = buscarProductoPorCodigo(codigoProd);
        if (idx == -1) {
            cout << "Código no encontrado en el catálogo." << endl;
        } else if (inventarioProd[idx] <= 0) {
            cout << "Producto agotado" << endl;
        } else {
            int cantidad = 0;
            cout << "Producto seleccionado: " << nombresProd[idx]
                 << " (Disponible: " << inventarioProd[idx] << ") | Cantidad (o 0 para cancelar): ";
            cin >> cantidad;
            limpiarEntradaInvalida();

            if (cantidad == 0) {
                cout << "Selección cancelada." << endl;
            } else if (cantidad < 0) {
                cout << "La cantidad debe ser mayor que cero." << endl;
            } else if (cantidad > inventarioProd[idx]) {
                cout << "Stock insuficiente" << endl;
            } else {
                carritoTemp[idx] += cantidad;
                inventarioProd[idx] -= cantidad;
                cout << "Agregado: " << cantidad << " x " << nombresProd[idx] << "." << endl;
                if (inventarioProd[idx] == 0) {
                    cout << "Producto agotado" << endl;
                }
            }
        }

        cout << "¿Desea agregar otro producto? (S/N): ";
        cin >> continuarAgregando;
        continuarAgregando = toupper(continuarAgregando);
        while (continuarAgregando != 'S' && continuarAgregando != 'N') {
            cout << "Entrada inválida. Ingrese 'S' para Sí o 'N' para No: ";
            cin >> continuarAgregando;
            continuarAgregando = toupper(continuarAgregando);
        }
    } while (continuarAgregando == 'S');

    int totalUnidades = 0;
    for (int i = 0; i < (int)carritoTemp.size(); i++) {
        totalUnidades += carritoTemp[i];
    }

    if (totalUnidades <= 0) {
        cout << "\nNo se agregaron productos. Regresando al menú anterior..." << endl;
        return;
    }

    int idxCliente = -1;
    if (!nombresClientes.empty()) {
        idxCliente = (int)nombresClientes.size() - 1;
        cout << "\nCliente actual para facturación: " << nombresClientes[idxCliente] << endl;
    } else {
        cout << "\nNo hay cliente registrado aún. Ingrese los datos del cliente para continuar al pago:" << endl;
        string nombre, genero;
        int edad = 0;
        ingresarDatosCliente(nombre, edad, genero);
        nombresClientes.push_back(nombre);
        edadesClientes.push_back(edad);
        generosClientes.push_back(genero);
        tiposClientes.push_back("Pendiente");
        idxCliente = (int)nombresClientes.size() - 1;
    }

    string nombreTipo;
    int tipoCliente = identificarTipoPorUnidades(totalUnidades, nombreTipo);
    tiposClientes[idxCliente] = nombreTipo;

    cout << "Cliente identificado como " << nombreTipo
         << " (" << totalUnidades << " unidades compradas). Pasando a facturación y pago..." << endl;

    facturarCliente(
        nombresClientes[idxCliente],
        edadesClientes[idxCliente],
        generosClientes[idxCliente],
        tipoCliente,
        nombreTipo,
        carritoTemp
    );
}

// Calculo de descuentos, promociones, canje de puntos, ISV y conversión a USD
void calcularFacturacion(
    // const vector int ayuda a que no se modifiquen los datos del carrito de compras
    const vector<int> &carritoCantidades,
    int edad,
    string genero,
    int tipoCliente,
    double &subtotal,
    double &totalDescuentos,
    double &descuentoFinanciero,
    double &montoCanje,
    int &puntosGanados,
    int &puntosCanjeados,
    double &subtotalNeto,
    double &impuestoISV,
    double &totalLps,
    double &totalUsd,
    vector<double> &descuentoPorProducto,
    vector<double> &descuentosFacturaConcepto
) {
    subtotal = 0.0;
    totalDescuentos = 0.0;
    descuentoFinanciero = 0.0;
    montoCanje = 0.0;
    puntosGanados = 0;
    puntosCanjeados = 0;
    descuentoPorProducto.assign(codigosProd.size(), 0.0);
    descuentosFacturaConcepto.assign(conceptosDescuento.size(), 0.0);

    vector<bool> categoriaUsada(listaCategorias.size(), false);
    double descItems = 0.0;

    for (int i = 0; i < (int)codigosProd.size(); i++) {
        int cant = carritoCantidades[i];
        if (cant <= 0) continue;

        // subItem = subtotal por producto (cantidad * precio)
        double subItem = cant * preciosProd[i];
        subtotal += subItem;
        puntosGanados += cant * puntosProd[i];

        int idxCat = buscarIndiceCategoria(categoriasProd[i]);
        if (idxCat != -1) {
            categoriaUsada[idxCat] = true;
        }

        // Desglose por concepto en el ítem
        double pctTipo = 0.0;
        if (tipoCliente == 1 && categoriasProd[i] == "Ropa Casual") pctTipo += 0.05;
        if (tipoCliente == 2 && (categoriasProd[i] == "Calzado" || categoriasProd[i] == "Accesorios")) pctTipo += 0.10;
        if (tipoCliente == 3 && categoriasProd[i] == "Ropa de Oficina") pctTipo += 0.12;

        double pctGenero = 0.0;
        if (genero == "F" && categoriasProd[i] == "Accesorios") pctGenero += 0.08;
        if (genero == "M" && categoriasProd[i] == "Calzado") pctGenero += 0.05;

        double pctCantidad = 0.0;
        if (cant > 3) {
            pctCantidad += 0.04;
        }

        double montoTipo = subItem * pctTipo;
        double montoGenero = subItem * pctGenero;
        double montoCantidad = subItem * pctCantidad;

        descuentosFacturaConcepto[0] += montoTipo;
        descuentosFacturaConcepto[1] += montoGenero;
        descuentosFacturaConcepto[2] += montoCantidad;

        double montoItem = montoTipo + montoGenero + montoCantidad;
        descuentoPorProducto[i] = montoItem;
        descItems += montoItem;
    }

    // baseTrasItems = subtotal - descItems (subtotal después de aplicar descuentos por producto)
    double baseTrasItems = subtotal - descItems;
    if (baseTrasItems < 0.0) baseTrasItems = 0.0;

    double pctCombos = 0.0;
    if (carritoCantidades[0] > 0 && carritoCantidades[1] > 0) pctCombos += 0.06;
    if (carritoCantidades[3] > 0 && carritoCantidades[4] > 0) pctCombos += 0.07;
    if (carritoCantidades[5] > 0 && carritoCantidades[7] > 0) pctCombos += 0.06;

    // descCombos = baseTrasItems * pctCombos (monto de descuento por combos)
    double descCombos = baseTrasItems * pctCombos;
    descuentosFacturaConcepto[3] = descCombos;

    // basetrasCombos = baseTrasItems - descCombos (subtotal después de aplicar descuentos por combos)
    double baseTrasCombos = baseTrasItems - descCombos;
    if (baseTrasCombos < 0.0) baseTrasCombos = 0.0;

    double pctEdad = 0.0;
    if (edad >= 60) {
        pctEdad += 0.10;
    }

    double pctMonto = 0.0;
    if (subtotal >= 6000.0) {
        pctMonto += 0.04;
    } else if (subtotal >= 3000.0) {
        pctMonto += 0.02;
    }

    int countCategorias = 0;
    for (int c = 0; c < (int)categoriaUsada.size(); c++) {
        if (categoriaUsada[c]) countCategorias++;
    }
    double pctVariedad = 0.0;
    if (countCategorias >= 3) {
        pctVariedad += 0.03;
    }

    double descEdad = baseTrasCombos * pctEdad;
    double descMonto = baseTrasCombos * pctMonto;
    double descVariedad = baseTrasCombos * pctVariedad;

    descuentosFacturaConcepto[4] = descEdad;
    descuentosFacturaConcepto[5] = descMonto;
    descuentosFacturaConcepto[6] = descVariedad;

    double descGenerales = descEdad + descMonto + descVariedad;
    totalDescuentos = descItems + descCombos + descGenerales;

    double subtotalTrasDesc = subtotal - totalDescuentos;
    if (subtotalTrasDesc < 0.0) subtotalTrasDesc = 0.0;

    // fixed y setprecision(2) para mostrar los puntos acumulados con dos decimales
    cout << fixed << setprecision(2);
    cout << "\nPuntos acumulados en esta compra: " << puntosGanados << " pts." << endl;
    if (puntosGanados >= 100) {
        int opCanje = 0;
        cout << "Canje disponible (antes del ISV):\n";
        cout << "  0. No canjear\n";
        cout << "  1. 100 pts = L. 50.00\n";
        if (puntosGanados >= 200) cout << "  2. 200 pts = L. 120.00\n";
        if (puntosGanados >= 300) cout << "  3. 300+ pts = L. 200.00 (canjea 300 pts)\n";
        cout << "Seleccione opción de canje: ";
        cin >> opCanje;
        limpiarEntradaInvalida();

        bool canjeValido = false;
        while (!canjeValido) {
            if (opCanje == 0) {
                canjeValido = true;
            } else if (opCanje == 1 && puntosGanados >= 100) {
                puntosCanjeados = 100;
                montoCanje = 50.0;
                canjeValido = true;
            } else if (opCanje == 2 && puntosGanados >= 200) {
                puntosCanjeados = 200;
                montoCanje = 120.0;
                canjeValido = true;
            } else if (opCanje == 3 && puntosGanados >= 300) {
                puntosCanjeados = 300;
                montoCanje = 200.0;
                canjeValido = true;
            } else {
                cout << "Opción no válida. Intente nuevamente: ";
                cin >> opCanje;
                limpiarEntradaInvalida();
            }
        }
    }

    if (montoCanje > subtotalTrasDesc) {
        montoCanje = subtotalTrasDesc;
    }
    descuentosFacturaConcepto[7] = montoCanje;
    totalDescuentos += montoCanje;

    descuentoFinanciero = descCombos + descGenerales + montoCanje;
    subtotalNeto = subtotalTrasDesc - montoCanje;
    if (subtotalNeto < 0.0) subtotalNeto = 0.0;

    impuestoISV = subtotalNeto * TASA_ISV;
    totalLps = subtotalNeto + impuestoISV;
    totalUsd = totalLps / TASA_USD;
}

// Gestiona el método de pago seleccionado (con opción 4 para volver y comisión ACH solo en opción 3)
int gestionarMetodoPago(
    double totalBaseLps,
    double &totalFinalLps,
    double &recargoTarjeta,
    double &comisionACH,
    double &cambio,
    string &detallePago
) {
    int opcionPago = 0;
    recargoTarjeta = 0.0;
    comisionACH = 0.0;
    cambio = 0.0;
    totalFinalLps = totalBaseLps;

    while (true) {
        recargoTarjeta = 0.0;
        comisionACH = 0.0;
        cambio = 0.0;
        totalFinalLps = totalBaseLps;

        cout << "\n+------------------------------------------+\n";
        cout << "|              METODOS DE PAGO             |\n";
        cout << "+------------------------------------------+\n";
        cout << "| 1. Efectivo                              |\n";
        cout << "| 2. Transferencia                         |\n";
        cout << "| 3. Tarjeta de crédito                    |\n";
        cout << "| 4. Volver al menú anterior               |\n";
        cout << "+------------------------------------------+\n";
        cout << "Seleccione método de pago (1-4): ";
        cin >> opcionPago;
        limpiarEntradaInvalida();
        while (opcionPago < 1 || opcionPago > 4) {
            cout << "Opción inválida. Seleccione 1, 2, 3 o 4: ";
            cin >> opcionPago;
            limpiarEntradaInvalida();
        }

        if (opcionPago == 4) {
            cout << "Volviendo al menú anterior..." << endl;
            return 0;
        }

        cout << fixed << setprecision(2);
        if (opcionPago == 1) {
            int confirmar = 0;
            cout << "\n--- PAGO EN EFECTIVO ---\n";
            cout << "Total a pagar: L. " << totalFinalLps << endl;
            cout << "1. Continuar con Efectivo\n";
            cout << "2. Volver a métodos de pago\n";
            cout << "Seleccione una opción (1 o 2): ";
            cin >> confirmar;
            limpiarEntradaInvalida();
            while (confirmar != 1 && confirmar != 2) {
                cout << "Error. Ingrese 1 para continuar o 2 para volver: ";
                cin >> confirmar;
                limpiarEntradaInvalida();
            }
            if (confirmar == 2) {
                cout << "Volviendo al menú de métodos de pago..." << endl;
                continue;
            }

            double montoIngresado = 0.0;
            cout << "Ingrese monto en efectivo: L. ";
            cin >> montoIngresado;
            limpiarEntradaInvalida();
            while (montoIngresado < totalFinalLps) {
                cout << "Monto insuficiente. Debe ser al menos L. " << totalFinalLps << ". Ingrese nuevamente: L. ";
                cin >> montoIngresado;
                limpiarEntradaInvalida();
            }
            cambio = montoIngresado - totalFinalLps;
            detallePago = "Efectivo";
            contadorMetodoPago[0]++;
            return 1;
        } else if (opcionPago == 2) {
            int opcionBanco = 0;
            cout << "\n+--------------------------------------------------------------+\n";
            cout << "|                  BANCOS PARA TRANSFERENCIA                   |\n";
            cout << "+--------------------------------------------------------------+\n";
            cout << "| 1. BAC Credomatic                                            |\n";
            cout << "| 2. Banco Atlántida                                           |\n";
            cout << "| 3. Otro banco ACH (ALERTA: comisión de L. 40.00)             |\n";
            cout << "| 4. Volver a métodos de pago                                  |\n";
            cout << "+--------------------------------------------------------------+\n";
            cout << "Seleccione banco (1-4): ";
            cin >> opcionBanco;
            limpiarEntradaInvalida();
            while (opcionBanco < 1 || opcionBanco > 4) {
                cout << "Opción inválida. Seleccione 1, 2, 3 o 4: ";
                cin >> opcionBanco;
                limpiarEntradaInvalida();
            }

            if (opcionBanco == 4) {
                cout << "Volviendo al menú de métodos de pago..." << endl;
                continue;
            }

            string nombreBanco = "";
            string referencia = "";

            if (opcionBanco == 1) {
                nombreBanco = "BAC Credomatic";
                cin.ignore();
                cout << "Ingrese referencia de transferencia: ";
                getline(cin, referencia);
            } else if (opcionBanco == 2) {
                nombreBanco = "Banco Atlántida";
                cin.ignore();
                cout << "Ingrese referencia de transferencia: ";
                getline(cin, referencia);
            } else {
                comisionACH = COMISION_ACH;
                totalFinalLps = totalBaseLps + comisionACH;
                cout << "\n======================================================\n";
                cout << "ALERTA: Por transferencia ACH desde otro banco se cobran\n";
                cout << "L. " << COMISION_ACH << " de comisión adicional.\n";
                cout << "======================================================\n";
                cin.ignore();
                cout << "Ingrese el nombre del banco: ";
                getline(cin, nombreBanco);
                cout << "Ingrese la referencia de transferencia: ";
                getline(cin, referencia);
            }

            double montoExacto = 0.0;
            cout << "Total a transferir (monto exacto): L. " << totalFinalLps << endl;
            cout << "Ingrese monto exacto: L. ";
            cin >> montoExacto;
            limpiarEntradaInvalida();
            while (fabs(montoExacto - totalFinalLps) > 0.009) {
                cout << "Debe ingresar el monto exacto (L. " << totalFinalLps << "): L. ";
                cin >> montoExacto;
                limpiarEntradaInvalida();
            }

            if (opcionBanco == 3) {
                detallePago = "Transferencia ACH (" + nombreBanco + ", Ref: " + referencia + ")";
            } else {
                detallePago = "Transferencia (" + nombreBanco + ", Ref: " + referencia + ")";
            }
            contadorMetodoPago[1]++;
            return 2;
        } else {
            int confirmar = 0;
            cout << "\n--- PAGO CON TARJETA DE CRÉDITO ---\n";
            cout << "Total base: L. " << totalBaseLps
                 << " (Recargo 3%: L. " << (totalBaseLps * RECARGO_TARJETA) << ")\n";
            cout << "1. Continuar con Tarjeta de crédito\n";
            cout << "2. Volver a métodos de pago\n";
            cout << "Seleccione una opción (1 o 2): ";
            cin >> confirmar;
            limpiarEntradaInvalida();
            while (confirmar != 1 && confirmar != 2) {
                cout << "Error. Ingrese 1 para continuar o 2 para volver: ";
                cin >> confirmar;
                limpiarEntradaInvalida();
            }
            if (confirmar == 2) {
                cout << "Volviendo al menú de métodos de pago..." << endl;
                continue;
            }

            string numTarjeta, bancoTarjeta;
            int cuotas = 1;
            cin.ignore();
            cout << "Ingrese número de tarjeta: ";
            getline(cin, numTarjeta);
            cout << "Ingrese banco: ";
            getline(cin, bancoTarjeta);
            cout << "Ingrese número de cuotas: ";
            cin >> cuotas;
            limpiarEntradaInvalida();
            while (cuotas < 1) {
                cout << "Las cuotas deben ser mayor que cero. Ingrese nuevamente: ";
                cin >> cuotas;
                limpiarEntradaInvalida();
            }

            recargoTarjeta = totalBaseLps * RECARGO_TARJETA;
            totalFinalLps = totalBaseLps + recargoTarjeta;
            detallePago = "Tarjeta de crédito (" + bancoTarjeta + ", " + to_string(cuotas) + " cuotas)";
            contadorMetodoPago[2]++;
            return 3;
        }
    }
}

// Genera archivo TXT individual de la factura
void generarArchivoFacturaTXT(
    int numFactura,
    string fechaBIOS,
    string horaBIOS,
    string nombreCliente,
    int edad,
    string genero,
    string nombreTipo,
    const vector<int> &carritoCantidades,
    const vector<double> &descuentosFacturaConcepto,
    double subtotal,
    double totalDescuentos,
    double montoCanje,
    double recargoTarjeta,
    double comisionACH,
    double impuestoISV,
    double totalLps,
    double totalUsd,
    int puntosGanados,
    int puntosCanjeados,
    string detallePago,
    double cambio
) {
    string nombreArchivo = "Factura_PumaMegapaca_" + to_string(numFactura) + ".txt";
    ofstream archivo(nombreArchivo.c_str());
    if (!archivo.is_open()) {
        cout << "No se pudo generar el archivo " << nombreArchivo << endl;
        return;
    }

    archivo << fixed << setprecision(2);
    archivo << "+-------------------------------------------------------------------------+\n";
    archivo << "|         TIENDA DE ROPA \"PUMA MEGAPACA\" - FACTURA #" << setw(16) << left << numFactura << "|\n";
    archivo << "+-------------------------------------------------------------------------+\n";
    archivo << "| Fecha: " << setw(12) << left << fechaBIOS
            << "| Hora (24h): " << setw(28) << left << horaBIOS << "|\n";
    archivo << "| Cliente: " << setw(62) << left << nombreCliente << "|\n";
    archivo << "| Tipo: " << setw(18) << left << nombreTipo
            << "| Género: " << setw(10) << left << genero
            << "| Edad: " << setw(16) << left << (to_string(edad) + " años") << "|\n";
    archivo << "+--------+----------------------+------------+------------+-------------+\n";
    archivo << "| CODIGO |       PRODUCTO       |  CANTIDAD  | PRECIO (L) |  SUBTOTAL   |\n";
    archivo << "+--------+----------------------+------------+------------+-------------+\n";

    for (int i = 0; i < (int)codigosProd.size(); i++) {
        if (carritoCantidades[i] > 0) {
            archivo << "| " << setw(7) << left << codigosProd[i]
                    << "| " << setw(21) << left << nombresProd[i]
                    << "| " << setw(11) << left << carritoCantidades[i]
                    << "| L. " << setw(9) << left << preciosProd[i]
                    << "| L. " << setw(10) << left << (carritoCantidades[i] * preciosProd[i]) << "|\n";
            archivo << "+--------+----------------------+------------+------------+-------------+\n";
        }
    }

    archivo << "Subtotal       : L. " << subtotal << endl;
    if (totalDescuentos > 0.0) {
        archivo << "Total desc.    : -L. " << totalDescuentos << endl;
        for (int d = 0; d < (int)descuentosFacturaConcepto.size(); d++) {
            if (descuentosFacturaConcepto[d] > 0.0) {
                archivo << "  - " << setw(31) << left << conceptosDescuento[d]
                        << ": -L. " << descuentosFacturaConcepto[d] << endl;
            }
        }
    }
    if (recargoTarjeta > 0.0) {
        archivo << "Recargo tarjeta: +L. " << recargoTarjeta << endl;
    }
    if (comisionACH > 0.0) {
        archivo << "Comisión ACH   : +L. " << comisionACH << endl;
    }
    archivo << "ISV (15%)      : +L. " << impuestoISV << endl;
    archivo << "Total (Lps.)   : L. " << totalLps << endl;
    archivo << "Total (USD)    : $" << totalUsd << " (1 USD = " << TASA_USD << ")" << endl;
    archivo << "Puntos ganados : " << puntosGanados << " pts" << endl;
    archivo << "Método de pago : " << detallePago << endl;
    if (cambio > 0.0) {
        archivo << "Cambio         : L. " << cambio << endl;
    }
    archivo << "===========================================================================\n";
    archivo.close();
    cout << "[ARCHIVO GENERADO] Factura guardada en " << nombreArchivo << endl;
}

// Emite factura por pantalla, guarda TXT y actualiza vectores
void facturarCliente(
    string nombreCliente,
    int edad,
    string genero,
    int tipoCliente,
    string nombreTipo,
    const vector<int> &carritoCantidades
) {
    double subtotal = 0.0;
    double totalDescuentos = 0.0;
    double descuentoFinanciero = 0.0;
    double montoCanje = 0.0;
    int puntosGanados = 0;
    int puntosCanjeados = 0;
    double subtotalNeto = 0.0;
    double impuestoISV = 0.0;
    double totalBaseLps = 0.0;
    double totalUsd = 0.0;
    vector<double> descuentoPorProducto;
    vector<double> descuentosFacturaConcepto;

    calcularFacturacion(
        carritoCantidades, edad, genero, tipoCliente,
        subtotal, totalDescuentos, descuentoFinanciero, montoCanje,
        puntosGanados, puntosCanjeados, subtotalNeto,
        impuestoISV, totalBaseLps, totalUsd, descuentoPorProducto,
        descuentosFacturaConcepto
    );

    double totalFinalLps = totalBaseLps;
    double recargoTarjeta = 0.0;
    double comisionACH = 0.0;
    double cambio = 0.0;
    string detallePago = "";
    int metodoUsado = gestionarMetodoPago(totalBaseLps, totalFinalLps, recargoTarjeta, comisionACH, cambio, detallePago);

    if (metodoUsado == 0) {
        for (int i = 0; i < (int)carritoCantidades.size(); i++) {
            if (carritoCantidades[i] > 0) {
                inventarioProd[i] += carritoCantidades[i];
            }
        }
        cout << "\nFacturación cancelada. Unidades devueltas al inventario." << endl;
        return;
    }

    totalUsd = totalFinalLps / TASA_USD;

    string fechaBIOS, horaBIOS;
    obtenerFechaHoraBIOS(fechaBIOS, horaBIOS);
    int numFactura = (int)ventasTotalLps.size() + 1;

    cout << fixed << setprecision(2);
    cout << "\n+-------------------------------------------------------------------------+\n";
    cout << "|                FACTURA - TIENDA \"PUMA MEGAPACA\"                         |\n";
    cout << "+-------------------------------------------------------------------------+\n";
    cout << "| Factura #: " << setw(10) << left << numFactura
         << "| Fecha: " << setw(12) << left << fechaBIOS
         << "| Hora (24h): " << setw(16) << left << horaBIOS << "|\n";
    cout << "| Cliente: " << setw(62) << left << nombreCliente << "|\n";
    cout << "| Tipo: " << setw(18) << left << nombreTipo
         << "| Género: " << setw(10) << left << genero
         << "| Edad: " << setw(16) << left << (to_string(edad) + " años") << "|\n";
    cout << "+--------+----------------------+------------+------------+-------------+\n";
    cout << "| CODIGO |       PRODUCTO       |  CANTIDAD  | PRECIO (L) |  SUBTOTAL   |\n";
    cout << "+--------+----------------------+------------+------------+-------------+\n";

    for (int i = 0; i < (int)codigosProd.size(); i++) {
        if (carritoCantidades[i] > 0) {
            cout << "| " << setw(7) << left << codigosProd[i]
                 << "| " << setw(21) << left << nombresProd[i]
                 << "| " << setw(11) << left << carritoCantidades[i]
                 << "| L. " << setw(9) << left << preciosProd[i]
                 << "| L. " << setw(10) << left << (carritoCantidades[i] * preciosProd[i]) << "|\n";
            cout << "+--------+----------------------+------------+------------+-------------+\n";
        }
    }

    cout << "Subtotal       : L. " << subtotal << endl;
    if (totalDescuentos > 0.0) {
        cout << "Total desc.    : -L. " << totalDescuentos << endl;
        for (int d = 0; d < (int)descuentosFacturaConcepto.size(); d++) {
            if (descuentosFacturaConcepto[d] > 0.0) {
                cout << "  - " << setw(31) << left << conceptosDescuento[d]
                     << ": -L. " << descuentosFacturaConcepto[d] << endl;
            }
        }
    }
    if (recargoTarjeta > 0.0) {
        cout << "Recargo tarjeta: +L. " << recargoTarjeta << endl;
    }
    if (comisionACH > 0.0) {
        cout << "Comisión ACH   : +L. " << comisionACH << endl;
    }
    cout << "ISV (15%)      : +L. " << impuestoISV << endl;
    cout << "Total (Lps.)   : L. " << totalFinalLps << endl;
    cout << "Total (USD)    : $" << totalUsd << endl;
    cout << "Puntos ganados : " << puntosGanados << " pts" << endl;
    cout << "Método de pago : " << detallePago << endl;
    if (metodoUsado == 1) {
        cout << "Cambio         : L. " << cambio << endl;
    }
    cout << "===========================================================================\n";

    // Actualizar vectores por producto y vectores por categoría
    for (int i = 0; i < (int)codigosProd.size(); i++) {
        int cant = carritoCantidades[i];
        if (cant > 0) {
            double subItem = cant * preciosProd[i];
            unidadesVendidasProd[i] += cant;
            ingresoBrutoProd[i] += subItem;
            descuentoAcumuladoProd[i] += descuentoPorProducto[i];
            puntosGeneradosProd[i] += cant * puntosProd[i];

            int idxCat = buscarIndiceCategoria(categoriasProd[i]);
            if (idxCat != -1) {
                unidadesCategoria[idxCat] += cant;
                gananciaCategoria[idxCat] += subItem;
                descuentoCategoria[idxCat] += descuentoPorProducto[i];
            }
        }
    }

    // Acumular conceptos de descuento del día (solo los aplicados)
    for (int d = 0; d < (int)descuentosFacturaConcepto.size(); d++) {
        if (descuentosFacturaConcepto[d] > 0.0) {
            descuentosDiaConcepto[d] += descuentosFacturaConcepto[d];
        }
    }

    // Actualizar acumuladores globales
    totalDescuentosGlobal += totalDescuentos;
    totalDescuentosFinancierosGlobal += descuentoFinanciero;
    totalISVGlobal += impuestoISV;
    totalVendidoLpsGlobal += totalFinalLps;
    totalVendidoUsdGlobal += totalUsd;
    totalPuntosGeneradosGlobal += puntosGanados;
    totalPuntosCanjeadosGlobal += puntosCanjeados;
    totalRecargosTarjetaGlobal += recargoTarjeta;

    // Registrar venta en vectores paralelos
    ventasSubtotal.push_back(subtotal);
    ventasDescuentos.push_back(totalDescuentos);
    ventasCanjeLps.push_back(montoCanje);
    ventasISV.push_back(impuestoISV);
    ventasTotalLps.push_back(totalFinalLps);
    ventasTotalUsd.push_back(totalUsd);
    ventasPuntosGanados.push_back(puntosGanados);
    ventasPuntosCanjeados.push_back(puntosCanjeados);
    ventasRecargoTarjeta.push_back(recargoTarjeta);
    ventasMetodoPago.push_back(metodoUsado);

    generarArchivoFacturaTXT(
        numFactura, fechaBIOS, horaBIOS, nombreCliente, edad, genero, nombreTipo,
        carritoCantidades, descuentosFacturaConcepto, subtotal, totalDescuentos,
        montoCanje, recargoTarjeta, comisionACH, impuestoISV, totalFinalLps,
        totalUsd, puntosGanados, puntosCanjeados, detallePago, cambio
    );
}

// Ejecuta el registro de cliente, compra y facturación
void RegistrarCliente() {
    char otroCliente = 'S';
    while (otroCliente == 'S') {
        string nombre, genero, nombreTipo;
        int edad = 0;

        ingresarDatosCliente(nombre, edad, genero);

        vector<int> carritoCantidades;
        registrarCompraCliente(carritoCantidades);

        int totalUnidades = 0;
        for (int i = 0; i < (int)carritoCantidades.size(); i++) {
            totalUnidades += carritoCantidades[i];
        }

        if (totalUnidades > 0) {
            int tipoCliente = identificarTipoPorUnidades(totalUnidades, nombreTipo);
            cout << "\nCliente identificado como " << nombreTipo
                 << " (" << totalUnidades << " unidades compradas)." << endl;

            nombresClientes.push_back(nombre);
            edadesClientes.push_back(edad);
            generosClientes.push_back(genero);
            tiposClientes.push_back(nombreTipo);

            facturarCliente(nombre, edad, genero, tipoCliente, nombreTipo, carritoCantidades);
        } else {
            cout << "\nNo se agregaron productos al carrito para este cliente." << endl;
        }

        cout << "\n¿Desea ingresar otro cliente? (S/N): ";
        cin >> otroCliente;
        otroCliente = toupper(otroCliente);
        while (otroCliente != 'S' && otroCliente != 'N') {
            cout << "Entrada inválida. Ingrese 'S' para Sí o 'N' para No: ";
            cin >> otroCliente;
            otroCliente = toupper(otroCliente);
        }
    }
}

// Módulo de estadísticas: calcula usando vectores, muestra en pantalla y exporta a TXT
void ModuloEstadisticas() {
    if (ventasTotalLps.empty()) {
        cout << "\n======================================================\n";
        cout << "ALERTA - ESTADÍSTICAS NO DISPONIBLES\n";
        cout << "Aún no se ha registrado ninguna venta en el sistema.\n";
        cout << "======================================================\n";
        return;
    }

    int idxMasVend = 0;
    int idxMenosVend = 0;
    int idxMayorIngreso = 0;
    int idxMayorDescuento = 0;
    int idxMenorInventario = 0;

    for (int i = 1; i < (int)nombresProd.size(); i++) {
        if (unidadesVendidasProd[i] > unidadesVendidasProd[idxMasVend]) idxMasVend = i;
        if (unidadesVendidasProd[i] < unidadesVendidasProd[idxMenosVend]) idxMenosVend = i;
        if (ingresoBrutoProd[i] > ingresoBrutoProd[idxMayorIngreso]) idxMayorIngreso = i;
        if (descuentoAcumuladoProd[i] > descuentoAcumuladoProd[idxMayorDescuento]) idxMayorDescuento = i;
        if (inventarioProd[i] < inventarioProd[idxMenorInventario]) idxMenorInventario = i;
    }

    int idxMetodoMax = 0;
    for (int m = 1; m < 3; m++) {
        if (contadorMetodoPago[m] > contadorMetodoPago[idxMetodoMax]) idxMetodoMax = m;
    }
    string metodos[3] = {"Efectivo", "Transferencia", "Tarjeta de crédito"};

    // indicadores es para almacenar los valores de las estadísticas del día
    // de 0 a 13, cada posición corresponde a un dato
    indicadoresDia[0]  = (double)unidadesVendidasProd[idxMasVend];
    indicadoresDia[1]  = (double)unidadesVendidasProd[idxMenosVend];
    indicadoresDia[2]  = totalVendidoLpsGlobal;
    indicadoresDia[3]  = totalDescuentosGlobal;
    indicadoresDia[4]  = totalISVGlobal;
    indicadoresDia[5]  = totalVendidoLpsGlobal;
    indicadoresDia[6]  = (double)contadorMetodoPago[idxMetodoMax];
    indicadoresDia[7]  = ingresoBrutoProd[idxMayorIngreso];
    indicadoresDia[8]  = descuentoAcumuladoProd[idxMayorDescuento];
    indicadoresDia[9]  = (double)inventarioProd[idxMenorInventario];
    indicadoresDia[10] = (double)totalPuntosGeneradosGlobal;
    indicadoresDia[11] = (double)totalPuntosCanjeadosGlobal;
    indicadoresDia[12] = totalRecargosTarjetaGlobal;
    indicadoresDia[13] = totalDescuentosFinancierosGlobal;

    cout << fixed << setprecision(2);
    cout << "\n+-------------------------------------------------------------------------+\n";
    cout << "|              MODULO DE ESTADISTICAS - PUMA MEGAPACA                     |\n";
    cout << "+-------------------------------------------------------------------------+\n";
    cout << "1. Producto más vendido          : " << nombresProd[idxMasVend]
         << " (" << (int)indicadoresDia[0] << " und.)\n";
    cout << "2. Producto menos vendido        : " << nombresProd[idxMenosVend]
         << " (" << (int)indicadoresDia[1] << " und.)\n";
    cout << "3. Ganancia por categoría        :\n";
    for (int c = 0; c < (int)listaCategorias.size(); c++) {
        cout << "   - " << setw(18) << left << listaCategorias[c]
             << ": L. " << gananciaCategoria[c]
             << " (" << unidadesCategoria[c] << " und.)\n";
    }
    cout << "4. Total descuentos              : L. " << indicadoresDia[3] << endl;
    for (int d = 0; d < (int)descuentosDiaConcepto.size(); d++) {
        if (descuentosDiaConcepto[d] > 0.0) {
            cout << "   - " << setw(30) << left << conceptosDescuento[d]
                 << ": L. " << descuentosDiaConcepto[d] << endl;
        }
    }
    cout << "5. Total ISV                     : L. " << indicadoresDia[4] << endl;
    cout << "6. Total vendido (Lps. y USD)    : L. " << indicadoresDia[5]
         << " | $" << totalVendidoUsdGlobal << endl;
    cout << "7. Método de pago más utilizado  : " << metodos[idxMetodoMax]
         << " (" << (int)indicadoresDia[6] << " ventas)\n";
    cout << "8. Producto con mayor ingreso      : " << nombresProd[idxMayorIngreso]
         << " (L. " << indicadoresDia[7] << ")\n";
    cout << "9. Producto con mayor descuento  : " << nombresProd[idxMayorDescuento]
         << " (L. " << indicadoresDia[8] << ")\n";
    cout << "10. Producto menor inv. restante : " << nombresProd[idxMenorInventario]
         << " (" << (int)indicadoresDia[9] << " und.)\n";
    cout << "11. Total de puntos generados    : " << (int)indicadoresDia[10] << " pts\n";
    cout << "12. Total de puntos canjeados    : " << (int)indicadoresDia[11] << " pts\n";
    cout << "13. Total recargos por tarjeta   : L. " << indicadoresDia[12] << endl;
    cout << "14. Total descuentos financieros : L. " << indicadoresDia[13] << endl;
    cout << "===========================================================================\n";

    char descargar = 'N';
    cout << "¿Desea descargar las estadísticas en un archivo TXT? (S/N): ";
    cin >> descargar;
    descargar = toupper(descargar);
    while (descargar != 'S' && descargar != 'N') {
        cout << "Entrada inválida. Ingrese 'S' para descargar o 'N' para omitir: ";
        cin >> descargar;
        descargar = toupper(descargar);
    }

    if (descargar == 'S') {
        string fechaBIOS, horaBIOS;
        obtenerFechaHoraBIOS(fechaBIOS, horaBIOS);
        ofstream archivo("Estadisticas_PumaMegapaca.txt");
        if (archivo.is_open()) {
            archivo << fixed << setprecision(2);
            archivo << "+-------------------------------------------------------------------------+\n";
            archivo << "|              ESTADISTICAS DEL DIA - PUMA MEGAPACA                       |\n";
            archivo << "+-------------------------------------------------------------------------+\n";
            archivo << "Fecha: " << fechaBIOS << " | Hora (24h): " << horaBIOS << endl;
            archivo << "1. Producto más vendido          : " << nombresProd[idxMasVend]
                    << " (" << (int)indicadoresDia[0] << " und.)\n";
            archivo << "2. Producto menos vendido        : " << nombresProd[idxMenosVend]
                    << " (" << (int)indicadoresDia[1] << " und.)\n";
            archivo << "3. Ganancia por categoría        :\n";
            for (int c = 0; c < (int)listaCategorias.size(); c++) {
                archivo << "   - " << setw(18) << left << listaCategorias[c]
                        << ": L. " << gananciaCategoria[c]
                        << " (" << unidadesCategoria[c] << " und.)\n";
            }
            archivo << "4. Total descuentos              : L. " << indicadoresDia[3] << endl;
            for (int d = 0; d < (int)descuentosDiaConcepto.size(); d++) {
                if (descuentosDiaConcepto[d] > 0.0) {
                    archivo << "   - " << setw(30) << left << conceptosDescuento[d]
                            << ": L. " << descuentosDiaConcepto[d] << endl;
                }
            }
            archivo << "5. Total ISV                     : L. " << indicadoresDia[4] << endl;
            archivo << "6. Total vendido (Lps. y USD)    : L. " << indicadoresDia[5]
                    << " | $" << totalVendidoUsdGlobal << endl;
            archivo << "7. Método de pago más utilizado  : " << metodos[idxMetodoMax]
                    << " (" << (int)indicadoresDia[6] << " ventas)\n";
            archivo << "8. Producto con mayor ingreso      : " << nombresProd[idxMayorIngreso]
                    << " (L. " << indicadoresDia[7] << ")\n";
            archivo << "9. Producto con mayor descuento  : " << nombresProd[idxMayorDescuento]
                    << " (L. " << indicadoresDia[8] << ")\n";
            archivo << "10. Producto menor inv. restante : " << nombresProd[idxMenorInventario]
                    << " (" << (int)indicadoresDia[9] << " und.)\n";
            archivo << "11. Total de puntos generados    : " << (int)indicadoresDia[10] << " pts\n";
            archivo << "12. Total de puntos canjeados    : " << (int)indicadoresDia[11] << " pts\n";
            archivo << "13. Total recargos por tarjeta   : L. " << indicadoresDia[12] << endl;
            archivo << "14. Total descuentos financieros : L. " << indicadoresDia[13] << endl;
            archivo << "===========================================================================\n";
            archivo.close();
            cout << "[ARCHIVO GENERADO] Estadísticas guardadas en Estadisticas_PumaMegapaca.txt" << endl;
        } else {
            cout << "No se pudo crear Estadisticas_PumaMegapaca.txt" << endl;
        }
    }
}

int main() {
    configurarConsolaUTF8();
    inventarioBase();

    int opcionPrincipal = 0;
    do {
        mostrarMenuPrincipal();
        cin >> opcionPrincipal;
        limpiarEntradaInvalida();

        if (opcionPrincipal < 1 || opcionPrincipal > 4) {
            cout << "\nOpción no válida. Ingrese una opción entre 1 y 4." << endl;
            opcionPrincipal = 0;
            continue;
        }

        switch (opcionPrincipal) {
            case 1:
                RegistrarCliente();
                break;
            case 2:
                ModuloInventario();
                break;
            case 3:
                ModuloEstadisticas();
                break;
            case 4:
                cout << "\nGracias por utilizar el sistema de TIENDA \"PUMA MEGAPACA\"." << endl;
                break;
        }
    } while (opcionPrincipal != 4);

    return 0;
}