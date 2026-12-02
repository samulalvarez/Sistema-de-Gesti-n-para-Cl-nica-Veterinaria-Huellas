/**Parte 1: Esqueleto y menú Requerimientos: RF-01, RF-09, RF-10 */
#include <iostream>
#include <string>
#include <chrono>
#include <thread>
#include <vector>

using namespace std;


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
        cout << "======== Bienvenido al sistema de gestion de mascotas ========" << endl;
        cout << "1. Registrar mascota" << endl;
        cout << "2. Listar mascotas" << endl;
        cout << "3. Buscar mascota" << endl;
        cout << "4. Modificar mascota" << endl;
        cout << "5. Eliminar mascota" << endl;
        cout << "6. Ver estadisticas" << endl;
        cout << "7. Registrar consulta veterinaria" << endl;
        cout << "8. Consultar historial de consultas" << endl;
        cout << "9. Estadisticas de consultas" << endl;
        cout << "0. Salir" << endl;
        cout << "Ingrese una opcion: ";

        cin >> opcion;

        switch (opcion)
        {

        // REGISTRO
        case 1:{
            cout << "Espere un momento...\n";
            this_thread::sleep_for(chrono::seconds(3)); // Espera de 3 segundos

            int codigo;
            cout << "Ingrese el código de la mascota: ";
            cin >> codigo;
            codigos.push_back(codigo);

            string nombre;
            cout << "Ingrese el nombre de la mascota: ";
            cin >> nombre;
            nombres.push_back(nombre);

            string especie;
            cout << "Ingrese la especie de la mascota: ";
            cin >> especie;
            especies.push_back(especie);

            string raza;
            cout << "Ingrese la raza de la mascota: ";
            cin >> raza;
            razas.push_back(raza);

            int edad;
            cout << "Ingrese la edad de la mascota: ";
            cin >> edad;
            edades.push_back(edad);

            string propietario;
            cout << "Ingrese el nombre del propietario: ";
            cin >> propietario;
            propietarios.push_back(propietario);

            cout << "Registro exitoso!\n";

            break;

            

        }
        case 2:
            cout << "Listar...\n";
            this_thread::sleep_for(chrono::seconds(5));
            break;
        case 3:
            cout << "Buscar...\n";
            this_thread::sleep_for(chrono::seconds(5));
            break;
        case 4:
            cout << "Modificar...\n";
            this_thread::sleep_for(chrono::seconds(5));
            break;
        case 5:
            cout << "Eliminar...\n";
            this_thread::sleep_for(chrono::seconds(5));
            break;
        case 6:
            cout << "Estadisticas...\n";
            this_thread::sleep_for(chrono::seconds(5));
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