/* UNIVERSIDAD NACIONAL AUTÓNOMA DE HONDURAS
FACULTAD DE CIENCIAS ECONÓMICAS
DEPARTAMENTO DE INFORMÁTICA ADMINISTRATIVA

PROYECTO ARREGLOS
FERRETERIA CONSTRU-PUMA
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
#include <ctime> // Para obtener fecha y hora del sistema
#include <fstream> // Para generar archivo .txt de factura y reportes
#include <windows.h> // mostrar la ñ y tildes en consola de Windows

using namespace std;

// Definicion de vectores de cliente
vector<string> NombresClientes;
vector<string> tiposClientesRegistrados; // Se asigna automaticamente segun unidades compradas
vector<int> edadesClientes;
vector<string> sexosClientes;            // "F" o "M"

// Definicion de vectores para balde de compras / historial de cotizaciones
// balde haciendo alusion a algo de ferreteria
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

// Configura la consola de Windows para mostrar y leer correctamente la 'ñ', tildes y simbolos
void configurarConsolaUTF8() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
}

// limpia el estado de cin si el usuario ingresa caracteres no numericos
/*mas especifico se usa para limpiar un dato que no es del tipo esperado*/
void limpiarEntradaInvalida() {
    if (cin.fail()) { //cin fail() devuelve true si la entrada no es del tipo esperado
        cin.clear(); // limpia el   estado de error de cin

        string basura; // variable temporal para almacenar la entrada no valida
        getline(cin, basura);
    }
}

// funcion para ayuda de minusculas y mayusculas
/* convierte un string a minusculas para comparaciones de busqueda
 y validaciones de ingreso de datos */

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

    nombresProductosInventario.push_back("Cinta métrica");
    preciosProductosInventario.push_back(30.00);
    existenciasProductosInventario.push_back(120);
}

// muestra el menu principal de la ferreteria
void mostrarMenuPrincipal() {
    cout << endl;
    cout << "+------------------------------------------------------+" << endl;
    cout << "|        FERRETERIA \"CONSTRU-PUMA\"    |" << endl;
    cout << "+------------------------------------------------------+" << endl;
    cout << "|  1. Modulo de Clientes                               |" << endl;
    cout << "|  2. Modulo de Inventario                             |" << endl;
    cout << "|  3. Modulo Balde de Compras                          |" << endl;
    cout << "|  4. Modulo de Reportes                               |" << endl;
    cout << "|  5. Salir del programa                               |" << endl;
    cout << "+------------------------------------------------------+" << endl;
    cout << "Seleccione una opción: ";
}

// muestra el menu de clientes
void mostrarMenuClientes() {
    cout << endl;
    cout << "+--------------------------------------+" << endl;
    cout << "|          MODULO DE CLIENTES          |" << endl;
    cout << "+--------------------------------------+" << endl;
    cout << "| 1. Ingresar cliente                  |" << endl;
    cout << "| 2. Buscar cliente por nombre         |" << endl;
    cout << "| 3. Mostrar todos los clientes        |" << endl;
    cout << "| 4. Regresar al menu principal        |" << endl;
    cout << "+--------------------------------------+" << endl;
    cout << "Seleccione una opción: ";
}

// muestra el menu de dias de la semana
void mostrarMenuDiasSemana() {
    cout << "\n+--------------------------+" << endl;
    cout << "|     DIA DE LA SEMANA     |" << endl;
    cout << "+--------------------------+" << endl;
    cout << "| 1. Lunes                 |" << endl;
    cout << "| 2. Martes                |" << endl;
    cout << "| 3. Miércoles             |" << endl;
    cout << "| 4. Jueves                |" << endl;
    cout << "| 5. Viernes               |" << endl;
    cout << "| 6. Sábado                |" << endl;
    cout << "| 7. Domingo               |" << endl;
    cout << "+--------------------------+" << endl;
    cout << "Seleccione una opción (1-7): ";
}

// muestra el menu de reportes
void mostrarMenuReportes() {
    cout << endl;
    cout << "+------------------------------------------------+" << endl;
    cout << "|              MODULO DE REPORTES                |" << endl;
    cout << "+------------------------------------------------+" << endl;
    cout << "| 1. Clientes que compraron por tipo de producto |" << endl;
    cout << "| 2. Clientes que pagaron en efectivo            |" << endl;
    cout << "| 3. Resumen general de ventas                   |" << endl;
    cout << "| 4. Volver al menu principal                    |" << endl;
    cout << "+------------------------------------------------+" << endl;
    cout << "Seleccione una opción: ";
}

/* el usuario ingresa los datos del cliente y se
 valida que sean correctos, luego se guardan en los vectores correspondientes */
void ingresarCliente() {
    cin.ignore();
    string nombreIngresado;
    cout << "\nIngrese el nombre completo del cliente (Nombre y Apellido): ";
    getline(cin, nombreIngresado);

    while (!NombreValido(nombreIngresado)) {
        cout << "Nombre inválido. Intente nuevamente (Nombre y Apellido): ";
        getline(cin, nombreIngresado);
    }

    // ingresa la edad del cliente y valida que este entre 14 y 90 años
    int edadIngresada = 0;
    cout << "Ingrese la edad del cliente (14 a 90): ";
    cin >> edadIngresada;
    limpiarEntradaInvalida();

    while (edadIngresada < 14 || edadIngresada > 90) {
        cout << "Edad fuera de rango, ingrese una edad válida (entre 14 y 90): ";
        cin >> edadIngresada;
        limpiarEntradaInvalida();
    }

    // ingresa el sexo del cliente y valida que sea F, f, M o m
    string sexoIngresado;
    cout << "Ingrese el sexo del cliente (F para Femenino / M para Masculino): ";
    cin >> sexoIngresado;
    string sexoMin = convertirMinusculas(sexoIngresado);
    while (sexoMin != "f" && sexoMin != "m") {
        cout << "Género de cliente inválido. Ingrese 'F' para Femenino o 'M' para Masculino: ";
        cin >> sexoIngresado;
        sexoMin = convertirMinusculas(sexoIngresado);
    }

    // Agrega los datos del cliente a los vectores correspondientes
    NombresClientes.push_back(nombreIngresado);
    tiposClientesRegistrados.push_back("Pendiente");
    edadesClientes.push_back(edadIngresada);
    sexosClientes.push_back(sexoMin == "f" ? "F" : "M");

    cout << "\nCliente registrado correctamente. Código asignado: "
         << NombresClientes.size() << endl;
}

/* funcion para buscar un cliente por nombre o parte del nombre,
 ignorando mayusculas y minusculas */
 //se uso metodo de busqueda lineal 
void buscarCliente() {
    if (NombresClientes.empty()) {
        cout << "\nNo hay clientes registrados todavía." << endl;
        return;
    }

    cin.ignore();
    string nombreBuscado;
    cout << "\nIngrese el nombre o parte del nombre a buscar: ";
    getline(cin, nombreBuscado);
    string buscadoMin = convertirMinusculas(nombreBuscado);

    /*.size para obtener el número de elementos en el vector */
    /*actualMin es el nombre del cliente en minúsculas para comparación */  
/*.find para buscar una subcadena de datos dentro del vector  */
    bool encontrado = false;
    for (int i = 0; i < (int)NombresClientes.size(); i++) {
        string actualMin = convertirMinusculas(NombresClientes[i]);
        if (actualMin.find(buscadoMin) != string::npos) { //:npos indica que la subcadena fue encontrada
            cout << "\n--- Cliente encontrado (Código #" << (i + 1) << ") ---" << endl;
            cout << "Nombre completo : " << NombresClientes[i] << endl;
            cout << "Tipo de cliente : " << tiposClientesRegistrados[i] << endl;
            cout << "Edad            : " << edadesClientes[i] << " años" << endl;
            cout << "Sexo            : " << sexosClientes[i] << endl;
            encontrado = true;
        }
    }

    if (!encontrado) {
        cout << "\nNo se encontró ningún cliente con ese nombre." << endl;
    }
}

// funcion para mostrar todos los clientes registrados en el sistema en formato tabla
// no se uso metodo de ordenamiento, se muestran en el orden que fueron ingresados
void mostrarTodosLosClientes() {
    if (NombresClientes.empty()) {
        cout << "\nNo hay clientes registrados." << endl;
        return;
    }

    cout << "\n+--------+--------------------------+-------------+------+------+" << endl;
    cout << "| CODIGO |     NOMBRE COMPLETO      |    TIPO     | EDAD | SEXO |" << endl;
    cout << "+--------+--------------------------+-------------+------+------+" << endl;
    for (int i = 0; i < (int)NombresClientes.size(); i++) {
        //stewd para alinear el texto en columnas y left para alinearlo a la izquierda
        cout << "| " << setw(6) << left << (i + 1)
             << "| " << setw(25) << left << NombresClientes[i]
             << "| " << setw(12) << left << tiposClientesRegistrados[i]
             << "| " << setw(5) << left << edadesClientes[i]
             << "| " << setw(5) << left << sexosClientes[i] << "|" << endl;
        cout << "+--------+--------------------------+-------------+------+------+" << endl;
    }
}

// funcion para gestionar el modulo de clientes
void ModuloClientes() {
    int opcionCliente = 0;
    do {
        mostrarMenuClientes();
        cin >> opcionCliente;
        limpiarEntradaInvalida();

        if (opcionCliente == 4) {
            cout << "Regresando al menu principal..." << endl;
            break;
        }

        if (opcionCliente < 1 || opcionCliente > 4) {
            cout << "Opción no válida. Seleccione una opción entre 1 y 4." << endl;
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

// permite quitar o reducir unidades de un producto dentro de una cotizacion/carrito del balde
// y devuelve esas unidades apartadas al inventario
//idx es el indice del balde de compras que se esta editando
/*no usamos pop_back porque queremos mantener el registro de la 
cotizacion aunque se borren todos los productos*/
void quitarProductoDeBalde(int idxBalde) {
    int cantM = baldeCantMartillo[idxBalde];
    int cantD = baldeCantDestornillador[idxBalde];
    int cantP = baldeCantPala[idxBalde];
    int cantC = baldeCantCintaMetrica[idxBalde];

    if (cantM + cantD + cantP + cantC == 0) {
        cout << "\nEste carrito/cotización no tiene productos para borrar." << endl;
        return;
    }

    cout << "\n+--------+--------------------+-------------+" << endl;
    cout << "| CODIGO |      PRODUCTO      | EN CARRITO  |" << endl;
    cout << "+--------+--------------------+-------------+" << endl;
    if (cantM > 0) {
        cout << "| 1      | " << setw(19) << left << nombresProductosInventario[0]
             << "| " << setw(12) << left << cantM << "|" << endl;
        cout << "+--------+--------------------+-------------+" << endl;
    }
    if (cantD > 0) {
        cout << "| 2      | " << setw(19) << left << nombresProductosInventario[1]
             << "| " << setw(12) << left << cantD << "|" << endl;
        cout << "+--------+--------------------+-------------+" << endl;
    }
    if (cantP > 0) {
        cout << "| 3      | " << setw(19) << left << nombresProductosInventario[2]
             << "| " << setw(12) << left << cantP << "|" << endl;
        cout << "+--------+--------------------+-------------+" << endl;
    }
    if (cantC > 0) {
        cout << "| 4      | " << setw(19) << left << nombresProductosInventario[3]
             << "| " << setw(12) << left << cantC << "|" << endl;
        cout << "+--------+--------------------+-------------+" << endl;
    }

    int codProd = 0;
    cout << "Ingrese el código del producto que desea borrar o editar (1 a 4): ";
    cin >> codProd;
    limpiarEntradaInvalida();
    while (codProd < 1 || codProd > 4) {
        cout << "Error. Ingrese un código entre 1 y 4: ";
        cin >> codProd;
        limpiarEntradaInvalida();
    }

    int pos = codProd - 1;
    int actualEnCarrito = 0;
    if (pos == 0) actualEnCarrito = baldeCantMartillo[idxBalde];
    else if (pos == 1) actualEnCarrito = baldeCantDestornillador[idxBalde];
    else if (pos == 2) actualEnCarrito = baldeCantPala[idxBalde];
    else if (pos == 3) actualEnCarrito = baldeCantCintaMetrica[idxBalde];

    if (actualEnCarrito <= 0) {
        cout << "Ese producto no está en el carrito." << endl;
        return;
    }

    int cantQuitar = 0;
    cout << "¿Cuántas unidades desea quitar? (1 a " << actualEnCarrito << "): ";
    cin >> cantQuitar;
    limpiarEntradaInvalida();
    while (cantQuitar < 1 || cantQuitar > actualEnCarrito) {
        cout << "Error. Ingrese una cantidad entre 1 y " << actualEnCarrito << ": ";
        cin >> cantQuitar;
        limpiarEntradaInvalida();
    }

    if (pos == 0) baldeCantMartillo[idxBalde] -= cantQuitar;
    else if (pos == 1) baldeCantDestornillador[idxBalde] -= cantQuitar;
    else if (pos == 2) baldeCantPala[idxBalde] -= cantQuitar;
    else if (pos == 3) baldeCantCintaMetrica[idxBalde] -= cantQuitar;

    // devuelve las unidades retiradas de la cotizacion al inventario
    existenciasProductosInventario[pos] += cantQuitar;

    double nuevoSubtotal = (baldeCantMartillo[idxBalde] * preciosProductosInventario[0]) +
                           (baldeCantDestornillador[idxBalde] * preciosProductosInventario[1]) +
                           (baldeCantPala[idxBalde] * preciosProductosInventario[2]) +
                           (baldeCantCintaMetrica[idxBalde] * preciosProductosInventario[3]);

    cout << "Producto(s) eliminado(s) del carrito exitosamente." << endl;
    cout << "Nuevo subtotal acumulado en cotización #" << (idxBalde + 1) << ": L. " << nuevoSubtotal << endl;
}

// muestra la tabla de inventario con bordes y existencias reales (rebajadas por cotizaciones activas)
void mostrarTablaInventario() {
    cout << fixed << setprecision(2);
    cout << endl;
    cout << "+--------+--------------------+-----------------+-------------+" << endl;
    cout << "| CODIGO |      PRODUCTO      |  PRECIO UNID.   | DISPONIBLES |" << endl;
    cout << "+--------+--------------------+-----------------+-------------+" << endl;
    for (int i = 0; i < (int)nombresProductosInventario.size(); i++) {
        cout << "| " << setw(7) << left << (i + 1)
             << "| " << setw(19) << left << nombresProductosInventario[i]
             << "| L. " << setw(13) << left << preciosProductosInventario[i]
             << "| " << setw(12) << left << existenciasProductosInventario[i] << "|" << endl;
        cout << "+--------+--------------------+-----------------+-------------+" << endl;
    }
}

// declaracion adelantada de facturacion
void facturacion(int idxBaldePreseleccionado);

// modulo de inventario: muestra productos y permite agregar/quitar cotizacion/carrito al balde de compras
void ModuloInventario() {
    mostrarTablaInventario();
 
    //opcion Inv = opcion de inventario, para agregar productos al balde de compras
    int opcionInv = 0;
    cout << "\nDesea agregar producto a balde de compras? (1 = Sí, 2 = No): ";
    cin >> opcionInv;
    limpiarEntradaInvalida();
    while (opcionInv != 1 && opcionInv != 2) {
        cout << "Error. Ingrese 1 para Sí o 2 para No: ";
        cin >> opcionInv;
        limpiarEntradaInvalida();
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
    cout << "\nIngrese el código del cliente que desea elegir para su cotización/factura (1 a "
         << totalClientes << "): ";
    cin >> codigoCliente;
    limpiarEntradaInvalida();
    while (codigoCliente < 1 || codigoCliente > totalClientes) {
        cout << "Error. Código de cliente inválido. Ingrese un código entre 1 y "
             << totalClientes << ": ";
        cin >> codigoCliente;
        limpiarEntradaInvalida();
    }

    int idxCliente = codigoCliente - 1;
    int idxBalde = crearRegistroBalde(idxCliente);

    int agregarMas = 1;
    double subtotalActual = 0.0;

    while (agregarMas == 1) {
        mostrarTablaInventario();

        int codProd = 0;
        cout << "Ingrese el código de producto (1 a 4): ";
        cin >> codProd;
        limpiarEntradaInvalida();
        while (codProd < 1 || codProd > 4) {
            cout << "Error. Código de producto inválido (debe ser entre 1 y 4): ";
            cin >> codProd;
            limpiarEntradaInvalida();
        }

        int posProd = codProd - 1;
        int maxDisp = existenciasProductosInventario[posProd];

        if (maxDisp <= 0) {
            cout << "Error. No hay existencias disponibles para " << nombresProductosInventario[posProd] << "." << endl;
        } else {
            int cantIngresada = 0;
            cout << "Ingrese la cantidad a agregar (Disponible: " << maxDisp << "): ";
            cin >> cantIngresada;
            limpiarEntradaInvalida();
            while (cantIngresada <= 0 || cantIngresada > maxDisp) {
                cout << "Error. Cantidad inválida o sobrepasa las unidades disponibles (" << maxDisp << "). Intente de nuevo: ";
                cin >> cantIngresada;
                limpiarEntradaInvalida();
            }

            if (posProd == 0) baldeCantMartillo[idxBalde] += cantIngresada;
            else if (posProd == 1) baldeCantDestornillador[idxBalde] += cantIngresada;
            else if (posProd == 2) baldeCantPala[idxBalde] += cantIngresada;
            else if (posProd == 3) baldeCantCintaMetrica[idxBalde] += cantIngresada;

            // Rebaja de inmediato las unidades apartadas en la cotizacion del inventario
            existenciasProductosInventario[posProd] -= cantIngresada;

            cout << "producto(s) agregado(s) exitosamente" << endl;

            double subProd = cantIngresada * preciosProductosInventario[posProd];
            cout << nombresProductosInventario[posProd]
                 << " cant " << cantIngresada
                 << " x precio " << preciosProductosInventario[posProd]
                 << " = " << subProd << endl;
        }

        subtotalActual = (baldeCantMartillo[idxBalde] * preciosProductosInventario[0]) +
                         (baldeCantDestornillador[idxBalde] * preciosProductosInventario[1]) +
                         (baldeCantPala[idxBalde] * preciosProductosInventario[2]) +
                         (baldeCantCintaMetrica[idxBalde] * preciosProductosInventario[3]);
        cout << "Total acumulado en cotización #" << (idxBalde + 1)
             << " (" << NombresClientes[idxCliente] << "): L. " << subtotalActual << endl;

        // Opcion para borrar o reducir un producto del carrito actual
        int borrarAlgo = 0;
        cout << "\n¿Desea editar/borrar algún producto de esta cotización? (1 = Sí, 2 = No): ";
        cin >> borrarAlgo;
        limpiarEntradaInvalida();
        while (borrarAlgo != 1 && borrarAlgo != 2) {
            cout << "Error. Ingrese 1 para Sí o 2 para No: ";
            cin >> borrarAlgo;
            limpiarEntradaInvalida();
        }
        if (borrarAlgo == 1) {
            quitarProductoDeBalde(idxBalde);
        }

        cout << "\nDesea seguir agregando más productos? (1 = Sí, 2 = No): ";
        cin >> agregarMas;
        limpiarEntradaInvalida();
        while (agregarMas != 1 && agregarMas != 2) {
            cout << "Error. Ingrese 1 para Sí o 2 para No: ";
            cin >> agregarMas;
            limpiarEntradaInvalida();
        }
    }

    int totalUnidadesBalde = baldeCantMartillo[idxBalde] + baldeCantDestornillador[idxBalde] +
                            baldeCantPala[idxBalde] + baldeCantCintaMetrica[idxBalde];
    if (totalUnidadesBalde == 0) {
        baldeFacturado[idxBalde] = true;
        cout << "\nNo quedaron productos en el carrito. Cotización vacía descartada." << endl;
        return;
    }

    cout << "\n[GUARDADO] Cotización #" << (idxBalde + 1)
         << " guardada en el balde de compras para " << NombresClientes[idxCliente]
         << " (" << totalUnidadesBalde << " unidades apartadas en inventario)." << endl;

    int siguientePaso = 0;
    cout << "\nSeleccione siguiente paso:" << endl;
    cout << "1. Volver al menu principal (para agregar más clientes o cotizaciones)" << endl;
    cout << "2. Ir a pagar " << endl;
    cout << "Opción (1 o 2): ";
    cin >> siguientePaso;
    limpiarEntradaInvalida();
    while (siguientePaso != 1 && siguientePaso != 2) {
        cout << "Error. Ingrese 1 para menu principal o 2 para ir a pagar: ";
        cin >> siguientePaso;
        limpiarEntradaInvalida();
    }

    if (siguientePaso == 2) {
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
    archivo << "+-------------------------------------------------------------------------+" << endl;
    archivo << "|              FERRETERIA \"CONSTRU-PUMA\" - FACTURA #" << setw(15) << left << numFactura << "|" << endl;
    archivo << "+-------------------------------------------------------------------------+" << endl;
    archivo << "| Fecha: " << setw(12) << left << fechaBIOS
            << "| Hora  (24h): " << setw(28) << left << horaBIOS << "|" << endl;
    archivo << "| Código Cliente : " << setw(54) << left << codigoCliente << "|" << endl;
    archivo << "| Nombre Cliente : " << setw(54) << left << nombreCliente << "|" << endl;
    archivo << "| Edad           : " << setw(54) << left << (to_string(edadCliente) + " años") << "|" << endl;
    archivo << "| Sexo           : " << setw(54) << left << sexoCliente << "|" << endl;
    archivo << "| Tipo Cliente   : " << setw(54) << left << tipoIdentificado << "|" << endl;
    archivo << "+--------+--------------------+---------------+----------+-------------+" << endl;
    archivo << "| CODIGO |      PRODUCTO      |  PRECIO UNID. | CANTIDAD |    TOTAL    |" << endl;
    archivo << "+--------+--------------------+---------------+----------+-------------+" << endl;

    if (cantM > 0) {
        archivo << "| " << setw(7) << left << 1
                << "| " << setw(19) << left << nombresProductosInventario[0]
                << "| L. " << setw(11) << left << preciosProductosInventario[0]
                << "| " << setw(9) << left << cantM
                << "| L. " << setw(9) << left << (cantM * preciosProductosInventario[0]) << " |" << endl;
        archivo << "+--------+--------------------+---------------+----------+-------------+" << endl;
    }
    if (cantD > 0) {
        archivo << "| " << setw(7) << left << 2
                << "| " << setw(19) << left << nombresProductosInventario[1]
                << "| L. " << setw(11) << left << preciosProductosInventario[1]
                << "| " << setw(9) << left << cantD
                << "| L. " << setw(9) << left << (cantD * preciosProductosInventario[1]) << " |" << endl;
        archivo << "+--------+--------------------+---------------+----------+-------------+" << endl;
    }
    if (cantP > 0) {
        archivo << "| " << setw(7) << left << 3
                << "| " << setw(19) << left << nombresProductosInventario[2]
                << "| L. " << setw(11) << left << preciosProductosInventario[2]
                << "| " << setw(9) << left << cantP
                << "| L. " << setw(9) << left << (cantP * preciosProductosInventario[2]) << " |" << endl;
        archivo << "+--------+--------------------+---------------+----------+-------------+" << endl;
    }
    if (cantC > 0) {
        archivo << "| " << setw(7) << left << 4
                << "| " << setw(19) << left << nombresProductosInventario[3]
                << "| L. " << setw(11) << left << preciosProductosInventario[3]
                << "| " << setw(9) << left << cantC
                << "| L. " << setw(9) << left << (cantC * preciosProductosInventario[3]) << " |" << endl;
        archivo << "+--------+--------------------+---------------+----------+-------------+" << endl;
    }

    archivo << "Subtotal       : L. " << subtotal << endl;
    if (descuentoPct > 0.0) {
        archivo << "Descuento (" << descuentoPct << "%): -L. " << montoDescuento << endl;
    }
    archivo << "ISV (15%)      : +L. " << impuestoISV << endl;
    archivo << "Método de pago : " << metodoPago << endl;
    if (metodoPago == "Efectivo") {
        archivo << "Cambio         : L. " << cambio << endl;
    }
    archivo << "Total pagado   : L. " << totalPagar << endl;
    archivo << "===========================================================================" << endl;
    archivo << "                           Gracias por su compra                           " << endl;
    archivo << "===========================================================================" << endl;

    archivo.close();
    cout << "[ARCHIVO GENERADO] Factura guardada en " << nombreArchivo << endl;
}

// muestra las cotizaciones / registros guardados en el carrito o balde de compras en tabla
void mostrarHistorialBalde() {
    cout << fixed << setprecision(2);
    cout << "\n+--------+--------------------------+----------+--------------+-------------+" << endl;
    cout << "| CODIGO |         CLIENTE          | UNIDADES |   SUBTOTAL   |   ESTADO    |" << endl;
    cout << "+--------+--------------------------+----------+--------------+-------------+" << endl;
    for (int i = 0; i < (int)baldeIndiceCliente.size(); i++) {
        int cIdx = baldeIndiceCliente[i];
        int totProd = baldeCantMartillo[i] + baldeCantDestornillador[i] + baldeCantPala[i] + baldeCantCintaMetrica[i];
        double subCot = (baldeCantMartillo[i] * preciosProductosInventario[0]) +
                        (baldeCantDestornillador[i] * preciosProductosInventario[1]) +
                        (baldeCantPala[i] * preciosProductosInventario[2]) +
                        (baldeCantCintaMetrica[i] * preciosProductosInventario[3]);
        cout << "| " << setw(7) << left << (i + 1)
             << "| " << setw(25) << left << NombresClientes[cIdx]
             << "| " << setw(9) << left << totProd
             << "| L. " << setw(10) << left << subCot
             << "| " << setw(12) << left << (baldeFacturado[i] ? "Facturado" : "Pendiente") << "|" << endl;
        cout << "+--------+--------------------------+----------+--------------+-------------+" << endl;
    }
}

// Modulo de facturacion: permite elegir cotizacion por codigo, valida tipo por unidades y emite factura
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
        cout << "\nSeleccione el código de la cotización/carrito a facturar (1 a "
             << baldeIndiceCliente.size() << "): ";
        cin >> indiceElegido;
        limpiarEntradaInvalida();
        while (indiceElegido < 1 || indiceElegido > (int)baldeIndiceCliente.size() || baldeFacturado[indiceElegido - 1]) {
            cout << "Error. Seleccione un código pendiente válido (1 a "
                 << baldeIndiceCliente.size() << "): ";
            cin >> indiceElegido;
            limpiarEntradaInvalida();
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

    // solicita metodo de pago (opcion de tarjeta de credito con char: '1' Visa, '2' Mastercard)
    int tipoPago = 0;
    char marcaTarjeta = ' ';
    string nombreMarcaTarjeta = "";
    string nombreMetodoPago = "";

    cout << "\n+------------------------+" << endl;
    cout << "|    METODOS DE PAGO     |" << endl;
    cout << "+------------------------+" << endl;
    cout << "| 1. Efectivo            |" << endl;
    cout << "| 2. Tarjeta de crédito  |" << endl;
    cout << "| 3. Tarjeta de débito   |" << endl;
    cout << "+------------------------+" << endl;
    cout << "Seleccione método de pago (1-3): ";
    cin >> tipoPago;
    limpiarEntradaInvalida();

    while (tipoPago < 1 || tipoPago > 3) {
        cout << "Método de pago inválido. Seleccione 1, 2 o 3: ";
        cin >> tipoPago;
        limpiarEntradaInvalida();
    }

    if (tipoPago == 1) {
        nombreMetodoPago = "Efectivo";
    } else if (tipoPago == 2) {
        nombreMetodoPago = "Tarjeta de crédito";
        cout << "\n+--------------------------+" << endl;
        cout << "|   MARCA TARJETA CREDITO  |" << endl;
        cout << "+--------------------------+" << endl;
        cout << "| 1. Visa                  |" << endl;
        cout << "| 2. Mastercard            |" << endl;
        cout << "+--------------------------+" << endl;
        cout << "Seleccione la marca de tarjeta de crédito (1 o 2): ";
        cin >> marcaTarjeta;
        limpiarEntradaInvalida();

        while (marcaTarjeta < '1' || marcaTarjeta > '2') {
            cout << "Opción no válida. Ingrese 1 (Visa) o 2 (Mastercard): ";
            cin >> marcaTarjeta;
            limpiarEntradaInvalida();
        }

        if (marcaTarjeta == '1') {
            nombreMarcaTarjeta = "Visa";
        } else {
            nombreMarcaTarjeta = "Mastercard";
        }
        nombreMetodoPago = "Tarjeta de crédito (" + nombreMarcaTarjeta + ")";
    } else if (tipoPago == 3) {
        if (tipoIdentificado != "Mayorista") {
            cout << "\nLa tarjeta de débito solo se acepta para clientes de tipo Mayorista (6 a 12 unidades). Compra cancelada." << endl;
            return;
        }
        nombreMetodoPago = "Tarjeta de débito";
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
            cout << "+2% Detalle (" << diaSemanaGlobal << " con Cinta métrica)" << endl;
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

    // Empresa (13 o mas unidades): 8% lunes con tarjeta de credito VISA ('1')
    if (tipoIdentificado == "Empresa" && totalProductosComprados >= 13) {
        if (diaSemanaGlobal == "lunes" && tipoPago == 2 && marcaTarjeta == '1') {
            descuento += 8.0;
            huboDescuento = true;
            cout << "+8% Empresa (lunes con tarjeta de crédito VISA)" << endl;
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
        limpiarEntradaInvalida();
        while (montoRecibido < totalPagar) {
            cout << "El efectivo recibido es insuficiente. Debe ser mayor o igual a L. "
                 << totalPagar << ". Ingrese nuevamente: L. ";
            cin >> montoRecibido;
            limpiarEntradaInvalida();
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
        cout << "Ingrese el monto exacto a cargar a tarjeta " << nombreMarcaTarjeta << ": L. ";
        cin >> montoTarjeta;
        limpiarEntradaInvalida();
        while (fabs(montoTarjeta - totalPagar) > 0.009) {
            cout << "El monto ingresado no coincide con el total a pagar (L. "
                 << totalPagar << "). Ingrese nuevamente: L. ";
            cin >> montoTarjeta;
            limpiarEntradaInvalida();
        }
        cout << "Compra confirmada con tarjeta " << nombreMarcaTarjeta << "." << endl;
    } else if (tipoPago == 3) {
        cout << "\nTotal a pagar: L. " << totalPagar << endl;
        cout << "Compra confirmada con tarjeta de débito." << endl;
    }

    // las unidades ya fueron rebajadas al apartar en la cotizacion; aqui solo se marca facturada y se registra en reportes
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
    cout << "\n+-------------------------------------------------------------------------+" << endl;
    cout << "|                FACTURA - FERRETERIA \"CONSTRU-PUMA\"                      |" << endl;
    cout << "+-------------------------------------------------------------------------+" << endl;
    cout << "| Fecha   : " << setw(15) << left << fechaBIOS
         << "| Hora (24h): " << setw(22) << left << horaBIOS << "|" << endl;
    cout << "| Código Cliente : " << setw(54) << left << codigoCliente << "|" << endl;
    cout << "| Nombre Cliente : " << setw(54) << left << nombreCliente << "|" << endl;
    cout << "| Edad           : " << setw(54) << left << (to_string(edadCliente) + " años") << "|" << endl;
    cout << "| Sexo           : " << setw(54) << left << sexoCliente << "|" << endl;
    cout << "| Tipo Cliente   : " << setw(54) << left << tipoIdentificado << "|" << endl;
    cout << "+--------+--------------------+---------------+----------+-------------+" << endl;
    cout << "| CODIGO |      PRODUCTO      |  PRECIO UNID. | CANTIDAD |    TOTAL    |" << endl;
    cout << "+--------+--------------------+---------------+----------+-------------+" << endl;

    if (cantMartillo > 0) {
        cout << "| " << setw(7) << left << 1
             << "| " << setw(19) << left << nombresProductosInventario[0]
             << "| L. " << setw(11) << left << preciosProductosInventario[0]
             << "| " << setw(9) << left << cantMartillo
             << "| L. " << setw(9) << left << (cantMartillo * preciosProductosInventario[0]) << " |" << endl;
        cout << "+--------+--------------------+---------------+----------+-------------+" << endl;
    }
    if (cantDestornillador > 0) {
        cout << "| " << setw(7) << left << 2
             << "| " << setw(19) << left << nombresProductosInventario[1]
             << "| L. " << setw(11) << left << preciosProductosInventario[1]
             << "| " << setw(9) << left << cantDestornillador
             << "| L. " << setw(9) << left << (cantDestornillador * preciosProductosInventario[1]) << " |" << endl;
        cout << "+--------+--------------------+---------------+----------+-------------+" << endl;
    }
    if (cantPala > 0) {
        cout << "| " << setw(7) << left << 3
             << "| " << setw(19) << left << nombresProductosInventario[2]
             << "| L. " << setw(11) << left << preciosProductosInventario[2]
             << "| " << setw(9) << left << cantPala
             << "| L. " << setw(9) << left << (cantPala * preciosProductosInventario[2]) << " |" << endl;
        cout << "+--------+--------------------+---------------+----------+-------------+" << endl;
    }
    if (cantCintaMetrica > 0) {
        cout << "| " << setw(7) << left << 4
             << "| " << setw(19) << left << nombresProductosInventario[3]
             << "| L. " << setw(11) << left << preciosProductosInventario[3]
             << "| " << setw(9) << left << cantCintaMetrica
             << "| L. " << setw(9) << left << (cantCintaMetrica * preciosProductosInventario[3]) << " |" << endl;
        cout << "+--------+--------------------+---------------+----------+-------------+" << endl;
    }

    cout << "Subtotal       : L. " << subtotal << endl;
    if (descuento > 0.0) {
        cout << "Descuento (" << descuento << "%): -L. " << montoDescuento << endl;
    }
    cout << "ISV (15%)      : +L. " << impuestoISV << endl;
    cout << "Método de pago : " << nombreMetodoPago << endl;
    if (tipoPago == 1) {
        cout << "Cambio         : L. " << cambio << endl;
    }
    cout << "Total pagado   : L. " << totalPagar << endl;
    cout << "===========================================================================" << endl;

    generarArchivoFacturaTXT(contadorFacturasEmitidas, fechaBIOS, horaBIOS,
                           codigoCliente, nombreCliente, edadCliente, sexoCliente,
                           tipoIdentificado, cantMartillo, cantDestornillador,
                           cantPala, cantCintaMetrica, subtotal, descuento,
                           montoDescuento, impuestoISV, totalPagar, nombreMetodoPago, cambio);

    cout << "\nGracias por su compra" << endl;
}

// modulo para revisar, editar o facturar cotizaciones guardadas en el balde de compras
void ModuloBaldeCompras() {
    if (baldeIndiceCliente.empty()) {
        cout << "\nEl balde de compras está vacío." << endl;
        return;
    }

    int opcionBalde = 0;
    do {
        mostrarHistorialBalde();
        cout << "\n+------------------------------------------------------+" << endl;
        cout << "| 1. Facturar una cotización                           |" << endl;
        cout << "| 2. Editar/borrar producto de una cotización pendiente|" << endl;
        cout << "| 3. Volver al menu principal                          |" << endl;
        cout << "+------------------------------------------------------+" << endl;
        cout << "Seleccione una opción (1-3): ";
        cin >> opcionBalde;
        limpiarEntradaInvalida();

        while (opcionBalde < 1 || opcionBalde > 3) {
            cout << "Error. Seleccione una opción válida (1-3): ";
            cin >> opcionBalde;
            limpiarEntradaInvalida();
        }

        if (opcionBalde == 1) {
            facturacion(-1);
        } else if (opcionBalde == 2) {
            bool hayPendientes = false;
            for (int i = 0; i < (int)baldeIndiceCliente.size(); i++) {
                int tot = baldeCantMartillo[i] + baldeCantDestornillador[i] + baldeCantPala[i] + baldeCantCintaMetrica[i];
                if (!baldeFacturado[i] && tot > 0) {
                    hayPendientes = true;
                    break;
                }
            }
            if (!hayPendientes) {
                cout << "\nNo hay cotizaciones pendientes con productos para editar." << endl;
            } else {
                int indiceEditar = 0;
                cout << "Ingrese el código de la cotización pendiente a editar (1 a "
                     << baldeIndiceCliente.size() << "): ";
                cin >> indiceEditar;
                limpiarEntradaInvalida();
                while (indiceEditar < 1 || indiceEditar > (int)baldeIndiceCliente.size() || baldeFacturado[indiceEditar - 1]) {
                    cout << "Error. Seleccione un código pendiente válido (1 a "
                         << baldeIndiceCliente.size() << "): ";
                    cin >> indiceEditar;
                    limpiarEntradaInvalida();
                }
                int idxEditar = indiceEditar - 1;
                quitarProductoDeBalde(idxEditar);

                int quedanUnidades = baldeCantMartillo[idxEditar] + baldeCantDestornillador[idxEditar] +
                                     baldeCantPala[idxEditar] + baldeCantCintaMetrica[idxEditar];
                if (quedanUnidades == 0) {
                    baldeFacturado[idxEditar] = true;
                    cout << "La cotización quedó en 0 unidades y se marcó como cerrada." << endl;
                }
            }
        }
    } while (opcionBalde != 3);
}

// MODULO 4: REPORTES (en formato tabla y con exportacion .txt en resumen general)

void reporteClientesPorProducto() {
    cout << "\n+----------------------+-----------------------------------+" << endl;
    cout << "|       PRODUCTO       |              CLIENTE              |" << endl;
    cout << "+----------------------+-----------------------------------+" << endl;

    if (clientesCompraronMartillo.empty()) {
        cout << "| " << setw(21) << left << "Martillo"
             << "| " << setw(34) << left << "(Ningún cliente)" << "|" << endl;
        cout << "+----------------------+-----------------------------------+" << endl;
    } else {
        for (int i = 0; i < (int)clientesCompraronMartillo.size(); i++) {
            cout << "| " << setw(21) << left << "Martillo"
                 << "| " << setw(34) << left << clientesCompraronMartillo[i] << "|" << endl;
            cout << "+----------------------+-----------------------------------+" << endl;
        }
    }

    if (clientesCompraronDestornillador.empty()) {
        cout << "| " << setw(21) << left << "Destornillador"
             << "| " << setw(34) << left << "(Ningún cliente)" << "|" << endl;
        cout << "+----------------------+-----------------------------------+" << endl;
    } else {
        for (int i = 0; i < (int)clientesCompraronDestornillador.size(); i++) {
            cout << "| " << setw(21) << left << "Destornillador"
                 << "| " << setw(34) << left << clientesCompraronDestornillador[i] << "|" << endl;
            cout << "+----------------------+-----------------------------------+" << endl;
        }
    }

    if (clientesCompraronPala.empty()) {
        cout << "| " << setw(21) << left << "Pala"
             << "| " << setw(34) << left << "(Ningún cliente)" << "|" << endl;
        cout << "+----------------------+-----------------------------------+" << endl;
    } else {
        for (int i = 0; i < (int)clientesCompraronPala.size(); i++) {
            cout << "| " << setw(21) << left << "Pala"
                 << "| " << setw(34) << left << clientesCompraronPala[i] << "|" << endl;
            cout << "+----------------------+-----------------------------------+" << endl;
        }
    }

    if (clientesCompraronCintaMetrica.empty()) {
        cout << "| " << setw(21) << left << "Cinta métrica"
             << "| " << setw(34) << left << "(Ningún cliente)" << "|" << endl;
        cout << "+----------------------+-----------------------------------+" << endl;
    } else {
        for (int i = 0; i < (int)clientesCompraronCintaMetrica.size(); i++) {
            cout << "| " << setw(21) << left << "Cinta métrica"
                 << "| " << setw(34) << left << clientesCompraronCintaMetrica[i] << "|" << endl;
            cout << "+----------------------+-----------------------------------+" << endl;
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
    cout << "+------+----------------------------+-----------------+" << endl;
    cout << "|  N°  |          CLIENTE           |   MONTO (L.)    |" << endl;
    cout << "+------+----------------------------+-----------------+" << endl;
    for (int i = 0; i < (int)clientesPagaronEfectivo.size(); i++) {
        cout << "| " << setw(5) << left << (i + 1)
             << "| " << setw(27) << left << clientesPagaronEfectivo[i]
             << "| L. " << setw(13) << left << montosPagadosEfectivo[i] << "|" << endl;
        cout << "+------+----------------------------+-----------------+" << endl;
    }
}

void reporteResumenGeneral() {
    cout << fixed << setprecision(2);
    cout << "\n+------------------------------------+-----------------+" << endl;
    cout << "|              CONCEPTO              |      VALOR      |" << endl;
    cout << "+------------------------------------+-----------------+" << endl;
    cout << "| " << setw(35) << left << "Total de clientes registrados"
         << "| " << setw(16) << left << NombresClientes.size() << "|" << endl;
    cout << "+------------------------------------+-----------------+" << endl;
    cout << "| " << setw(35) << left << "Total de facturas emitidas"
         << "| " << setw(16) << left << contadorFacturasEmitidas << "|" << endl;
    cout << "+------------------------------------+-----------------+" << endl;
    cout << "| " << setw(35) << left << "Acumulado de ventas (L.)"
         << "| L. " << setw(13) << left << acumuladorVentasTotales << "|" << endl;
    cout << "+------------------------------------+-----------------+" << endl;

    string fechaBIOS = "";
    string horaBIOS = "";
    obtenerFechaHoraBIOS(fechaBIOS, horaBIOS);

    ofstream archivoResumen("Resumen_General_Ventas.txt");
    if (archivoResumen.is_open()) {
        archivoResumen << fixed << setprecision(2);
        archivoResumen << "+------------------------------------------------------+" << endl;
        archivoResumen << "|        RESUMEN GENERAL DE VENTAS - CONSTRU-PUMA      |" << endl;
        archivoResumen << "+------------------------------------------------------+" << endl;
        archivoResumen << "Fecha: " << fechaBIOS << " | Hora(24h): " << horaBIOS << endl;
        archivoResumen << "+------------------------------------+-----------------+" << endl;
        archivoResumen << "|              CONCEPTO              |      VALOR      |" << endl;
        archivoResumen << "+------------------------------------+-----------------+" << endl;
        archivoResumen << "| " << setw(35) << left << "Total de clientes registrados"
                       << "| " << setw(16) << left << NombresClientes.size() << "|" << endl;
        archivoResumen << "+------------------------------------+-----------------+" << endl;
        archivoResumen << "| " << setw(35) << left << "Total de facturas emitidas"
                       << "| " << setw(16) << left << contadorFacturasEmitidas << "|" << endl;
        archivoResumen << "+------------------------------------+-----------------+" << endl;
        archivoResumen << "| " << setw(35) << left << "Acumulado de ventas (L.)"
                       << "| L. " << setw(13) << left << acumuladorVentasTotales << "|" << endl;
        archivoResumen << "+------------------------------------+-----------------+" << endl;
        archivoResumen.close();
        cout << "[ARCHIVO GENERADO] Resumen guardado en Resumen_General_Ventas.txt" << endl;
    }
}

void ModuloReportes() {
    if (contadorFacturasEmitidas <= 0) {
        cout << "\n======================================================" << endl;
        cout << "ALERTA - REPORTES NO DISPONIBLES" << endl;
        cout << "Aún no se ha realizado ninguna compra en el sistema." << endl;
        cout << "Debe emitir al menos una factura para ver los reportes." << endl;
        cout << "======================================================" << endl;
        return;
    }

    int opcionReporte = 0;
    do {
        mostrarMenuReportes();
        cin >> opcionReporte;
        limpiarEntradaInvalida();

        if (opcionReporte == 4) {
            cout << "Volviendo al menu principal..." << endl;
            break;
        }

        if (opcionReporte < 1 || opcionReporte > 4) {
            cout << "Opción no válida. Seleccione una opción entre 1 y 4." << endl;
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
    configurarConsolaUTF8();
    inventarioBase();

    int opcionDia = 0;
    mostrarMenuDiasSemana();
    cin >> opcionDia;
    limpiarEntradaInvalida();
    diaSemanaGlobal = MenuDiaSemana(opcionDia);
    while (diaSemanaGlobal == "") {
        cout << "Error. Día inválido (menor que 1 o mayor que 7). Ingrese 1 a 7: ";
        cin >> opcionDia;
        limpiarEntradaInvalida();
        diaSemanaGlobal = MenuDiaSemana(opcionDia);
    }

    int opcionPrincipal = 0;
    do {
        mostrarMenuPrincipal();
        cin >> opcionPrincipal;
        limpiarEntradaInvalida();

        if (opcionPrincipal < 1 || opcionPrincipal > 5) {
            cout << "\nOpción no válida. Ingrese una opción entre 1 y 5." << endl;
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
