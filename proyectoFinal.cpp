/**Parte 1: Esqueleto y menú Requerimientos: RF-01, RF-09, RF-10 */

#include <iostream>
#include <string>
#include <chrono>
#include <thread>
#include <vector>
#include <limits>
#include <algorithm>  

using namespace std;
// FUNCION ESTADISTICAS
void estadisticas(const vector<int> &edades, const vector<string> &especies, const vector<string> &nombres)
{
    if (edades.empty())
    {
        cout << "No hay mascotas registradas para mostrar estadísticas." << endl;
        return;
    }
    int total = edades.size();
    int sumaEdades = 0;
    int menor = 0;
    int mayor = 0;

    // Se recorren las edades
    for (int i = 0; i < total; i++)
    {
        sumaEdades += edades[i];
        if (edades[i] < edades[menor])
        {
            menor = i;
        }
        if (edades[i] > edades[mayor])
        {
            mayor = i;
        }
    }
    double promedio = (double)sumaEdades / total;
    cout << "Estadísticas de las mascotas registradas:" << endl;
    cout << "Total de mascotas registradas: " << total << endl;
    cout << "Edad promedio: " << promedio << endl;

    cout << "Mascota más joven: " << nombres[menor] << " (Edad: " << edades[menor] << ")" << endl;
    cout << "Mascota mayor : " << nombres[mayor] << " (Edad: " << edades[mayor] << ")" << endl;

    // CONTARLAS POR ESPECIE y se valida que no se repitan

    cout << "Mascotas por especie: " << endl;

    for (int i = 0; i < total; i++)
    {
        bool repetida = false;

        for (int j = 0; j < i; j++)
        {
            if (especies[i] == especies[j])
            {
                repetida = true;
            }
        }

        if (repetida == false)
        {

            int contador = 0;
            for (int j = 0; j < total; j++)
            {
                if (especies[i] == especies[j])
                {
                    contador++;
                }
            }

            cout << especies[i] << ": " << contador << (contador == 1 ? " mascota" : " mascotas") << endl;
        }
    }
}

void mostrarMascota(int i, const vector<int> &codigos, const vector<string> &nombres, const vector<string> &especies, const vector<string> &razas, const vector<int> &edades, const vector<string> &propietarios)
{
    cout << "Codigo: " << codigos[i] << endl;
    cout << "Nombre: " << nombres[i] << endl;
    cout << "Especie: " << especies[i] << endl;
    cout << "Raza: " << razas[i] << endl;
    cout << "Edad: " << edades[i] << endl;
    cout << "Propietario: " << propietarios[i] << endl;
    cout << endl;
    this_thread::sleep_for(chrono::seconds(1));
    cout << "Busqueda Realizada con Exito!" << endl;
    cout << endl;
}

// Para buscar por campos tipo string
int buscarPorTexto(const vector<string> &campo, const string &valor, const vector<int> &codigos, const vector<string> &nombres, const vector<string> &especies, const vector<string> &razas, const vector<int> &edades, const vector<string> &propietarios)
{
    bool encontrado = false;
    for (int i = 0; i < campo.size(); i++)
    {
        if (campo[i] == valor)
        {
            encontrado = true;
            return i;
        }
    }
    if (!encontrado)
    {
        cout << "No se encontraron mascotas.\n";
    }
    return -1;
}

// Para buscar por campos numericos
int buscarPorNumero(const vector<int> &campo, int valor, const vector<int> &codigos, const vector<string> &nombres, const vector<string> &especies, const vector<string> &razas, const vector<int> &edades, const vector<string> &propietarios)
{
    bool encontrado = false;
    for (int i = 0; i < campo.size(); i++)
    {
        if (campo[i] == valor)
        {
            encontrado = true;
            return i;
        }
    }
    if (!encontrado)
    {
        cout << "No se encontraron mascotas.\n";
        cout << "====================================" << endl;
    }
    return -1;
}

void menuBusqueda(const vector<int> &codigos, const vector<string> &nombres, const vector<string> &especies, const vector<string> &razas, const vector<int> &edades, const vector<string> &propietarios)
{

    if (codigos.empty()){
        cout << "No hay mascotas registradas. Por favor, registre una mascota primero." << endl;
        return;
    }

    int numero;
    string texto;
    int opcion;
    int indiceBusqueda;

    do
    {

        cout << "1. Buscar por código\n";
        cout << "2. Buscar por nombre\n";
        cout << "3. Buscar por especie\n";
        cout << "4. Buscar por raza\n";
        cout << "5. Buscar por edad\n";
        cout << "6. Buscar por propietario\n";
        cout << "0. Salir al Menu Principal\n";

        cin >> opcion;
        cin.ignore();

        switch (opcion)
        {
        case 1:
            cout << "Ingrese el codigo de la mascota: ";
            cin >> numero;
            this_thread::sleep_for(chrono::seconds(2));
            indiceBusqueda = buscarPorNumero(codigos, numero, codigos, nombres, especies, razas, edades, propietarios);
            if (indiceBusqueda != -1){
                mostrarMascota(indiceBusqueda, codigos, nombres, especies, razas, edades, propietarios);
                cout << "La Mascota se encuentra en la posicion: " << indiceBusqueda + 1;
                cout << "====================================" << endl;
            }
            break;
        case 2:
            cout << "Ingrese el nombre de la mascota: ";
            getline(cin, texto);
            this_thread::sleep_for(chrono::seconds(2));
            indiceBusqueda = buscarPorTexto(nombres, texto, codigos, nombres, especies, razas, edades, propietarios);
            if (indiceBusqueda != -1){
                mostrarMascota(indiceBusqueda, codigos, nombres, especies, razas, edades, propietarios);
                cout << "La Mascota se encuentra en la posicion: " << indiceBusqueda + 1;
                cout << "====================================" << endl;
            }
            break;
        case 3:
            cout << "Ingrese la especie de la mascota: ";
            getline(cin, texto);
            this_thread::sleep_for(chrono::seconds(2));
            indiceBusqueda = buscarPorTexto(especies, texto, codigos, nombres, especies, razas, edades, propietarios);
            if (indiceBusqueda != -1){
                mostrarMascota(indiceBusqueda, codigos, nombres, especies, razas, edades, propietarios);
                cout << "La Mascota se encuentra en la posicion: " << indiceBusqueda + 1;
                cout << "====================================" << endl;
            }
            break;
        case 4:
            cout << "Ingrese la raza de la mascota: ";
            getline(cin, texto);
            this_thread::sleep_for(chrono::seconds(2));
            indiceBusqueda = buscarPorTexto(razas, texto, codigos, nombres, especies, razas, edades, propietarios);
            if (indiceBusqueda != -1){
                mostrarMascota(indiceBusqueda, codigos, nombres, especies, razas, edades, propietarios);
                cout << "La Mascota se encuentra en la posicion: " << indiceBusqueda + 1 << endl;
                cout << "====================================" << endl;
            }
            break;
        case 5:
            cout << "Ingrese la edad de la mascota: ";
            cin >> numero;
            this_thread::sleep_for(chrono::seconds(2));
            indiceBusqueda = buscarPorNumero(edades, numero, codigos, nombres, especies, razas, edades, propietarios);
            if (indiceBusqueda != -1){
                mostrarMascota(indiceBusqueda, codigos, nombres, especies, razas, edades, propietarios);
                cout << "La Mascota se encuentra en la posicion: " << indiceBusqueda + 1;
                cout << "====================================" << endl;
            }
            break;
        case 6:
            cout << "Ingrese el nombre del propietario de la mascota: ";
            getline(cin, texto);
            this_thread::sleep_for(chrono::seconds(2));
            indiceBusqueda = buscarPorTexto(propietarios, texto, codigos, nombres, especies, razas, edades, propietarios);
            if (indiceBusqueda != -1){
                mostrarMascota(indiceBusqueda, codigos, nombres, especies, razas, edades, propietarios);
                cout << "La Mascota se encuentra en la posicion: " << indiceBusqueda + 1;
                cout << "====================================" << endl;
            }
            break;

        case 0:
            break;
        default:
            cout << "Opción inválida" << endl;
        }

    } while (opcion != 0);
}

void menuModificar(int codigoBuscarModificar, vector<string> &nombres, vector<int> &edades, vector<string> &propietarios)
{
    int opcionModificar;
    string nuevoNombre;
    int nuevaEdad;

    do
    {
        cout << "1. Modificar Nombre de la Mascota" << endl;
        cout << "2. Modificar edad de la Mascota" << endl;
        cout << "3. Modificar Nombre del propietario de la Mascota" << endl;
        cout << "0. Volver al Menu Principal" << endl;

        cin >> opcionModificar;
        cin.ignore();

        switch (opcionModificar)
        {
        case 1:
            cout << "Ingrese el nuevo nombre: ";
            getline(cin, nuevoNombre);
            nombres[codigoBuscarModificar] = nuevoNombre;
            cout << "Cambio de Nombre Exitoso!" << endl;
            this_thread::sleep_for(chrono::seconds(2));
            break;
        case 2:
            cout << "ingrese la nueva edad de la mascota: ";
            cin >> nuevaEdad;
            cin.ignore();
            edades[codigoBuscarModificar] = nuevaEdad;
            cout << "Cambio de Edad Exitoso!" << endl;
            this_thread::sleep_for(chrono::seconds(2));
            break;
        case 3:
            cout << "Ingrese el nuevo nombre del propietario: ";
            cin >> nuevoNombre;
            propietarios[codigoBuscarModificar] = nuevoNombre;
            cout << "Cambio de Nombre Exitoso!" << endl;
            this_thread::sleep_for(chrono::seconds(2));
            break;

        case 0:
            break;

        default:

            cout << "Opcion invalida\n"
                 << endl;
            break;
        }

    } while (opcionModificar != 0);
}

int buscarPorCodigo(const vector<int> &codigos, int codigoBuscado)
{
    for (int i = 0; i < codigos.size(); i++)
    {
        if (codigos[i] == codigoBuscado)
        {
            return i;
        }
    }
    return -1;
}

void eliminarMascota(vector<int> &codigos, vector<string> &nombres, vector<string> &especies, vector<string> &razas, vector<int> &edades, vector<string> &propietarios)
{
    if (codigos.empty())
    {
        cout << "No hay mascotas registradas." << endl;
        return;
    }

    int codigoEliminar;
    cout << "Ingrese codigo de la mascota a eliminar: ";
    cin >> codigoEliminar;

    // se busca la posicion de manera lineal
    int pos = buscarPorCodigo(codigos, codigoEliminar);

    if (pos == -1)
    {
        cout << "La mascota no esta registrada." << endl;
        return;
    }

    // confirmacion del proceso (RF-08).
    char confirmar;
    cout << "Se eliminara a " << nombres[pos] << " Desea continuar? (s/n): ";
    cin >> confirmar;

    if (confirmar != 's' && confirmar != 'S')
    {
        cout << "Proceso cancelado. " << endl;
        return;
    }

    for (int i = pos; i < codigos.size() - 1; i++)
    {
        codigos[i] = codigos[i + 1];
        nombres[i] = nombres[i + 1];
        especies[i] = especies[i + 1];
        razas[i] = razas[i + 1];
        edades[i] = edades[i + 1];
        propietarios[i] = propietarios[i + 1];
    }

    codigos.pop_back();
    nombres.pop_back();
    especies.pop_back();
    razas.pop_back();
    edades.pop_back();
    propietarios.pop_back();

    cout << "Mascota eliminada correctamente." << endl;
}





// FUNCION PARA CONSULTAR EL HISTORIAL

void consultarHistorial(const vector<int>& codigos,const vector<string>& nombres,const vector<int>& codigosConsultas,const vector<string>& fechas,const vector<string>& motivos,const vector<string>& observaciones)
{

    int codigo;
    bool encontrado = false;
    int totalConsultas = 0;

    cout << "Ingrese el código de la mascota: "<< endl;
    cin >> codigo;

    //Se busca la mascota
    for (int i = 0; i < codigos.size(); i++)
    {
        if (codigos[i] == codigo)
        {
            cout << "Mascota encontrada: " << nombres[i] << endl;
            encontrado = true;
            break; 
        }    
    }
    if (!encontrado)
    {
        cout << "Mascota no encontrada. "<< endl;
        return; 
    }
    
    cout << "----------------HISTORIAL DE CONSULTAS----------------" <<endl; 

      //se recorren las consultas
      for (int i = 0; i < codigosConsultas.size(); i++)
      {
        if (codigosConsultas[i] == codigo)
        {
            cout << "Fecha: " << fechas[i] << endl;
            cout << "Motivo: " << motivos[i] << endl;
            cout << "Observaciones: " << observaciones[i] << endl;
            cout << "----------------------------------------" << endl;
            totalConsultas++;
        }
      }

    cout << "Total de consultas registradas: " << totalConsultas << endl;
}
    
//OTRA FUNCION pero para contar consultas
void estadisticasConsultas(const vector<int>&codigoConsulta)
{ 
    cout << "------------------ESTADISTICAS DE CONSULTAS----------------" << endl;
        
    cout << "Total de consultas registradas: " << codigoConsulta.size() << endl;
}

void validacionRegistro(int &validacion){
    while (cin.fail() || cin.peek() != '\n') { // cin.fail(), me indica si hubo un error en la entrada y cin.peek, mira el siguiente caracter
        cout << "Dato invalido, Intentelo nuevamente: ";
        cin.clear(); 
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); //en resumen me borra todo lo que halla en el buffer
        cin >> validacion;
           
    }
    cin.ignore();
}


void intercambiarMascotas(int a, int b, vector<int> &codigos, vector<string> &nombres,vector<string> &especies, vector<string> &razas,vector<int> &edades, vector<string> &propietarios){
    swap(codigos[a], codigos[b]);
    swap(nombres[a], nombres[b]);
    swap(especies[a], especies[b]);
    swap(razas[a], razas[b]);
    swap(edades[a], edades[b]);
    swap(propietarios[a], propietarios[b]);
}

// Los vectores entran SIN & a proposito: se ordenan copias y el orden de registro no cambia.
void mostrarOrdenadoPorEdad(vector<int> codigos, vector<string> nombres, vector<string> especies,vector<string> razas, vector<int> edades, vector<string> propietarios)
{
    if (codigos.empty())
    {
        cout << "No hay mascotas registradas.\n";
        return;
    }

    int longitud = codigos.size();

    for (int i = 0; i < longitud - 1; i++)
    {
        bool cambio = false;

        for (int j = 0; j < longitud - 1 - i; j++)
        {
            if (edades[j] > edades[j + 1])
            {
                intercambiarMascotas(j, j + 1, codigos, nombres, especies, razas, edades, propietarios);
                cambio = true;
            }
        }

        if (!cambio) break;   // ya esta ordenado
    }

    cout << "\n===== MASCOTAS ORDENADAS POR EDAD  =====\n";
    for (int i = 0; i < longitud; i++)
    {
        mostrarMascota(i, codigos, nombres, especies, razas, edades, propietarios);
    }
}






// REGISTRAR CONSULTAS

void registrarConsulta(const vector<int>& codigos,const vector<string>& nombres,string consultas[10][10],int& cantidadConsultas)
{
    if (codigos.empty())
    {
        cout << "No hay mascotas registradas. Registre una mascota primero." << endl;
        return;
    }

    cout << "===== MASCOTAS REGISTRADAS =====" << endl;

    for (int i = 0; i < codigos.size(); i++)
    {
        cout << "Codigo: " << codigos[i] << " - Nombre : " << nombres[i] << endl;
    }

    int codigo;
    cout << "Ingrese el codigo de la mascota: "<< endl;
    cin >> codigo;

    int posicion = -1;

    for (int i = 0; i < codigos.size(); i++)
    {
        if (codigos[i] == codigo)
        {
            posicion = i;
            break;
        }
    }

    if (posicion == -1)
    {
        cout << "No se encontro una mascota con ese codigo." << endl;
        return;
    }

      cout << "Ingrese la fecha de la consulta: ";
      cin >> consultas[cantidadConsultas][1];

      cout << "Ingrese el motivo de la consulta: ";
      getline(cin,consultas[cantidadConsultas][2]);

      cout << "Ingrese una observacion general: ";
      getline(cin,consultas[cantidadConsultas][3]);

      consultas[cantidadConsultas][0] = to_string(codigo);

    cantidadConsultas++;

    cout << "Consulta registrada exitosamente para "<< nombres[posicion] << "!" << endl;
}


// SE CONSULTA EL HISTORIAL

void consultarHistorial(const vector<int>& codigos,const vector<string>& nombres,string consultas[10][10],int cantidadConsultas)
{
    if (codigos.empty())
    {
        cout << "No hay mascotas registradas." << endl;
        return;
    }

    int codigo;
    cout << "Ingrese el codigo de la mascota: "<< endl;
    cin >> codigo;

    int posicion = -1;

    for (int i = 0; i < codigos.size(); i++)
    {
        if (codigos[i] == codigo)
        {
            posicion = i;
            break;
        }
    }

    if (posicion == -1)
    {
        cout << "No se encontro una mascota con ese codigo." << endl;
        return;
    }

    cout << "===== HISTORIAL DE CONSULTAS =====" << endl;
    cout << "Mascota: " << nombres[posicion] << endl;
    cout << "Codigo: " << codigo << endl;

    bool encontrado = false;

    for (int i = 0; i < cantidadConsultas; i++)
    {
        if (consultas[i][0] == to_string(codigo))
        {
            encontrado = true;

            cout << "Consulta #" << i + 1 << endl;
            cout << "Fecha: " << consultas[i][1] << endl;
            cout << "Motivo: " << consultas[i][2] << endl;
            cout << "Observacion: " << consultas[i][3] << endl;
        }
    }

    if (!encontrado)
    {
        cout << "Esta mascota no tiene consultas registradas." << endl;
    }
}


//MOSTRAR ESTADISTICAS DE CONSULTAS

   void estadisticasConsultas(const vector<int>& codigos,const vector<string>& nombres,const vector<string>& especies,string historialConsultas[10][10],int cantidadConsultas)
{
    cout << "===== ESTADISTICAS DE CONSULTAS =====" << endl;

    // NUMERO TOTAL DE CONSULTAS

    cout << "Numero total de consultas registradas: "
         << cantidadConsultas << endl;

    if (cantidadConsultas == 0)
    {
        cout << "Todavia no hay consultas registradas." << endl;
        return;
    }

    // MASCOTA CON MAYOR CANTIDAD DE CONSULTAS

    int mayor = 0;
    int posicionMayor = -1;

    for (int i = 0; i < codigos.size(); i++)
    {
        int contador = 0;

        for (int j = 0; j < cantidadConsultas; j++)
        {
            if (historialConsultas[j][0] == to_string(codigos[i]))
            {
                contador++;
            }
        }

        if (contador > mayor)
        {
            mayor = contador;
            posicionMayor = i;
        }
    }

    cout << "===== MASCOTA CON MAS CONSULTAS =====" << endl;

    if (posicionMayor != -1)
    {
        cout << "Nombre: " << nombres[posicionMayor] << endl;
        cout << "Cantidad de consultas: " << mayor << endl;
    }

    // CANTIDAD DE CONSULTAS REALIZADAS POR ESPECIE

    cout << "===== CONSULTAS POR ESPECIE =====" << endl;

    for (int i = 0; i < especies.size(); i++)
    {
        bool repetida = false;

        for (int j = 0; j < i; j++)
        {
            if (especies[i] == especies[j])
            {
                repetida = true;
            }
        }

        if (!repetida)
        {
            int contador = 0;

            for (int j = 0; j < codigos.size(); j++)
            {
                if (especies[j] == especies[i])
                {
                    for (int k = 0; k < cantidadConsultas; k++)
                    {
                        if (historialConsultas[k][0] == to_string(codigos[j]))
                        {
                            contador++;
                        }
                    }
                }
            }

            cout << "Especie: " << especies[i]
                 << "  -Consultas: " << contador << endl;
        }
    }
}


// REGISTRAR CONSULTAS

void registrarConsulta(const vector<int>& codigos,const vector<string>& nombres,string consultas[10][10],int& cantidadConsultas)
{
    if (codigos.empty())
    {
        cout << "No hay mascotas registradas. Registre una mascota primero." << endl;
        return;
    }

    cout << "===== MASCOTAS REGISTRADAS =====" << endl;

    for (int i = 0; i < codigos.size(); i++)
    {
        cout << "Codigo: " << codigos[i] << " - Nombre : " << nombres[i] << endl;
    }

    int codigo;
    cout << "Ingrese el codigo de la mascota: "<< endl;
    cin >> codigo;

    int posicion = -1;

    for (int i = 0; i < codigos.size(); i++)
    {
        if (codigos[i] == codigo)
        {
            posicion = i;
            break;
        }
    }

    if (posicion == -1)
    {
        cout << "No se encontro una mascota con ese codigo." << endl;
        return;
    }

      cout << "Ingrese la fecha de la consulta: ";
      cin >> consultas[cantidadConsultas][1];

      cout << "Ingrese el motivo de la consulta: ";
      cin >> consultas[cantidadConsultas][2];

      cout << "Ingrese una observacion general: ";
      cin >> consultas[cantidadConsultas][3];

      consultas[cantidadConsultas][0] = to_string(codigo);

    cantidadConsultas++;

    cout << "Consulta registrada exitosamente para "<< nombres[posicion] << "!" << endl;
}


// SE CONSULTA EL HISTORIAL

void consultarHistorial(const vector<int>& codigos,const vector<string>& nombres,string consultas[10][10],int cantidadConsultas)
{
    if (codigos.empty())
    {
        cout << "No hay mascotas registradas." << endl;
        return;
    }

    int codigo;
    cout << "Ingrese el codigo de la mascota: "<< endl;
    cin >> codigo;

    int posicion = -1;

    for (int i = 0; i < codigos.size(); i++)
    {
        if (codigos[i] == codigo)
        {
            posicion = i;
            break;
        }
    }

    if (posicion == -1)
    {
        cout << "No se encontro una mascota con ese codigo." << endl;
        return;
    }

    cout << "===== HISTORIAL DE CONSULTAS =====" << endl;
    cout << "Mascota: " << nombres[posicion] << endl;
    cout << "Codigo: " << codigo << endl;

    bool encontrado = false;

    for (int i = 0; i < cantidadConsultas; i++)
    {
        if (consultas[i][0] == to_string(codigo))
        {
            encontrado = true;

            cout << "Consulta #" << i + 1 << endl;
            cout << "Fecha: " << consultas[i][1] << endl;
            cout << "Motivo: " << consultas[i][2] << endl;
            cout << "Observacion: " << consultas[i][3] << endl;
        }
    }

    if (!encontrado)
    {
        cout << "Esta mascota no tiene consultas registradas." << endl;
    }
}


//MOSTRAR ESTADISTICAS DE CONSULTAS

   void estadisticasConsultas(const vector<int>& codigos,const vector<string>& nombres,const vector<string>& especies,string historialConsultas[10][10],int cantidadConsultas)
{
    cout << "===== ESTADISTICAS DE CONSULTAS =====" << endl;

    // NUMERO TOTAL DE CONSULTAS

    cout << "Numero total de consultas registradas: "
         << cantidadConsultas << endl;

    if (cantidadConsultas == 0)
    {
        cout << "Todavia no hay consultas registradas." << endl;
        return;
    }

    // MASCOTA CON MAYOR CANTIDAD DE CONSULTAS

    int mayor = 0;
    int posicionMayor = -1;

    for (int i = 0; i < codigos.size(); i++)
    {
        int contador = 0;

        for (int j = 0; j < cantidadConsultas; j++)
        {
            if (historialConsultas[j][0] == to_string(codigos[i]))
            {
                contador++;
            }
        }

        if (contador > mayor)
        {
            mayor = contador;
            posicionMayor = i;
        }
    }

    cout << "===== MASCOTA CON MAS CONSULTAS =====" << endl;

    if (posicionMayor != -1)
    {
        cout << "Nombre: " << nombres[posicionMayor] << endl;
        cout << "Cantidad de consultas: " << mayor << endl;
    }

    // CANTIDAD DE CONSULTAS REALIZADAS POR ESPECIE

    cout << "===== CONSULTAS POR ESPECIE =====" << endl;

    for (int i = 0; i < especies.size(); i++)
    {
        bool repetida = false;

        for (int j = 0; j < i; j++)
        {
            if (especies[i] == especies[j])
            {
                repetida = true;
            }
        }

        if (!repetida)
        {
            int contador = 0;

            for (int j = 0; j < codigos.size(); j++)
            {
                if (especies[j] == especies[i])
                {
                    for (int k = 0; k < cantidadConsultas; k++)
                    {
                        if (historialConsultas[k][0] == to_string(codigos[j]))
                        {
                            contador++;
                        }
                    }
                }
            }

            cout << "Especie: " << especies[i]
                 << "  -Consultas: " << contador << endl;
        }
    }
}



int main()
{
    vector<int> codigos;
    vector<string> nombres;
    vector<string> especies;
    vector<string> razas;
    vector<int> edades;
    vector<string> propietarios;
    vector<int> codigoConsulta;
    vector<string> fechas;
    vector<string> motivos;
    vector<string> observaciones;
    string historialConsultas[10][10];
    int cantidadConsultas = 0;

    int opcion;
    

    do
    {

        cout << "======== Bienvenido al sistema de gestión de mascotas ========" << endl;
        cout << "1. Registrar mascota" << endl;
        cout << "2. Listar mascotas" << endl;
        cout << "3. Buscar mascota" << endl;
        cout << "4. Modificar mascota" << endl;
        cout << "5. Eliminar mascota" << endl;
        cout << "6. Ver estadisticas" << endl;
        cout << "7. Registrar consulta veterinaria" << endl;
        cout << "8. Consultar historial de consultas" << endl;
        cout << "9. Estadisticas de consultas" << endl;
        cout << "10. Ordenar registros por edad (menor a mayor)" << endl;
        cout << "0. Salir" << endl;
        cout << "Ingrese una opcion: ";

        cin >> opcion;

        switch (opcion)
        {

        // REGISTRO
        case 1:
        {
            cout << "Espere un momento...\n";
            this_thread::sleep_for(chrono::seconds(3)); // Espera de 3 segundos

            int codigo;
            cout << "Ingrese el código de la mascota: ";
            cin >> codigo;
            validacionRegistro(codigo);
            codigos.push_back(codigo);

            string nombre;
            cout << "Ingrese el nombre de la mascota: ";
            getline(cin, nombre);
            nombres.push_back(nombre);

            string especie;
            cout << "Ingrese la especie de la mascota: ";
            getline(cin, especie);
            especies.push_back(especie);

            string raza;
            cout << "Ingrese la raza de la mascota: ";
            getline(cin, raza);
            razas.push_back(raza);

            int edad;
            cout << "Ingrese la edad de la mascota: ";
            cin >> edad;
            validacionRegistro(edad);
            edades.push_back(edad);

            string propietario;
            cout << "Ingrese el nombre del propietario: ";
            getline(cin, propietario);
            propietarios.push_back(propietario);

                cout << "Registro exitoso!" << endl;

            break;
        }
        case 2:
        {
            cout << "Listar...\n";
            this_thread::sleep_for(chrono::seconds(5));

            int totalMascotas = codigos.size();
            if (totalMascotas == 0)
            {
                cout << "No hay mascotas registradas " << endl;
            }
            else
            {
                for (int i = 0; i < totalMascotas; i++)
                {
                    cout << "Mascota # " << i + 1 << endl;
                    cout << "Código:  " << codigos[i] << endl;
                    cout << "Nombre:  " << nombres[i] << endl;
                    cout << "Especies:  " << especies[i] << endl;
                    cout << "Raza :  " << razas[i] << endl;
                    cout << "Edad :  " << edades[i] << endl;
                    cout << "Propietario:  " << propietarios[i] << endl;
                    cout << "-----------------------------------" << endl;
                }
                cout << "Lista de mascotas: " << totalMascotas << endl;
            }
            break;
        }

        case 3:
            cout << "Buscar...\n";
            this_thread::sleep_for(chrono::seconds(5));
            cout << endl;
            cout << "Ingrese el metodo por el cual quieres buscar la mascota: \n";
            menuBusqueda(codigos, nombres, especies, razas, edades, propietarios);
            break;
        case 4:
        {
            int codigoBuscarModificar;

            cout << "Modificar...\n";
            this_thread::sleep_for(chrono::seconds(5));
            cout << endl;
            cout << "Ingrese el codigo de la mascota a buscar" << endl;
            cin >> codigoBuscarModificar;
            cin.ignore();
            codigoBuscarModificar = buscarPorNumero(codigos, codigoBuscarModificar, codigos, nombres, especies, razas, edades, propietarios);

            if (codigoBuscarModificar != -1)
            {
                menuModificar(codigoBuscarModificar, nombres, edades, propietarios);
            }

            break;
        }

        case 5:
        { /*Parte 5: Modificar y eliminar Requerimientos: RF-05, RF-06*/
            cout << "Eliminar...\n";
            this_thread::sleep_for(chrono::seconds(5));

            eliminarMascota(codigos, nombres, especies, razas, edades, propietarios);
            break;
        }

        case 6:
            cout << "Estadisticas...\n";
            this_thread::sleep_for(chrono::seconds(5));
            estadisticas(edades, especies, nombres);
            break;
        case 7:
            cout << "Registrar consulta veterinaria...\n";
            this_thread::sleep_for(chrono::seconds(5));
            registrarConsulta(codigos, nombres, historialConsultas, cantidadConsultas);
            break;    
    
        case 8:
            cout << "Consultar historial de consultas...\n";
            this_thread::sleep_for(chrono::seconds(5));
            consultarHistorial(codigos, nombres, historialConsultas, cantidadConsultas);
            break;

        case 9:
            cout << "Mostrar estadisticas de consultas...\n";
           this_thread::sleep_for(chrono::seconds(5));

          estadisticasConsultas(codigos, nombres, especies, historialConsultas, cantidadConsultas);
           break;

        case 10:
            cout << "Ordenando registros por edades...\n";
            this_thread::sleep_for(chrono::seconds(5));
            mostrarOrdenadoPorEdad(codigos, nombres, especies, razas, edades, propietarios);
            break;
        case 0:
            cout << "Hasta pronto\n";
            this_thread::sleep_for(chrono::seconds(5));
            break;
        default:
            cout << "Opcion invalida\n";
        }

    } while (opcion != 0);

    return 0;
}



/*Parte 2: Datos y registrar mascota Requerimientos: RF-02*/

/*Parte 3: Listar mascotas Requerimientos: RF-03*/

/*Parte 4: Buscar mascota Requerimientos: RF-04*/

/*Parte 5: Modificar y eliminar Requerimientos: RF-05, RF-06*/

/*Parte 6: Estadísticas Requerimientos: RF-07*/

/*Parte 7: Validaciones Requerimientos: RF-08*/

/*Parte 8: Consultas veterinarias Requerimientos: RF-11*/