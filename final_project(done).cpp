/*
 * Course: COEN 2210 - Introduction to Programming
 * Final Project: CoRe Data Analyzer
 * Author: Francisco Martinez & Joandry Irizarry Roman 
 *
 * Single file version of the complete project.
 */

// Permite utilizar entrada y salida de datos con cin y cout.
#include <iostream>  // Menús, mensajes al usuario y captura de datos.

// Permite formatear la salida (setw, fixed, setprecision, left, right).
#include <iomanip>   // Tablas, histograma y porcentajes con 2 decimales.

// Permite leer y escribir archivos mediante ifstream y ofstream.
#include <fstream>  // Cargar y guardar swingStatesDF_50.csv.

// Permite convertir y procesar texto usando stringstream e istringstream.
#include <sstream>  // Validación de entradas y procesamiento de filas CSV.

// Proporciona el tipo de dato string y sus funciones asociadas.
#include <string>  // Manejo de estados, counties y datos de texto.

// Proporciona funciones matemáticas como isfinite(), sqrt(), pow(), etc.
#include <cmath>  // Validación de porcentajes usando isfinite().

using namespace std;

// -----------------------------------------------------
// CONSTANTS
// -----------------------------------------------------

// Define el maximo de registros permitidos.
const int CAPACITY = 100;

// -----------------------------------------------------
// STRUCTURE
// -----------------------------------------------------

struct Observation
{
    int id = 0;
    string state;
    string county;
    int totalVotes = 0;
    int democraticVotes = 0;
    int republicanVotes = 0;
    double democraticShare = 0.0;
    bool isEmpty = true;
};

// -----------------------------------------------------
// FUNCTION PROTOTYPES
// -----------------------------------------------------

void displayMenu();

// Lee un numero entero y verifica que sea valido.
int readInteger(string message, bool allowNegative = false);

// Convierte texto a porcentaje valido.
double readShare();                                             

// Lee texto y evita campos vacios.
string readText(string message);                                 

// Busca un registro por su ID.
int findObservationById(const Observation data[], int id);

// Busca el primer espacio vacio disponible.
int findEmptySlot(const Observation data[]);

// Muestra los titulos de las columnas.
void displayTableHeader();                                      

// Muestra una fila con los datos de un registro.
void displayTableRow(const Observation &obs);

// Muestra un solo registro con todos sus datos.
void displayObservation(const Observation &obs);

// OPCION 1: Muestra todos los registros ocupados.
void displayAllObservations(const Observation data[]);

// OPCION 2: Busca y muestra un registro por ID.
void searchObservation(const Observation data[]);

// OPCION 3: Agrega un registro nuevo.
void addObservation(Observation data[]);

// OPCION 4: Elimina un registro utilizando su ID.
void deleteObservation(Observation data[]);

// OPCION 5: Busca y muestra los registros de un estado.
void findObservationsByState(const Observation data[]);

// OPCION 6: Busca y muestra los registros de un condado.
void findObservationsByCounty(const Observation data[]);

// Convierte texto a entero y verifica que sea valido.
bool parseInteger(const string& text, int& number);

// Convierte texto a porcentaje valido.
bool parseShare(const string& text, double& number);

// OPCION 8: Carga las observaciones desde el archivo CSV.
bool loadObservations(Observation data[], int capacity);

/*
 * OPCION 7: Guarda los registros en el CSV.
 * Reemplaza el contenido anterior con los datos actuales.
 */
bool saveObservations(const Observation data[], int capacity);

// OPCION 9: Crea el histograma de Democratic Share.
void createHistogram(const Observation data[], int capacity);

// OPCION 10: Calcula las medidas de tendencia central.
void calculateStatistics(const Observation data[], int capacity);

// -----------------------------------------------------
// MENU
// -----------------------------------------------------

void displayMenu()
{
    cout << "\nCoRe Data Analyzer APPLICATION\n";
    cout << "--------------------------\n";
    cout << "1. Display Data Frame\n";
    cout << "2. Display an observation\n";
    cout << "3. Add an observation\n";
    cout << "4. Delete an observation\n";
    cout << "5. Find observation by state\n";
    cout << "6. Find observation by county\n";
    cout << "7. Save observation to file\n";
    cout << "8. Load observation from file\n";
    cout << "9. Create Histogram (Bonus)\n";
    cout << "10. Calculate Measures of Central Tendency\n";
    cout << "11. Exit application\n";
    cout << "--------------------------\n";
    cout << "Enter option number: ";
}

// -----------------------------------------------------
// INPUT VALIDATION FUNCTIONS
// -----------------------------------------------------

// Lee un numero entero y verifica que sea valido.
int readInteger(string message, bool allowNegative)
{
    string input;
    int number;
    char extra;

    while (true)
    {
        cout << message;
        if (!getline(cin, input))
        {
            return 0;
        }

        // Convierte el texto para verificar el numero.
        istringstream stream(input);

        // Rechaza letras, decimales y valores incorrectos.
        if (!(stream >> number) || (stream >> extra))
        {
            cout << "Invalid input. Enter a whole number.\n";
            continue;
        }

        // Verifica si se permiten numeros negativos.
        if (!allowNegative && number < 0)
        {
            cout << "Number cannot be negative.\n";
            continue;
        }

        return number;
    }
}

// Convierte texto a porcentaje valido.
double readShare()                            
{
    string input;
    double number;
    char extra;

    while (true)
    {
        cout << "Enter Democratic Share: ";

        if (!getline(cin, input))
        {
            return 0.0;
        }

        istringstream stream(input);

        // Verifica que sea un porcentaje valido.
        if (!(stream >> number) || (stream >> extra) || !isfinite(number) || number < 0 || number > 100)
        {
            cout << "Invalid percentage. Enter 0 to 100.\n";
            continue;
        }

        return number;
    }
}

// Lee texto y evita campos vacios.
string readText(string message)             
{   
string input;

    while (true)
    {
        cout << message;

        if (!getline(cin, input))
        {
            return "";
        }

        // Verifica que el texto tenga contenido.
        if (input.find_first_not_of(" \t\r")
            != string::npos)
        {
            return input;
        }

        cout << "This field cannot be empty.\n";
    }
}

// -----------------------------------------------------
// SEARCH FUNCTIONS
// -----------------------------------------------------

// Busca un registro por su ID.
int findObservationById(const Observation data[], int id)
{
    // Recorre los 100 espacios buscando el ID.
    for (int i = 0; i < CAPACITY; i++)
    {
        // Comprueba que este ocupado y que el ID coincida.
        if (!data[i].isEmpty && data[i].id == id)
        {
            return i;
        }
    }

    // -1 significa que no encontro el registro.
    return -1;
}

// Busca el primer espacio vacio disponible.
int findEmptySlot(const Observation data[])
{
    // Recorre el array buscando un espacio libre.
    for (int i = 0; i < CAPACITY; i++)
    {
        if (data[i].isEmpty)
        {
            return i;
        }
    }

    // -1 significa que el array esta lleno.
    return -1;
}

// -----------------------------------------------------
// DISPLAY FUNCTIONS
// -----------------------------------------------------

// Muestra los titulos de las columnas.
void displayTableHeader()
{
    cout << left
         << setw(8)  << "ID"
         << setw(8)  << "STATE"
         << setw(24) << "COUNTY"
         << setw(15) << "TOTAL VOTES"
         << setw(15) << "DEM VOTES"
         << setw(15) << "REP VOTES"
         << setw(12) << "DEM SHARE"
         << endl;

    cout << string(97, '-') << endl;
}

// Muestra una fila con los datos de un registro.
void displayTableRow(const Observation &obs)
{
    cout << left
         << setw(8)  << obs.id
         << setw(8)  << obs.state
         << setw(24) << obs.county
         << setw(15) << obs.totalVotes
         << setw(15) << obs.democraticVotes
         << setw(15) << obs.republicanVotes
         << setw(12) << fixed << setprecision(2)
         << obs.democraticShare
         << endl;
}

// Muestra un solo registro con todos sus datos.
void displayObservation(const Observation &obs)
{
    cout << "\nID: " << obs.id << endl;

    cout << "State: " << obs.state << endl;

    cout << "County: " << obs.county << endl;

    cout << "Total Votes: " << obs.totalVotes << endl;

    cout << "Democratic Votes: " << obs.democraticVotes << endl;

    cout << "Republican Votes: " << obs.republicanVotes << endl;

    cout << "Democratic Share: "
         << fixed << setprecision(2) << obs.democraticShare << endl;
}

// -----------------------------------------------------
// OPTION 1 - DISPLAY DATA FRAME
// -----------------------------------------------------

// OPCION 1: Muestra todos los registros ocupados.
void displayAllObservations(const Observation data[])
{
    int count = 0;

    cout << "\nDISPLAY DATA FRAME\n";

    displayTableHeader();

    for (int i = 0; i < CAPACITY; i++)
    {
        if (!data[i].isEmpty)
        {
            displayTableRow(data[i]);
            count++;
        }
    }

    if (count == 0)
    {
        cout << "The Data Frame is empty.\n";
    }

    cout << "\nObservations displayed: " << count << endl;
}

// -----------------------------------------------------
// OPTION 2 - DISPLAY ONE OBSERVATION
// -----------------------------------------------------

// OPCION 2: Busca y muestra un registro por ID.
void searchObservation(const Observation data[])
{
    cout << "\nDISPLAYING AN OBSERVATION\n";

    int id = readInteger("Enter observation ID: ");

    if (id <= 0)
    {
        cout << "The ID must be greater than zero.\n";
        return;
    }

    // Busca la posicion del ID solicitado.
    int position = findObservationById(data, id);

    if (position == -1)
    {
        cout << "Observation not found.\n";
        return;
    }

    // Muestra el registro encontrado.
    displayObservation(data[position]);
}

// -----------------------------------------------------
// OPTION 3 - ADD OBSERVATION
// -----------------------------------------------------

// OPCION 3: Agrega un registro nuevo.
void addObservation(Observation data[])
{
    cout << "\nADDING AN OBSERVATION\n";

    // Busca un espacio disponible.
    int emptySlot = findEmptySlot(data);

    if (emptySlot == -1)
    {
        cout << "Your Data Frame is full!\n";
        return;
    }

    Observation newObs;

    // -------------------------------------------------
    // ID VALIDATION
    // -------------------------------------------------

    newObs.id = readInteger("Enter ID: ");

    if (newObs.id <= 0)
    {
        cout << "The ID must be greater than zero.\n";
        return;
    }

    // Evita agregar IDs repetidos.
    if (findObservationById(data, newObs.id) != -1)
    {
        cout << "Duplicate ID. Observation not added.\n";

        return;
    }

    // -------------------------------------------------
    // TEXT FIELDS
    // -------------------------------------------------

    // Solicita los datos del nuevo registro.
    newObs.state = readText("Enter State: ");

    newObs.county = readText("Enter County: ");

    // -------------------------------------------------
    // NUMERIC FIELDS
    // -------------------------------------------------

    newObs.totalVotes = readInteger("Enter Total Votes: ");

    newObs.democraticVotes = readInteger("Enter Democratic Votes: ");

    newObs.republicanVotes = readInteger("Enter Republican Votes: ");

    newObs.democraticShare = readShare();

    // -------------------------------------------------
    // OCCUPY SLOT
    // -------------------------------------------------

    // Marca el espacio como ocupado.
    newObs.isEmpty = false;

    // Guarda el registro en el espacio disponible.
    data[emptySlot] = newObs;

    cout << "\nObservation successfully added.\n";
    cout << "Observation ID: " << newObs.id << endl;
}

// -----------------------------------------------------
// OPTION 4 - DELETE OBSERVATION
// -----------------------------------------------------

// OPCION 4: Elimina un registro utilizando su ID.
void deleteObservation(Observation data[])
{
    cout << "\nDELETING AN OBSERVATION\n";

    int id = readInteger("Enter ID to delete: ");

    if (id <= 0)
    {
        cout << "The ID must be greater than zero.\n";
        return;
    }

    // Busca el registro que se quiere eliminar.
    int position = findObservationById(data, id);

    if (position == -1)
    {
        cout << "Observation not found.\n";
        return;
    }

    // Muestra la informacion antes de eliminarlo.
    cout << "Deleting "
         << data[position].state << ", "
         << data[position].county << ", "
         << data[position].totalVotes << "...\n";

    // Libera el espacio para utilizarlo otra vez.
    data[position].isEmpty = true;

    cout << "Done! Observation deleted.\n";
}

// -----------------------------------------------------
// OPTION 5 - FIND BY STATE
// -----------------------------------------------------

// OPCION 5: Busca y muestra los registros de un estado.
void findObservationsByState(const Observation data[])
{
    cout << "\nFINDING OBSERVATIONS BY STATE\n";
    cout << "----------------------------------------\n";

    // Pide al usuario el estado que desea buscar.
    string stateName = readText("Enter STATE name: ");

    // Cuenta cuantos registros coinciden con el estado.
    int count = 0;

    // Recorre los 100 espacios del array.
    for (int i = 0; i < CAPACITY; i++)
    {
        // Verifica que el espacio este ocupado y el estado coincida.
        if (!data[i].isEmpty && data[i].state == stateName)
        {
            // Muestra los titulos solo para la primera coincidencia.
            if (count == 0)
            {
                displayTableHeader();
            }

            // Muestra los datos del registro encontrado.
            displayTableRow(data[i]);

            // Aumenta la cantidad de coincidencias.
            count++;
        }
    }

    // Si no encontro registros, muestra un mensaje.
    if (count == 0)
    {
        cout
        << "Did not find any observation with that state!\n";
    }

    cout
    << "----------------------------------------\n";
}

// -----------------------------------------------------
// OPTION 6 - FIND BY COUNTY
// -----------------------------------------------------

// OPCION 6: Busca y muestra los registros de un condado.
void findObservationsByCounty(
        const Observation data[])
{
    cout
    << "\nFINDING OBSERVATIONS BY COUNTY NAME\n";

    cout
    << "----------------------------------------\n";

    // Guarda el nombre completo del condado.
    string countyName = readText("Enter the county name: ");

    // Cuenta cuantos registros encontramos.
    int count = 0;

    // Recorre las 100 posiciones del array.
    for (int i = 0; i < CAPACITY; i++)
    {
         // Verifica que el registro este ocupado y el nombre coincida.
        if (!data[i].isEmpty && data[i].county == countyName)
        {
            // Muestra el encabezado solo la primera vez.
            if (count == 0)
            {
                displayTableHeader();
            }

            // Muestra los datos del condado encontrado.
            displayTableRow(data[i]);

            // Suma uno al contador de coincidencias.
            count++;
        }
    }

    // Si no encuentra registros, muestra un mensaje.
    if (count == 0)
    {
        cout
        << "Did not find any observation associated with that county name!\n";
    }

    cout
    << "----------------------------------------\n";
}

// -----------------------------------------------------
// CSV VALIDATION FUNCTIONS
// -----------------------------------------------------

// Convierte texto a entero y verifica que sea valido.
bool parseInteger(
        const string& text,
        int& number)
{
    istringstream stream(text);

    char extra;

    // Rechaza letras, decimales y valores incorrectos.
    return (stream >> number) && !(stream >> extra);
}

// Convierte texto a porcentaje valido.
bool parseShare(const string& text, double& number)
{
    istringstream stream(text);

    char extra;

    // Verifica el numero y que este entre 0 y 100.
    if (!(stream >> number) || (stream >> extra))
    {
        return false;
    }

    return isfinite(number) && number >= 0 && number <= 100;
}

// -----------------------------------------------------
// OPTION 8 - LOAD OBSERVATIONS
// -----------------------------------------------------

// OPCION 8: Carga las observaciones desde el archivo CSV.
bool loadObservations(Observation data[], int capacity)
{
    // Abre el archivo CSV del profesor.
    ifstream file("swingStatesDF_50.csv");

    // Verifica si el archivo se pudo abrir.
    if (!file.is_open())
    {
        cout << "Could not load file!\n";
        return false;
    }

    // Temporary array used so that
    // corrupted files do not overwrite
    // valid loaded data.

    // Crea un array temporal para proteger los datos actuales.
    Observation temp[100];

    int count = 0;
    int skipped = 0;

    string line;

    // Read CSV header
    // Lee la primera linea, que contiene los nombres de columnas.
    if (!getline(file, line))
    {
        cout
        << "CSV file is empty or invalid.\n";

        return false;
    }

    // Revisa cada linea restante del archivo.
    while (getline(file, line))
    {
        if (line.empty())
        {
            continue;
        }

        // Si llega al limite, cuenta los registros sobrantes.
        if (count >= capacity)
        {
            skipped++;
            continue;
        }

        istringstream row(line);

        string fields[7];

        string extra;

        // Separa los siete campos utilizando las comas.
        bool valid = true;

        // Read seven expected columns
        for (int i = 0; i < 7; i++)
        {
            if (!getline(row, fields[i], ','))
            {
                valid = false;
                break;
            }
        }

        // Detect additional columns
        if (getline(row, extra, ','))
        {
            valid = false;
        }

        if (!valid)
        {
            cout
            << "Invalid CSV row.\n";

            return false;
        }

        Observation obs;

        // Convierte y valida los campos numericos.
        if (!parseInteger(fields[0], obs.id) ||
            !parseInteger(fields[3], obs.totalVotes) ||
            !parseInteger(fields[4], obs.democraticVotes) ||
            !parseInteger(fields[5], obs.republicanVotes) ||
            !parseShare(fields[6], obs.democraticShare))
        {
            cout
            << "Invalid numeric data in CSV.\n";

            return false;
        }

        // Prevent invalid IDs

        if (obs.id <= 0)
        {
            cout
            << "Invalid ID in CSV.\n";

            return false;
        }

        // Guarda el estado y el nombre del condado.
        obs.state = fields[1];
        obs.county = fields[2];

        if (obs.state.empty() || obs.county.empty())
        {
            cout
            << "Invalid observation in CSV.\n";

            return false;
        }

        // Verifica que los datos sean validos.
        if (obs.totalVotes < 0 || obs.democraticVotes < 0 || obs.republicanVotes < 0)
        {
            cout
            << "Invalid observation in CSV.\n";

            return false;
        }

        // Verify duplicate IDs
        for (int i = 0;
             i < count;
             i++)
        {
            if (temp[i].id == obs.id)
            {
                cout
                << "Duplicate ID in CSV.\n";

                return false;
            }
        }

        // Marca el registro como ocupado.
        obs.isEmpty = false;

        // Guarda el registro en el array temporal.
        temp[count] = obs;
        count++;
    }

    // Clear destination

    for (int i = 0;
         i < capacity;
         i++)
    {
        data[i] = Observation();
    }

    // Copy loaded observations
    for (int i = 0; i < count; i++)
    {
        data[i] = temp[i];
    }

    file.close();

    cout
    << "\nYour observations were successfully loaded!\n";

    cout
    << "Observations loaded: "
    << count
    << endl;

    if (skipped > 0)
    {
        cout
        << "Observations not loaded: "
        << skipped
        << endl;
    }

    return true;
}

// -----------------------------------------------------
// OPTION 7 - SAVE OBSERVATIONS
// -----------------------------------------------------

/*
 * OPCION 7: Guarda los registros en el CSV.
 * Reemplaza el contenido anterior con los datos actuales.
 */
bool saveObservations(
        const Observation data[],
        int capacity)
{
    cout
    << "\nSAVING TO FILE\n";

    cout
    << "---------------------------------------------------\n";

    // Abre el CSV y reemplaza su contenido anterior.
    ofstream file("swingStatesDF_50.csv");

    // Verifica si el archivo se pudo abrir.
    if (!file.is_open())
    {
        cout
        << "Could not save to file!\n";

        return false;
    }

    // Escribe los nombres de las columnas del CSV.
    file
    << "id,state,county,total_votes, dem_votes,rep_votes,dem_share\n";

    // Guarda el porcentaje con dos decimales.
    file
    << fixed << setprecision(2);

    // Recorre todos los espacios del array.
    for (int i = 0; i < capacity; i++)
    {
        // Guarda solamente los registros ocupados.
        if (!data[i].isEmpty)
        {
            // Escribe los siete campos separados por comas.
            file
            << data[i].id << ","
            << data[i].state << ","
            << data[i].county << ","
            << data[i].totalVotes << ","
            << data[i].democraticVotes << ","
            << data[i].republicanVotes << ","
            << data[i].democraticShare
            << "\n";
        }
    }

     // Cierra el archivo y verifica errores.
    file.close();

    if (file.fail())
    {
        cout
        << "Could not save to file!\n";

        return false;
    }

    cout
    << "Your observations were successfully saved!\n";

    return true;
}

// -----------------------------------------------------
// OPTION 9 - HISTOGRAM
// -----------------------------------------------------

// OPCION 9: Crea el histograma de Democratic Share.
void createHistogram(
        const Observation data[],
        int capacity)
{
    cout << "\nHISTOGRAM OPTION\n";

    cout
    << "---------------------------------------------------\n";

    cout
    << "Column name: DEM SHARE\n";

    cout
    << "---------------------------------------------------\n";

    // Define los 10 grupos del histograma.
    const int BINS = 10;

    // Guarda la cantidad de registros de cada grupo.
    int frequencies[BINS] = {};

    // Cuenta los registros ocupados.
    int count = 0;

    // -------------------------------------------------
    // COUNT FREQUENCIES
    // -------------------------------------------------

    // Recorre todas las observaciones del array.
    for (int i = 0; i < capacity;i++)
    {
        // Ignora los espacios vacios.
        if (data[i].isEmpty)
        {
            continue;
        }

        // Obtiene el porcentaje del registro.
        double share = data[i].democraticShare;

        // Determina a que grupo pertenece el porcentaje.
        int bin = static_cast<int>(share / 10);

        // 100% belongs to the final bin

        if (bin == 10)
        {
            bin = 9;
        }

        // Aumenta la frecuencia del grupo seleccionado.
        frequencies[bin]++;

        // Cuenta la observacion utilizada.
        count++;
    }

    // Verifica si no hay registros para mostrar.
    if (count == 0)
    {
        cout
        << "\nThe Data Frame is empty!\n";

        return;
    }

    // -------------------------------------------------
    // FIND MAX FREQUENCY
    // -------------------------------------------------

    // Busca la frecuencia mas alta.
    int maxFrequency = 0;

    for (int i = 0; i < BINS; i++)
    {
        if (frequencies[i] > maxFrequency)
        {
            maxFrequency = frequencies[i];
        }
    }

    cout
    << "\nObservation count\n\n";

    // -------------------------------------------------
    // DRAW HISTOGRAM
    // -------------------------------------------------

    // Dibuja el histograma desde arriba hacia abajo.
    for (int level = maxFrequency; level >= 1; level--)
    {
        cout
        << setw(3) << level << " |";

        // Recorre los 10 grupos en cada nivel.
        for (int i = 0; i < BINS; i++)
        {
            // Dibuja un asterisco si el grupo llega al nivel.
            if (frequencies[i] >= level)
            {
                cout << setw(8) << "*";
            }
            else
            {
                cout << setw(8) << " ";
            }
        }

        cout << endl;
    }

    // -------------------------------------------------
    // HORIZONTAL AXIS
    // -------------------------------------------------

    // Dibuja la linea horizontal del histograma.
    cout << "  0 +";
    cout << string(BINS * 8, '-') << endl;

    // Muestra los intervalos de los porcentajes.
    for (int i = 0; i < BINS; i++)
    {
        cout << setw(8) << (to_string(i * 10) + "-" + to_string((i + 1) * 10)
           );
    }

    cout
    << "\n     Democratic share (%)\n";

    // Muestra la cantidad total de registros utilizados.
    cout
    << "\nObservations analyzed: " << count << endl;
}

// -----------------------------------------------------
// OPTION 10
// MEASURES OF CENTRAL TENDENCY
// -----------------------------------------------------

// OPCION 10: Calcula las medidas de tendencia central.
void calculateStatistics(
        const Observation data[],
        int capacity)
{
    cout
    << "\nMEASURES OF CENTRAL TENDENCY BY COLUMN\n";

    cout
    << "---------------------------------------------------\n";

    // Guarda la columna seleccionada por el usuario.
    string columnName;

    cout
    << "Enter COLUMN name: ";

    if (!getline(cin, columnName))
    {
        return;
    }

    // -------------------------------------------------
    // VALID COLUMN
    // -------------------------------------------------

    // Verifica que la columna sea una de las permitidas.
    if (columnName != "total_votes" &&
        columnName != "dem_votes" &&
        columnName != "rep_votes" &&
        columnName != "dem_share")
    {
        cout
        << "The selected column name is not valid!\n";

        return;
    }

    // Array temporal para guardar los valores numericos.
    double values[100] = {};

    // Cuenta cuantos registros estan ocupados.
    int count = 0;

    // -------------------------------------------------
    // EXTRACT VALUES
    // -------------------------------------------------

    // Recorre los registros del array original.
    for (int i = 0; i < capacity; i++)
    {
        // Ignora los espacios vacios.
        if (data[i].isEmpty)
        {
            continue;
        }

        // Guarda el valor de la columna seleccionada.
        if (columnName == "total_votes")
        {
            values[count] = data[i].totalVotes;
        }
        else if (columnName == "dem_votes")
        {
            values[count] = data[i].democraticVotes;
        }
        else if (columnName == "rep_votes")
        {
            values[count] = data[i].republicanVotes;
        }
        else
        {
            values[count] = data[i].democraticShare;
        }

        // Aumenta el contador de registros.
        count++;
    }

    // Comprueba que existan datos para calcular.
    if (count == 0)
    {
        cout
        << "The Data Frame is empty!\n";

        return;
    }

    // -------------------------------------------------
    // CALCULATE MEAN
    // -------------------------------------------------

    // Calcula la suma de todos los valores.
    double sum = 0;

    for (int i = 0; i < count; i++)
    {
        sum += values[i];
    }

    // MEAN: Divide la suma entre la cantidad de datos.
    double mean = sum / count;

    // -------------------------------------------------
    // SORT USING BUBBLE SORT
    // -------------------------------------------------

    // Ordena una copia de los valores con Bubble Sort.
    for (int i = 0; i < count - 1; i++)
    {
        for (int j = 0; j < count - i - 1; j++)
        {
            // Intercambia dos valores si estan desordenados.
            if (values[j] > values[j + 1])
            {
                double temp = values[j];

                values[j] = values[j + 1];

                values[j + 1] = temp;
            }
        }
    }

    // -------------------------------------------------
    // CALCULATE MEDIAN
    // -------------------------------------------------

    // MEDIAN: Guarda el valor central.
    double median;

    // Si la cantidad es par, promedia los dos centrales.
    if (count % 2 == 0)
    {
        median = (values[count / 2 - 1] + values[count / 2]) / 2.0;
    }
    else
    {
        // Si es impar, utiliza el valor del centro.
        median = values[count / 2];
    }

    // -------------------------------------------------
    // FIND MODE
    // -------------------------------------------------

    // MODE: Busca la frecuencia mayor.
    int maxFrequency = 1;

    // Recorre los valores ordenados.
    for (int i = 0; i < count;)
    {
        int frequency = 1;

        // Cuenta cuantas veces se repite un valor.
        while (i + frequency < count && values[i] == values[i + frequency])
        {
            frequency++;
        }

        // Actualiza la frecuencia mayor encontrada.
        if (frequency > maxFrequency)
        {
            maxFrequency = frequency;
        }

        // Avanza hasta el proximo valor diferente.
        i += frequency;
    }

    // -------------------------------------------------
    // RESULTS
    // -------------------------------------------------

    // Muestra el promedio y la mediana.
    cout << "---------------------------------------------------\n";
    cout << "COLUMN : " << columnName << endl;

    cout << fixed << setprecision(2);
    cout << "MEAN : " << mean << endl;

    cout << "MEDIAN : " << median << endl;

    cout << "MODE : ";

    // Si ningun valor se repite, no existe moda.
    if (maxFrequency == 1)
    {
        cout << "N/A" << endl;
    }
    else
    {
        bool firstMode = true;

        // Recorre los valores para mostrar todas las modas.
        for (int i = 0; i < count;)
        {
            int frequency = 1;

            while (i + frequency < count && values[i] == values[i + frequency])
            {
                frequency++;
            }

            // Muestra solo los valores con frecuencia maxima.
            if (frequency == maxFrequency)
            {
                if (!firstMode)
                {
                    cout << ", ";
                }

                cout
                << values[i];
                firstMode = false;
            }

            i += frequency;
        }

        cout << endl;
    }

    cout
    << "---------------------------------------------------\n";
}

// -----------------------------------------------------
// MAIN FUNCTION
// -----------------------------------------------------

int main()
{
    // ---------------------------------------------
    // Menu option selected by the user
    // ---------------------------------------------

    // Guarda la opcion que selecciona el usuario.
    int option = 0;
    string input;

    // ---------------------------------------------
    // Simulated Data Frame
    // ---------------------------------------------

    // Crea 100 espacios inicialmente vacios.
    Observation observations[CAPACITY] = {};

    // ---------------------------------------------
    // Main Program Loop
    // ---------------------------------------------

    // Repite el menu hasta seleccionar la opcion 11.
    do
    {
        // Llama la funcion que muestra el menu.
        displayMenu();

        // Lee la opcion completa del usuario.
        if (!getline(cin, input))
        {
            break;
        }

        istringstream stream(input);
        char extra;

        // Verifica que sea un entero entre 1 y 11.
        if (!(stream >> option) || (stream >> extra) || option < 1 || option > 11)
        {
            cout
            << "\nInvalid option. "
            << "Try again.\n";

            continue;
        }

        // Ejecuta la opcion seleccionada.
        switch (option)
        {
            // -------------------------------------
            // OPTION 1
            // -------------------------------------

            case 1:
            // Muestra todos los registros ocupados del array.    
            displayAllObservations(observations);
            break;

            // -------------------------------------
            // OPTION 2
            // -------------------------------------

            case 2:
            // Busca un registro por ID y muestra sus datos.    
            searchObservation(observations);
            break;

            // -------------------------------------
            // OPTION 3
            // -------------------------------------

            case 3:
            // Permite agregar un nuevo registro al array.
            addObservation(observations);
            break;

            // -------------------------------------
            // OPTION 4
            // -------------------------------------

            case 4:
            // Busca un registro por ID y lo elimina.
            deleteObservation(observations);
            break;

            // -------------------------------------
            // OPTION 5
            // -------------------------------------

            case 5:
            // Busca y muestra los registros del estado seleccionado.
            findObservationsByState(observations);
            break;

            // -------------------------------------
            // OPTION 6
            // -------------------------------------

            case 6:
            // Busca los registros que coinciden con el condado.
            findObservationsByCounty(observations);
            break;

            // -------------------------------------
            // OPTION 7
            // -------------------------------------

            case 7:
            // Guarda los registros actuales en el archivo CSV.
            saveObservations(observations, CAPACITY);
            break;

            // -------------------------------------
            // OPTION 8
            // -------------------------------------

            case 8:
            // Carga los registros del CSV al array.
            loadObservations(observations, CAPACITY);
            break;

            // -------------------------------------
            // OPTION 9
            // -------------------------------------

            case 9:
            // Crea el histograma de los porcentajes democratas.    
            createHistogram(observations, CAPACITY);
            break;

            // -------------------------------------
            // OPTION 10
            // -------------------------------------

            case 10:


            // Calcula promedio, mediana y moda de una columna.
            calculateStatistics(observations, CAPACITY);
            break;

            // -------------------------------------
            // OPTION 11
            // -------------------------------------

            case 11:
            // Termina el programa.    
            cout << "\nThank you for using CoRe Data Analyzer!\n";
            break;

            default:
            // Maneja una opcion incorrecta.
            cout << "\nInvalid option.\n";
            break;
        }

        // ---------------------------------------------
        // Pause before returning to menu
        // ---------------------------------------------

         // Espera Enter antes de regresar al menu.
        if (option != 11)
        {
            cout << "\n<Press Enter to continue>";

            if (!getline(cin, input))
            {
                break;
            }
        }

    }
    while (option != 11);

    return 0;
}