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

using namespace std;

//Definicion de vectores de cliente
vector<string> nombresCompletosClientes;
vector<string> tiposClientesRegistrados; // "Detalle", "Mayorista", "Empresa"
vector<int> edadesClientes;
vector<string> sexosClientes;            // "F" o "M"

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

// funcion para ayuda de minusculas y mayusculas

string convertirMinusculas(string texto) {
    for (int i = 0; i < (int)texto.length(); i++) {
        if (texto[i] >= 'A' && texto[i] <= 'Z') {
            texto[i] = texto[i] + ('a' - 'A');
        }
    }
    return texto;
}

/*nos ayuda a validar que el nombre ingresado tenga al menos
 una letra y un espacio, ademas de no estar vacio*/
bool esNombreCompletoValido(string nombreCompleto) {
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

//muestra el tipo de cliente y valida que este entre las opciones
string obtenerTipoClientePorMenu(int opcionTipo) {
    if (opcionTipo == 1) return "Detalle";
    if (opcionTipo == 2) return "Mayorista";
    if (opcionTipo == 3) return "Empresa";
    cout << "Opcion elegida no valida." << endl;
    return "";
}

//muestra el dia y lo valida
string obtenerDiaSemanaPorMenu(int opcionDia) {
    if (opcionDia == 1) return "lunes";
    if (opcionDia == 2) return "martes";
    if (opcionDia == 3) return "miercoles";
    if (opcionDia == 4) return "jueves";
    if (opcionDia == 5) return "viernes";
    if (opcionDia == 6) return "sabado";
    if (opcionDia == 7) return "domingo";
    cout << "Dia seleccionado no valido." << endl;
    return "";
}

//pushback para añadir productos al inventario base
void inicializarInventarioBase() {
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

//muestra el menu principal de la ferreteria

void mostrarMenuPrincipal() {
    cout << endl;
    cout << "======================================================" << endl;
    cout << "        FERRETERIA \"CONSTRU-PUMA\" - SISTEMA BASE      " << endl;
    cout << "======================================================" << endl;
    cout << "  1. Modulo de Clientes" << endl;
    cout << "  2. Modulo de Facturacion" << endl;
    cout << "  3. Modulo de Inventario" << endl;
    cout << "  4. Modulo de Reportes" << endl;
    cout << "  5. Salir del programa" << endl;
    cout << "------------------------------------------------------" << endl;
    cout << "Seleccione una opcion: ";
}

// muestra el menu de clientes, tipo de cliente, dias de la semana y reportes
void mostrarMenuClientes() {
    cout << endl;
    cout << "--- MODULO DE CLIENTES ---" << endl;
    cout << "1. Ingresar cliente" << endl;
    cout << "2. Buscar cliente por nombre" << endl;
    cout << "3. Mostrar todos los clientes" << endl;
    cout << "4. Regresar al menu principal" << endl;
    cout << "Seleccione una opcion: ";
}

//muestra el menu de tipo de cliente
void mostrarMenuTipoCliente() {
    cout << "\n--- TIPO DE CLIENTE ---" << endl;
    cout << "1. Detalle" << endl;
    cout << "2. Mayorista" << endl;
    cout << "3. Empresa" << endl;
    cout << "Seleccione una opcion (1-3): ";
}

//muestra el menu de dias de la semana 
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

//muestra el menu de reportes
void mostrarMenuReportes() {
    cout << endl;
    cout << "--- MODULO DE REPORTES ---" << endl;
    cout << "1. Clientes que compraron por tipo de producto" << endl;
    cout << "2. Clientes que pagaron en efectivo" << endl;
    cout << "3. Resumen general de ventas" << endl;
    cout << "4. Volver al menu principal" << endl;
    cout << "Seleccione una opcion: ";
}

/* el usuario ingresas los datos del cliente y se 
valida que sean correctos, luego se guardan en los vectores correspondientes*/

void ingresarCliente() {
    cin.ignore();
    string nombreIngresado;
    cout << "\nIngrese el nombre completo del cliente (Nombre y Apellido): ";
    getline(cin, nombreIngresado);

    while (!esNombreCompletoValido(nombreIngresado)) {
        cout << "Nombre invalido. Intente nuevamente (Nombre y Apellido): ";
        getline(cin, nombreIngresado);
    }

    int opcionTipo = 0;
    string tipoValidado = "";
    mostrarMenuTipoCliente();
    cin >> opcionTipo;
    tipoValidado = obtenerTipoClientePorMenu(opcionTipo);

    while (tipoValidado == "") {
        cout << "Seleccione un tipo de cliente valido (1, 2 o 3): ";
        cin >> opcionTipo;
        tipoValidado = obtenerTipoClientePorMenu(opcionTipo);
    }

    //ingresa la edad del cliente y valida que sea mayor a 0
    int edadIngresada = 0;
    cout << "Ingrese la edad del cliente: ";
    cin >> edadIngresada;

    while (edadIngresada <= 0) {
        cout << "Edad fuera de rango, ingrese una edad valida: ";
        cin >> edadIngresada;
    }

    //ingresa el sexo del cliente y valida que sea F o M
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
    nombresCompletosClientes.push_back(nombreIngresado);
    tiposClientesRegistrados.push_back(tipoValidado);
    edadesClientes.push_back(edadIngresada);
    sexosClientes.push_back(sexoMin == "f" ? "F" : "M");

    cout << "\nCliente registrado correctamente. Total clientes: "
         << nombresCompletosClientes.size() << endl;
}

/*funcion para buscar un cliente por nombre o parte del nombre,
 ignorando mayusculas y minusculas*/
void buscarCliente() {
    if (nombresCompletosClientes.empty()) {
        cout << "\nNo hay clientes registrados todavia." << endl;
        return;
    }

    // Ingresa el nombre o parte del nombre a buscar
    cin.ignore();
    string nombreBuscado;
    cout << "\nIngrese el nombre o parte del nombre a buscar: ";
    getline(cin, nombreBuscado);
    string buscadoMin = convertirMinusculas(nombreBuscado);

    // Busca coincidencias en los nombres de clientes registrados
    bool encontrado = false;
    for (int i = 0; i < (int)nombresCompletosClientes.size(); i++) {
        string actualMin = convertirMinusculas(nombresCompletosClientes[i]);
        if (actualMin.find(buscadoMin) != string::npos) {
            cout << "\n--- Cliente encontrado (#" << (i + 1) << ") ---" << endl;
            cout << "Nombre completo : " << nombresCompletosClientes[i] << endl;
            cout << "Tipo de cliente : " << tiposClientesRegistrados[i] << endl;
            cout << "Edad            : " << edadesClientes[i] << " anos" << endl;
            cout << "Sexo            : " << sexosClientes[i] << endl;
            encontrado = true;
        }
    }

    if (!encontrado) {
        cout << "\n No se encontro ningun cliente con ese nombre." << endl;
    }
}

//funcion para mostrar todos los clientes registrados en el sistema
void mostrarTodosLosClientes() {
    if (nombresCompletosClientes.empty()) {
        cout << "\n No hay clientes registrados." << endl;
        return;
    }

    //muestra el listado de clientes registrados con sus datos
    cout << "\n--- LISTADO DE CLIENTES REGISTRADOS ---" << endl;
    for (int i = 0; i < (int)nombresCompletosClientes.size(); i++) {
        cout << (i + 1) << ". " << nombresCompletosClientes[i]
             << " | Tipo: " << tiposClientesRegistrados[i]
             << " | Edad: " << edadesClientes[i]
             << " | Sexo: " << sexosClientes[i] << endl;
    }
}

//funcion para gestionar el modulo de clientes, permite ingresar, buscar y mostrar clientes
void gestionarModuloClientes() {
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

// modulo de inventario, muestra los productos, precios y existencias

void mostrarInventario(bool pausarAlFinal = false) {
    cout << endl;
    cout << "======================================================" << endl;
    cout << "          MODULO DE INVENTARIO - CONSTRU-PUMA         " << endl;
    cout << "======================================================" << endl;
    cout << fixed << setprecision(2);
    for (int i = 0; i < (int)nombresProductosInventario.size(); i++) {
        cout << (i + 1) << ". " << nombresProductosInventario[i]
             << " | Precio: L. " << preciosProductosInventario[i]
             << " | Disponibles: " << existenciasProductosInventario[i] << " unidades" << endl;
    }
    cout << "======================================================" << endl;

    /*if pausarAlFinal es true, espera a que el usuario presione
     Enter antes de regresar al menu principal*/
    if (pausarAlFinal) {
        cin.ignore();
        cout << "Presione Enter para volver al menu principal...";
        cin.get();
    }
}

//Modulo de facturacion, realiza la facturacion y aplica los descuentos correspondientes

void realizarFacturacion() {
    if (nombresCompletosClientes.empty()) {
        cout << "\n======================================================" << endl;
        cout << "[FACTURACION BLOQUEADA]" << endl;
        cout << "No hay clientes registrados en el sistema." << endl;
        cout << "Debe ingresar al menos un cliente antes de facturar." << endl;
        cout << "======================================================" << endl;
        cin.ignore();
        cout << "Presione Enter para regresar al menu principal...";
        cin.get();
        return;
    }

    /*muestra el listado de clientes registrados y permite seleccionar uno*/
    mostrarTodosLosClientes();
    int totalClientes = (int)nombresCompletosClientes.size();
    int indiceCliente = 0;
    cout << "\nSeleccione el numero de cliente (1 a " << totalClientes << "): ";
    cin >> indiceCliente;

    while (indiceCliente < 1 || indiceCliente > totalClientes) {
        cout << "Numero de cliente invalido. Ingrese un numero entre 1 y "
             << totalClientes << ": ";
        cin >> indiceCliente;
    }

    /*obtiene los datos del cliente seleccionado y los guarda en variables locales
     para usarlos en la facturacion y aplicacion de descuentos*/
    int idx = indiceCliente - 1;
    string nombreCliente = nombresCompletosClientes[idx];
    string tipoCliente = tiposClientesRegistrados[idx];
    int edadCliente = edadesClientes[idx];
    string sexoCliente = sexosClientes[idx];

    int opcionDia = 0;
    string diaSemana = "";
    mostrarMenuDiasSemana();
    cin >> opcionDia;
    diaSemana = obtenerDiaSemanaPorMenu(opcionDia);
    while (diaSemana == "") {
        cout << "Dia invalido. Seleccione un numero del 1 al 7: ";
        cin >> opcionDia;
        diaSemana = obtenerDiaSemanaPorMenu(opcionDia);
    }

    // Variables para almacenar las cantidades de cada producto a facturar
    int cantMartillo = 0;
    int cantDestornillador = 0;
    int cantPala = 0;
    int cantCintaMetrica = 0;

    //ciclo para permitir agregar varios productos al carrito de facturacion
    int agregarOtro = 1;
    while (agregarOtro == 1) {
        mostrarInventario(false);

        int prodSeleccionado = 0;
        cout << "\nSeleccione el numero de producto a agregar (1 a "
             << nombresProductosInventario.size() << "): ";
        cin >> prodSeleccionado;

        while (prodSeleccionado < 1 || prodSeleccionado > (int)nombresProductosInventario.size()) {
            cout << "Producto no valido. Seleccione un numero entre 1 y "
                 << nombresProductosInventario.size() << ": ";
            cin >> prodSeleccionado;
        }

        // Determina la cantidad actual del producto seleccionado en el carrito
        int idxProd = prodSeleccionado - 1;
        int cantidadActualProd = 0;
        if (idxProd == 0) cantidadActualProd = cantMartillo;
        else if (idxProd == 1) cantidadActualProd = cantDestornillador;
        else if (idxProd == 2) cantidadActualProd = cantPala;
        else if (idxProd == 3) cantidadActualProd = cantCintaMetrica;

        // Calcula la cantidad máxima disponible en inventario para el producto seleccionado
        int maxRestante = existenciasProductosInventario[idxProd] - cantidadActualProd;
        if (maxRestante <= 0) {
            cout << "Ya alcanzo el maximo disponible en inventario para "
                 << nombresProductosInventario[idxProd] << "." << endl;
        } else {
            int cantNueva = -1;
            cout << "Ingrese la cantidad de " << nombresProductosInventario[idxProd]
                 << "maximo disponible a agregar: " << maxRestante << "): ";
            cin >> cantNueva;

            while (cantNueva < 0 || cantNueva > maxRestante) {
                cout << "Cantidad invalida. Ingrese un entero entre 0 y "
                     << maxRestante << ": ";
                cin >> cantNueva;
            }
// Actualiza la cantidad del producto seleccionado en el carrito
            if (idxProd == 0) cantMartillo += cantNueva;
            else if (idxProd == 1) cantDestornillador += cantNueva;
            else if (idxProd == 2) cantPala += cantNueva;
            else if (idxProd == 3) cantCintaMetrica += cantNueva;

            cout << "[AGREGADO] " << nombresProductosInventario[idxProd]
                 << " en carrito: " << (cantidadActualProd + cantNueva) << " unidades." << endl;
        }

        cout << "\nDesea agregar otro producto? (1 = Si, 2 = No): ";
        cin >> agregarOtro;
        while (agregarOtro != 1 && agregarOtro != 2) {
            cout << "Opcion no valida. Ingrese 1 para Si o 2 para No: ";
            cin >> agregarOtro;
        }
    }
// Calcula el total de productos comprados
    int totalProductosComprados = cantMartillo + cantDestornillador + cantPala + cantCintaMetrica;

    if (totalProductosComprados <= 0) {
        cout << "\nDebe seleccionar al menos 1 producto con cantidad mayor a 0 para facturar." << endl;
        return;
    }
// Solicita el metodo de pago y valida la opcion seleccionada
    int tipoPago = 0;
    string marcaTarjeta = "";
    bool tarjetaBloqueada = false;

    cout << "\n--- METODOS DE PAGO ---" << endl;
    cout << "1. Efectivo" << endl;
    cout << "2. Tarjeta de credito" << endl;
    cout << "3. Tarjeta de debito" << endl;
    cout << "Seleccione metodo de pago (1-3): ";
    cin >> tipoPago;

    //ciclo para validar que el metodo de pago sea 1, 2 o 3
    while (tipoPago < 1 || tipoPago > 3) {
        cout << "Metodo de pago invalido. Seleccione 1, 2 o 3: ";
        cin >> tipoPago;
    }

    // Si el metodo de pago es tarjeta de credito, solicita la marca y valida que sea Visa o Mastercard
    if (tipoPago == 2) {
        cout << "Ingrese la marca de la tarjeta de credito (Visa / Mastercard): ";
        cin >> marcaTarjeta;
        string marcaMin = convertirMinusculas(marcaTarjeta);
        while (marcaMin != "visa" && marcaMin != "mastercard") {
            cout << "Marca no valida. Solo se aceptan tarjetas Visa o Mastercard: ";
            cin >> marcaTarjeta;
            marcaMin = convertirMinusculas(marcaTarjeta);
        }
        marcaTarjeta = (marcaMin == "visa" ? "Visa" : "Mastercard");

        // Solicita el estado de la tarjeta y valida que sea 1 (Activa) o 2 (Bloqueada/Rechazada)
        int estadoTarjeta = 0;
        cout << "Estado de la tarjeta (1 = Activa/Aprobada, 2 = Bloqueada/Rechazada): ";
        cin >> estadoTarjeta;
        while (estadoTarjeta != 1 && estadoTarjeta != 2) {
            cout << "Estado invalido. Ingrese 1 (Activa) o 2 (Bloqueada/Rechazada): ";
            cin >> estadoTarjeta;
        }
        if (estadoTarjeta == 2) {
            tarjetaBloqueada = true;
            cout << "\nLa tarjeta de credito esta bloqueada o rechazada. Compra cancelada." << endl;
            return;
        }
    } else if (tipoPago == 3) {
        if (tipoCliente != "Mayorista") {
            cout << "\nLa tarjeta de debito solo se acepta para clientes de tipo Mayorista. Compra cancelada." << endl;
            return;
        }
    }

    /*calcula el subtotal*/
    double subtotal = (cantMartillo * preciosProductosInventario[0]) +
                      (cantDestornillador * preciosProductosInventario[1]) +
                      (cantPala * preciosProductosInventario[2]) +
                      (cantCintaMetrica * preciosProductosInventario[3]);

//calculo de descuentos

    double porcentajeDescuentoTotal = 0.0;

/*si el tipo de client es Detalle y el dia es miercoles o
 viernes y compro Cinta metrica, aplica 2% de descuento*/

    if (tipoCliente == "Detalle") {
        if (diaSemana == "miercoles" || diaSemana == "viernes") {
            if (cantCintaMetrica > 0) {
                porcentajeDescuentoTotal += 2.0;
                cout << "DESCUENTO APLICADO +2% Detalle (dia " << diaSemana << " e incluye Cinta metrica)." << endl;
            } else {
                cout << "SIN DESCUENTO DETALLE No aplica 2% porque no incluyo Cinta metrica." << endl;
            }
        } else {
            cout << "SIN DESCUENTO DETALLE No aplica 2% porque hoy es " << diaSemana << " (requiere miercoles o viernes con Cinta metrica)." << endl;
        }
    }

    /*si el tipo de cliente es Mayorista y el dia es sabado o domingo y 
    compro Martillo o Destornillador, aplica 4% de descuento*/
    if (tipoCliente == "Mayorista") {
        if (diaSemana == "sabado" || diaSemana == "domingo") {
            if (cantMartillo > 0 || cantDestornillador > 0) {
                porcentajeDescuentoTotal += 4.0;
                cout << "DESCUENTO APLICADO +4% Mayorista (fin de semana y compra Martillo o Destornillador)." << endl;
            } else {
                cout << "SIN DESCUENTO MAYORISTA No aplica 4% porque no compro Martillo ni Destornillador." << endl;
            }
        } else {
            cout << "SIN DESCUENTO MAYORISTA No aplica 4% porque hoy es " << diaSemana << " (requiere sabado o domingo con Martillo o Destornillador)." << endl;
        }
    }

    /*si el tipo de cliente es Empresa y el dia es lunes y
     pago con tarjeta de credito Visa, aplica 8% de descuento*/
    if (tipoCliente == "Empresa") {
        if (diaSemana == "lunes") {
            if (tipoPago == 2 && marcaTarjeta == "Visa") {
                porcentajeDescuentoTotal += 8.0;
                cout << "DESCUENTO APLICADO +8% Empresa (lunes y pago con tarjeta Visa)." << endl;
            } else {
                cout << "SIN DESCUENTO EMPRESA No aplica 8% porque el pago no es con tarjeta de credito Visa." << endl;
            }
        } else {
            cout << "SIN DESCUENTO EMPRESA No aplica 8% porque hoy es " << diaSemana << " (requiere lunes y pago con tarjeta Visa)." << endl;
        }
    }

    /*si el cliente es adulto mayor (edad > 60), aplica 6% de descuento adicional
     al subtotal, sin importar el tipo de cliente ni el dia de la semana*/
    if (edadCliente > 60) {
        porcentajeDescuentoTotal += 6.0;
        cout << "DESCUENTO APLICADO +6% Adulto mayor (edad: " << edadCliente << " anos)." << endl;
    } else {
        cout << "SIN DESCUENTO ADULTO MAYOR No aplica 6% porque la edad (" << edadCliente << ") no es mayor a 60 anos." << endl;
    }

    if (sexoCliente == "F" && (diaSemana == "sabado" || diaSemana == "domingo") && tipoPago == 1) {
        porcentajeDescuentoTotal += 6.0;
        cout << "DESCUENTO APLICADO +6% Mujer en fin de semana con pago en efectivo." << endl;
    } else {
        cout << "SIN DESCUENTO FIN DE SEMANA EFECTIVO No aplica 6% (requiere sexo F, dia sabado/domingo y pago en efectivo)." << endl;
    }

    /*calcula el monto de descuento, subtotal con descuento, impuesto ISV y total a pagar
     aplicando los descuentos acumulados y el impuesto del 15%*/
    double montoDescuento = subtotal * (porcentajeDescuentoTotal / 100.0);
    double subtotalConDescuento = subtotal - montoDescuento;
    double impuestoISV = subtotalConDescuento * 0.15;
    double totalPagar = subtotalConDescuento + impuestoISV;

    if (totalPagar < 0.0) {
        totalPagar = 0.0;
    }
//fixed y setprecision para mostrar los valores con 2 decimales
    cout << fixed << setprecision(2);
    cout << "\n--- RESUMEN DE FACTURA ---" << endl;
    cout << "Cliente           : " << nombreCliente << " (" << tipoCliente << ")" << endl;
    cout << "Subtotal          : L. " << subtotal << endl;
    cout << "Descuento (" << porcentajeDescuentoTotal << "%): -L. " << montoDescuento << endl;
    cout << "ISV (15%)         : +L. " << impuestoISV << endl;
    cout << "TOTAL A PAGAR     : L. " << totalPagar << endl;

    /* Solicita el monto recibido en efectivo o el monto exacto a cargar a tarjeta
     y valida que sea suficiente para cubrir el total a pagar, luego calcula el cambio
     si aplica y registra la compra en los vectores correspondientes*/
    double cambio = 0.0;
    if (tipoPago == 1) {
        double montoRecibido = -1.0;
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
        cout << "Cambio a entregar : L. " << cambio << endl;

        clientesPagaronEfectivo.push_back(nombreCliente);
        montosPagadosEfectivo.push_back(totalPagar);
    } else if (tipoPago == 2) {
        double montoTarjeta = -1.0;
        cout << "Ingrese el monto exacto a cargar a tarjeta " << marcaTarjeta << ": L. ";
        cin >> montoTarjeta;
        while (fabs(montoTarjeta - totalPagar) > 0.009) {
            cout << "El monto ingresado no coincide con el total a pagar (L. "
                 << totalPagar << "). Ingrese nuevamente: L. ";
            cin >> montoTarjeta;
        }
        cout << "APROBADO Pago con tarjeta " << marcaTarjeta << " procesado." << endl;
    } else if (tipoPago == 3) {
        cout << "APROBADO Pago con tarjeta de debito procesado para cliente Mayorista." << endl;
    }

    /* Actualiza las existencias de productos en el inventario 
    y registra los clientes que compraron cada producto
     para los reportes posteriores, incrementa el contador 
     de facturas emitidas y acumula el total de ventas */
    existenciasProductosInventario[0] -= cantMartillo;
    existenciasProductosInventario[1] -= cantDestornillador;
    existenciasProductosInventario[2] -= cantPala;
    existenciasProductosInventario[3] -= cantCintaMetrica;

    if (cantMartillo > 0) {
        clientesCompraronMartillo.push_back(nombreCliente);
    }
    if (cantDestornillador > 0) {
        clientesCompraronDestornillador.push_back(nombreCliente);
    }
    if (cantPala > 0) {
        clientesCompraronPala.push_back(nombreCliente);
    }
    if (cantCintaMetrica > 0) {
        clientesCompraronCintaMetrica.push_back(nombreCliente);
    }

    /* Incrementa el contador de facturas emitidas y acumula el total de ventas */
    contadorFacturasEmitidas++;
    acumuladorVentasTotales += totalPagar;

    cout << "\nFACTURA EMITIDA Compra registrada con exito." << endl;
}


// MODULO 4: REPORTES


/*funcion para generar un reporte de clientes que compraron por tipo de producto,
 mostrando los nombres de los clientes que adquirieron cada producto*/

void reporteClientesPorProducto() {
    cout << "\n--- REPORTE: CLIENTES POR TIPO DE PRODUCTO ---" << endl;

    cout << "\n* Martillo:" << endl;
    if (clientesCompraronMartillo.empty()) cout << "  (Ningun cliente)" << endl;
    for (int i = 0; i < (int)clientesCompraronMartillo.size(); i++) {
        cout << "  - " << clientesCompraronMartillo[i] << endl;
    }

    cout << "\n* Destornillador:" << endl;
    if (clientesCompraronDestornillador.empty()) cout << "  (Ningun cliente)" << endl;
    for (int i = 0; i < (int)clientesCompraronDestornillador.size(); i++) {
        cout << "  - " << clientesCompraronDestornillador[i] << endl;
    }

    cout << "\n* Pala:" << endl;
    if (clientesCompraronPala.empty()) cout << "  (Ningun cliente)" << endl;
    for (int i = 0; i < (int)clientesCompraronPala.size(); i++) {
        cout << "  - " << clientesCompraronPala[i] << endl;
    }

    cout << "\n* Cinta metrica:" << endl;
    if (clientesCompraronCintaMetrica.empty()) cout << "  (Ningun cliente)" << endl;
    for (int i = 0; i < (int)clientesCompraronCintaMetrica.size(); i++) {
        cout << "  - " << clientesCompraronCintaMetrica[i] << endl;
    }
}

/*funcion para generar un reporte de clientes que pagaron en efectivo,
 mostrando los nombres de los clientes y el monto que pagaron*/

void reporteClientesEfectivo() {
    cout << "\n--- REPORTE: CLIENTES QUE PAGARON EN EFECTIVO ---" << endl;
    cout << fixed << setprecision(2);
    if (clientesPagaronEfectivo.empty()) {
        cout << "  (No hay compras registradas en efectivo)" << endl;
        return;
    }
    for (int i = 0; i < (int)clientesPagaronEfectivo.size(); i++) {
        cout << (i + 1) << ". " << clientesPagaronEfectivo[i]
             << " | Monto: L. " << montosPagadosEfectivo[i] << endl;
    }
}

/*funcion para generar un reporte de resumen general de facturacion,
 mostrando el total de clientes registrados, total de facturas emitidas
 y el acumulado de ventas totales*/
void reporteResumenGeneral() {
    cout << fixed << setprecision(2);
    cout << "\n--- RESUMEN GENERAL DE FACTURACION ---" << endl;
    cout << "Total de clientes registrados : " << nombresCompletosClientes.size() << endl;
    cout << "Total de facturas emitidas    : " << contadorFacturasEmitidas << endl;
    cout << "Acumulado de ventas (L.)      : L. " << acumuladorVentasTotales << endl;
}


/*funcion para gestionar el modulo de reportes, permite seleccionar
 el tipo de reporte a generar y valida que haya al menos una factura emitida*/
void gestionarModuloReportes() {
    if (contadorFacturasEmitidas <= 0) {
        cout << "\n======================================================" << endl;
        cout << "ALERTA - REPORTES NO DISPONIBLES" << endl;
        cout << "Aun no se ha realizado ninguna compra en el sistema." << endl;
        cout << "Debe emitir al menos una factura para ver los reportes." << endl;
        cout << "======================================================" << endl;
        cin.ignore();
        cout << "Presione Enter para regresar al menu principal...";
        cin.get();
        return;
    }

    /*muestra el menu de reportes y permite seleccionar el tipo de reporte a generar,
    valida que la opcion seleccionada sea correcta y llama a la funcion correspondiente*/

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

        /*llama a la funcion correspondiente segun la opcion de reporte seleccionada*/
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

//funcion para iniciar el programa
int main() {
    inicializarInventarioBase();

    int opcionPrincipal = 0;
    do {
        mostrarMenuPrincipal();
        cin >> opcionPrincipal;

        if (opcionPrincipal < 1 || opcionPrincipal > 5) {
            cout << "\n Opcion no valida. Ingrese una opcion entre 1 y 5." << endl;
            opcionPrincipal = 0;
            continue;
        }

        /*llama a la funcion correspondiente segun la opcion principal seleccionada,
        valida que la opcion seleccionada sea correcta y permite salir del programa*/

        switch (opcionPrincipal) {
            case 1:
                gestionarModuloClientes();
                break;
            case 2:
                realizarFacturacion();
                break;
            case 3:
                mostrarInventario(true);
                break;
            case 4:
                gestionarModuloReportes();
                break;
            case 5:
                cout << "\nGracias por utilizar el sistema de FERRETERIA \"CONSTRU-PUMA\"." << endl;
                break;
        }
    } while (opcionPrincipal != 5);

    return 0;
}