#include <iostream>
#include <fstream>
#include <string>
using namespace std;


double calcularSubtotal(int cantidad, double precio) {
    return cantidad * precio;
}

double calcularDescuento(double subtotal, int tipoPago) {
    double descuento = 0;

    if (subtotal >= 500)
        descuento += subtotal * 0.05;

    if (tipoPago == 1 && subtotal >= 300)
        descuento += subtotal * 0.02;

    return descuento;
}

double calcularTotal(double subtotal, double descuento) {
    return subtotal - descuento;
}


void mostrarMenu() {
    cout << "\n===== SISTEMA DE VENTAS =====\n";
    cout << "1. Registrar venta\n";
    cout << "2. Mostrar ventas\n";
    cout << "3. Reporte general\n";
    cout << "4. Buscar ventas por monto\n";
    cout << "5. Salir\n";
    cout << "Seleccione una opcion: ";
}

void registrarVenta() {
    ofstream archivo("ventas.txt", ios::app);

    if (!archivo) {
        cout << "Error al abrir archivo\n";
        return;
    }

    string cliente, producto;
    int cantidad, tipoPago;
    double precio;

    cout << "\n--- REGISTRAR VENTA ---\n";

    cout << "Nombre del cliente: ";
    cin.ignore();
    getline(cin, cliente);

    cout << "Producto: ";
    getline(cin, producto);

 
    while (true) {
        cout << "Cantidad: ";
        cin >> cantidad;
        if (cantidad > 0) break;
        cout << "Error: debe ser mayor que 0\n";
    }

    
    while (true) {
        cout << "Precio: ";
        cin >> precio;
        if (precio > 0) break;
        cout << "Error: debe ser mayor que 0\n";
    }

  
    while (true) {
        cout << "Tipo de pago (1=Efectivo, 2=Tarjeta, 3=Transferencia): ";
        cin >> tipoPago;

        if (tipoPago >= 1 && tipoPago <= 3)
            break;
        else
            cout << "Opcion invalida\n";
    }

    double subtotal = calcularSubtotal(cantidad, precio);
    double descuento = calcularDescuento(subtotal, tipoPago);
    double total = calcularTotal(subtotal, descuento);

    string pagoStr;
    if (tipoPago == 1) pagoStr = "Efectivo";
    else if (tipoPago == 2) pagoStr = "Tarjeta";
    else pagoStr = "Transferencia";

    archivo << cliente << "," << producto << "," << cantidad << ","
            << precio << "," << subtotal << "," << descuento << ","
            << total << "," << pagoStr << "\n";

    archivo.close();

    cout << "Venta guardada correctamente\n";
}

void mostrarVentas() {
    ifstream archivo("ventas.txt");
    string linea;

    cout << "\n--- LISTA DE VENTAS ---\n";

    if (!archivo) {
        cout << "No hay ventas registradas\n";
        return;
    }

    while (getline(archivo, linea)) {
        cout << linea << endl;
    }

    archivo.close();
}

void reporteGeneral() {
    ifstream archivo("ventas.txt");

    if (!archivo) {
        cout << "No hay datos\n";
        return;
    }

    string cliente, producto, pago;
    int cantidad, totalVentas = 0;
    double precio, subtotal, descuento, total;
    double sumaTotal = 0;

    int efectivo = 0, tarjeta = 0, transferencia = 0, conDescuento = 0;

    while (archivo >> cliente) {
        archivo.ignore();
        getline(archivo, producto, ',');
        archivo >> cantidad;
        archivo.ignore();
        archivo >> precio;
        archivo.ignore();
        archivo >> subtotal;
        archivo.ignore();
        archivo >> descuento;
        archivo.ignore();
        archivo >> total;
        archivo.ignore();
        getline(archivo, pago);

        totalVentas++;
        sumaTotal += total;

        if (pago == "Efectivo") efectivo++;
        else if (pago == "Tarjeta") tarjeta++;
        else transferencia++;

        if (descuento > 0) conDescuento++;
    }

    cout << "\n--- REPORTE GENERAL ---\n";
    cout << "Total ventas: " << totalVentas << endl;
    cout << "Suma total: Q " << sumaTotal << endl;

    if (totalVentas > 0)
        cout << "Promedio: Q " << sumaTotal / totalVentas << endl;

    cout << "Efectivo: " << efectivo << endl;
    cout << "Tarjeta: " << tarjeta << endl;
    cout << "Transferencia: " << transferencia << endl;
    cout << "Ventas con descuento: " << conDescuento << endl;

    archivo.close();
}

void buscarPorMonto() {
    ifstream archivo("ventas.txt");

    if (!archivo) {
        cout << "No hay datos\n";
        return;
    }

    double monto;
    cout << "Ingrese monto minimo: ";
    cin >> monto;

    string cliente, producto, pago;
    int cantidad;
    double precio, subtotal, descuento, total;

    cout << "\n--- RESULTADOS ---\n";

    while (archivo >> cliente) {
        archivo.ignore();
        getline(archivo, producto, ',');
        archivo >> cantidad;
        archivo.ignore();
        archivo >> precio;
        archivo.ignore();
        archivo >> subtotal;
        archivo.ignore();
        archivo >> descuento;
        archivo.ignore();
        archivo >> total;
        archivo.ignore();
        getline(archivo, pago);

        if (total < monto)
            continue;

        cout << cliente << " - " << producto << " - Q" << total << endl;
    }

    archivo.close();
}


int main() {
    int opcion;

    do {
        mostrarMenu();
        cin >> opcion;

        switch (opcion) {
            case 1:
                registrarVenta();
                break;
            case 2:
                mostrarVentas();
                break;
            case 3:
                reporteGeneral();
                break;
            case 4:
                buscarPorMonto();
                break;
            case 5:
                cout << "Saliendo...\n";
                break;
            default:
                cout << "Opcion invalida\n";
                continue; 
        }

    } while (opcion != 5);

    return 0;
}
