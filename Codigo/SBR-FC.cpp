#include <iostream>
#include "BaseDeHechos.h"
#include "BaseDeConocimientos.h"
#include <fstream>
#include <algorithm>

#define MAX_ARGS_OBLIGATORIOS 3
#define MAX_ARGS_CON_OPCIONAL 4
#define EXIT_FALLO_ARGS 1

ofstream logFile;

const string FICHERO_SALIDA_DEFECTO = "salidaSBR";
int profundidad = 0;
string tabulaciones = "";

/* Función que muestra cómo se debe ejecutar el programa junto con sus argumentos */
void imprimirFormaUso()
{
    cout << "Uso: SBR-FC.exe BC BH [SALIDA] " << endl;
    cout << "Donde BC es el fichero correspondiente a la base de conocimientos, " << endl;
    cout << "BH es el fichero correspondiente a la base de hechos y " << endl;
    cout << "SALIDA es el fichero salida a especificar por el usuario (opcional)." << endl;
    cout << "En caso de no ser especificado, se utilizará el fichero con nombre \"" << FICHERO_SALIDA_DEFECTO << "\", junto con los nombres de la base de conocimientos y el de la base de hechos para almacenar la salida" << endl;
    exit(EXIT_FALLO_ARGS);
}
/* Esta función recibe los nombres de los ficheros y les quita las barras que indican la ruta*/
string formatear(string nombreFichero)
{
    size_t ultimaBarra = -1;
    for (size_t i = 0; i < nombreFichero.size(); i++)
    {
        if (nombreFichero[i] == '/' || nombreFichero[i] == '\\')
        {
            ultimaBarra = i;
        }
    }

    if ((int)ultimaBarra == -1)
    {
        return nombreFichero;
    }

    string nuevoFichero = nombreFichero.substr(ultimaBarra + 1);
    /* Eliminar la extensión si existe */
    size_t punto = nuevoFichero.find('.');
    if (punto != string::npos)
    {
        nuevoFichero = nuevoFichero.substr(0, punto);
    }
    return nuevoFichero;
}

/* Función para calcular la sangría en base a la recursividad*/
void actualizarTabulaciones()
{
    tabulaciones = "";
    for (int i = 0; i < profundidad; i++)
    {
        tabulaciones += "\t";
    }
}

float verificar(const string &meta, vector<Hecho> &BH, vector<Regla> &BC)
{
    float fcCalculado = 0.0;
    if (contenida(meta, BH))
    {
        logFile << tabulaciones << "El hecho \"" << meta << "\" ya se encuentra en la base de hechos." << endl;
        if (profundidad > 0)
            profundidad--;
        actualizarTabulaciones();
        logFile << tabulaciones << "}" << endl;
        return getFCFromBH(meta, BH);
    }
    else
    {
        /* Tomamos de la base de conocimientos aquellas reglas cuyo consecuente sea nuestra meta */
        vector<Regla> CC = equiparar(consecuentes(BC), BC, meta);
        logFile << tabulaciones << "CC= {";
        bool primeraVez = true;
        for (Regla regla : CC)
        {
            if (primeraVez)
            {
                logFile << regla.nombre;
                primeraVez = false;
            }
            else
            {
                logFile << ", " << regla.nombre;
            }
        }
        logFile << "}" << endl;
        while ((CC.size() > 0))
        {
            /* Sacamos un elemento del conjunto conflicto*/
            Regla R = resolver(CC);
            logFile << tabulaciones << R.nombre << " (regla activada)" << endl;
            logFile << tabulaciones << "R= {" << R.nombre << "}" << endl;
            /* Lo hacemos un puntero para poder editar sus campos */
            Regla *Rptr = buscarEnBC(R, BC);
            /* Eliminamos la regla del conjunto conflicto para evitar operar con reglas repetidas */
            eliminarRegla(R, CC);
            logFile << tabulaciones << "Eliminar " << R.nombre << " --> ";
            logFile << "CC= {";
            primeraVez = true;
            for (Regla regla : CC)
            {
                if (primeraVez)
                {
                    logFile << regla.nombre;
                    primeraVez = false;
                }
                else
                {
                    logFile << ", " << regla.nombre;
                }
            }
            logFile << "}" << endl;
            vector<string> nuevasMetas = extraerAntecedentes(R);
            logFile << tabulaciones << "Nuevas Metas= {";
            primeraVez = true;
            for (string m : nuevasMetas)
            {
                if (primeraVez)
                {
                    logFile << m;
                    primeraVez = false;
                }
                else
                {
                    logFile << ", " << m;
                }
            }
            logFile << "}" << endl;
            while ((nuevasMetas.size() > 0))
            {
                /* Vamos sacando elementos de "nuevasMetas" */
                string Nmet = seleccionarMeta(nuevasMetas);
                logFile << tabulaciones << "Meta= " << Nmet << endl;
                /* Eliminamos la meta sacada para evitar operar con metas repetidas*/
                eliminarMeta(Nmet, nuevasMetas);
                logFile << tabulaciones << "Nuevas Metas= {";
                primeraVez = true;
                for (string m : nuevasMetas)
                {
                    if (primeraVez)
                    {
                        logFile << m;
                        primeraVez = false;
                    }
                    else
                    {
                        logFile << ", " << m;
                    }
                }
                logFile << "}" << endl;
                logFile << tabulaciones << "Verificar ( " << Nmet << ", {";
                primeraVez = true;
                for (Hecho hecho : BH)
                {
                    if (primeraVez)
                    {
                        logFile << hecho.nombre;
                        primeraVez = false;
                    }
                    else
                    {
                        logFile << ", " << hecho.nombre;
                    }
                }
                logFile << "})" << endl;
                logFile << tabulaciones << "{" << endl;
                profundidad++;
                actualizarTabulaciones();
                /* Aplicamos recursividad */
                verificar(Nmet, BH, BC);
                float fcObtenidoFuncion = 0.0f;
                /* ANÁLISIS DE CASOS*/
                if (CC.size() >= 1)
                { // Si hay más de una regla que lleve al hecho (en este caso, la meta; caso 2)
                    fcObtenidoFuncion = combinarReglas(R, CC);
                    logFile << tabulaciones << "Caso 2 para regla " << R.nombre << ": ";
                    primeraVez = true;
                    for (Regla reg : CC)
                    {
                        if (primeraVez)
                        {
                            logFile << reg.nombre << ", FC=" << reg.fc_consecuente;
                            primeraVez = false;
                        }
                        else
                        {
                            logFile << "; " << reg.nombre << ", FC=" << reg.fc_consecuente;
                        }
                    }
                    logFile << endl;
                }
                if (Rptr->antecedentes.size() > 1)
                { // Si hay conjunción/disyunción (caso 1)
                    fcObtenidoFuncion = combinarAntecedentes(obtenerListaFCFromHechos(Rptr->antecedentes, BH), Rptr->operadores);
                    logFile << tabulaciones << "Caso 1 para regla " << R.nombre << ": ";
                    primeraVez = true;
                    for (string ant : Rptr->antecedentes)
                    {
                        if (primeraVez)
                        {
                            logFile << ant << ", FC=" << getFCFromBH(ant, BH);
                            primeraVez = false;
                        }
                        else
                        {
                            logFile << "; " << ant << ", FC=" << getFCFromBH(ant, BH);
                        }
                    }
                    logFile << endl;
                }
                else if (Rptr->antecedentes.size() == 1)
                {
                    fcObtenidoFuncion = obtenerFCAntecedente(Rptr->antecedentes, BH);
                    logFile << tabulaciones << "Caso 3 para regla " << R.nombre << ": ";
                    logFile << Rptr->antecedentes[0] << ", FC=" << getFCFromBH(Rptr->antecedentes[0], BH) << endl;
                }
                /* Caso 3 */
                fcCalculado = Rptr->fc * max(0.0f, fcObtenidoFuncion);

                Rptr->fc_consecuente = fcCalculado;
            }
        }
        addBH(meta, BH, fcCalculado);

        vector<Regla> CCFinal = equiparar(consecuentes(BC), BC, meta);
        if (CCFinal.size() > 1)
        { // Si hay más de una regla que lleve al hecho (en este caso, la meta; caso 2)
            Regla frente = CCFinal[CCFinal.size() - 1];
            eliminarRegla(frente, CCFinal);
            fcCalculado = combinarReglas(frente, CCFinal);
        }
        addBH(meta, BH, fcCalculado);
    }
    logFile << tabulaciones << "Objetivo: " << meta << endl;
    logFile << tabulaciones << "FC obtenido para dicho objetivo: " << fcCalculado << endl;
    if (profundidad > 0)
    {
        profundidad--;
        actualizarTabulaciones();
        logFile << tabulaciones << "}" << endl;
    }
    return fcCalculado;
}

float encaminamientoHaciaAtras(const string &meta, vector<Hecho> &hechosIniciales, vector<Regla> &BC)
{
    vector<Hecho> BH = hechosIniciales;
    float fcTotal = verificar(meta, BH, BC);

    return fcTotal;
}

int main(int argc, char *argv[])
{

    if (argc < MAX_ARGS_OBLIGATORIOS || argc > MAX_ARGS_CON_OPCIONAL)
        imprimirFormaUso();

    /* Si el número de argumentos es el correcto, asignar sus respectivos valores a las siguientes variables */
    string ficheroBC = argv[1];
    string ficheroBH = argv[2];
    string ficheroSalida;
    string ficheroBCFormateado = formatear(ficheroBC);
    string ficheroBHFormateado = formatear(ficheroBH);

    (argc != MAX_ARGS_CON_OPCIONAL) ? ficheroSalida = FICHERO_SALIDA_DEFECTO + '_' + ficheroBCFormateado + '_' + ficheroBHFormateado + ".txt" : ficheroSalida = argv[3]; // Escribimos el nombre del fichero de salida

    logFile.open(ficheroSalida);

    logFile << "BC utilizada: " << ficheroBC << endl;
    logFile << "BH utilizada: " << ficheroBH << endl;

    vector<Regla> reglas;
    vector<Hecho> hechosIniciales;
    string meta;

    leerFicheroBC(reglas, ficheroBC);
    leerFicheroBH(hechosIniciales, meta, ficheroBH);

    logFile << "Objetivo: " << meta << endl;

    float resultado = encaminamientoHaciaAtras(meta, hechosIniciales, reglas);

    logFile << "Resultado: " << resultado << endl;
    cout << "Resultado: " << resultado << endl;

    logFile.close();

    return 0;
}
