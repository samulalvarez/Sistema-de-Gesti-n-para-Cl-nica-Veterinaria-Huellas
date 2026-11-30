/**Parte 1: Esqueleto y menú Requerimientos: RF-01, RF-09, RF-10 */
#include <iostream>
#include <string>
#include <chrono>
#include <thread>
#include <vector>

using namespace std;


//FUNCION PARA REGISTRAR CONSULTAS

void registrarConsulta(const vector<int>& codigos, const vector<string>& nombres,  vector<int>& codigoConsulta, vector<string>&fechas, vector<string>&motivos,vector<string>&observaciones) 
{

  if (codigos.empty())
  {
    cout << "No hay mascotas registradas. Por favor, registre una mascota primero." << endl;
    return;
  }

  int codigo;
  bool encontrado = false;

  cout << "Ingrese el código de la mascota: ";
  cin >> codigo;

  // SE BUSCA LA MASCOTA
    for (int i = 0; i < codigos.size(); i++)
    {
       if (codigos[i] == codigo)
       { 
        encontrado = true;
        break; 
        }
    }
    
    if (encontrado)
    { 
        string fecha, motivo, observacion;

        cout <<"Mascota encontrada: " <<endl; 

        cout << "Ingrese la fecha de la consulta (dd/mm/aaaa): "<< endl;
        cin >> fecha;

        cout << "Ingrese el motivo de la consulta: "<< endl;
        cin >> motivo;

        cout << "Ingrese las observaciones de la consulta: "<< endl;
        cin >> observacion;


       codigoConsulta.push_back(codigo);
       fechas.push_back(fecha);
       motivos.push_back(motivo);
       observaciones.push_back(observacion);

        cout << "Consulta registrada exitosamente. " << endl;
    }
    else
    {
        cout << "No se encontró una mascota con el código ingresado." << endl;

    }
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
             registrarConsulta(codigos,nombres,codigoConsulta,fechas,motivos,observaciones);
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