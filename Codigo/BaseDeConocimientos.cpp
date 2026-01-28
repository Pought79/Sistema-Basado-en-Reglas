#include <iostream>
#include <fstream>
#include <cstring>
#include <math.h>
#include "BaseDeConocimientos.h"

using namespace std;

#define DOS_PUNTOS ":"
#define SI "Si "
#define ENTONCES " Entonces "
#define FC ", FC="
#define CONJUNCION " y "
#define DISYUNCION " o "

int numeroReglas = 0;

bool compararReglas(const Regla &r1, const Regla &r2)
{
    return r1.antecedentes == r2.antecedentes && r1.consecuente == r2.consecuente &&
           r1.fc == r2.fc && r1.fc_consecuente == r2.fc_consecuente && r1.nombre == r2.nombre && r1.operadores == r2.operadores;
}
string extraerConsecuente(const Regla &R)
{
    return R.consecuente;
}
vector<Regla> equiparar(vector<string> consecuentes, vector<Regla> &CC, string Meta)
{
    vector<Regla> resultado;
    for (size_t i = 0; i < CC.size(); i++)
    {
        if (consecuentes[i] == Meta)
        {
            resultado.push_back(CC[i]);
        }
    }
    return resultado;
}

vector<string> consecuentes(vector<Regla> &reglas)
{
    vector<string> resultado;
    for (size_t i = 0; i < reglas.size(); i++)
    {
        resultado.push_back(extraerConsecuente(reglas[i]));
    }
    return resultado;
}

Regla resolver(vector<Regla> CC)
{
    size_t indiceMax = 0;
    size_t maxFc = CC[0].antecedentes.size();
    for (size_t i = 1; i < CC.size(); ++i)
    {
        if (CC[i].antecedentes.size() > maxFc)
        {
            maxFc = CC[i].antecedentes.size();
            indiceMax = i;
        }
    }

    return CC[indiceMax];
}

void eliminarRegla(const Regla &R, vector<Regla> &CC)
{
    size_t i = 0;
    while (i < CC.size() && !compararReglas(R, CC[i]))
    {
        i++;
    }
    if (i < CC.size())
        CC.erase(CC.begin() + i);
}
float combinarAntecedentes(vector<float> listaFC, vector<string> operadores)
{
    if (listaFC.size() == 0)
    {
        return 0.0f;
    }

    float FCCombinado = listaFC[0];
    string operador;
    float fc;
    for (size_t i = 1; i < listaFC.size(); i++)
    {
        operador = operadores[i - 1];
        fc = listaFC[i];
        if (operador == "y")
            FCCombinado = min(FCCombinado, fc);
        else if (operador == "o")
            FCCombinado = max(FCCombinado, fc);
    }
    return FCCombinado;
}

float combinarReglas(Regla regla, vector<Regla> reglas)
{
    float fc1 = regla.fc_consecuente;
    for (size_t i = 0; i < reglas.size(); i++)
    {
        float fc2 = reglas[i].fc_consecuente;

        if (fc1 >= 0.0f && fc2 >= 0.0f)

            fc1 = fc1 + fc2 * (1.0 - fc1);

        else if (fc1 <= 0.0f && fc2 <= 0.0f)

            fc1 = fc1 + fc2 * (1 + fc1);

        else

            fc1 = (fc1 + fc2) / (1.0 - min(abs(fc1), abs(fc2)));
    }
    return fc1;
}
Regla *buscarEnBC(Regla &R, vector<Regla> &BC)
{
    for (Regla &regla : BC)
    {
        if (compararReglas(R, regla))
            return &regla;
    }
    return nullptr;
}

vector<string> extraerAntecedentes(Regla R)
{
    return R.antecedentes;
}

int leerFicheroBC(vector<Regla> &reglas, string nombreFichero)
{
    ifstream fichero(nombreFichero);
    if (!fichero.is_open())
    {
        cerr << "Error al abrir el fichero BC.txt" << endl;
        return -1;
    }

    string linea;
    getline(fichero, linea);
    numeroReglas = stoi(linea);
    int i = 0;
    while (i < numeroReglas)
    {
        // Procesar la línea leída
        getline(fichero, linea);
        Regla regla;

        /* Nombre de la regla */
        size_t posDosPuntos = linea.find(DOS_PUNTOS);
        regla.nombre = linea.substr(0, posDosPuntos);

        /* Ahora hallamos la parte de los antecedentes y la de los consecuentes */
        size_t posSi = linea.find(SI);
        size_t posEntonces = linea.find(ENTONCES);
        string parteAntecedentes = linea.substr(posSi + strlen(SI), posEntonces - (posSi + strlen(SI)));
        string parteConsecuente = linea.substr(posEntonces + strlen(ENTONCES));

        /* Metemos en la regla la parte del consecuente y la del FC */
        size_t posFC = parteConsecuente.find(FC);
        regla.consecuente = parteConsecuente.substr(0, posFC);
        string fcStr = parteConsecuente.substr(posFC + strlen(FC));
        regla.fc = stof(fcStr);
        regla.fc_consecuente = regla.fc;

        /* Buscamos los operadores "y" y "o" */
        size_t pos = 0;
        size_t posY = parteAntecedentes.find(CONJUNCION, pos);
        size_t posO = parteAntecedentes.find(DISYUNCION, pos);
        const string operador_conjuncion = "y";
        const string operador_disyuncion = "o";

        while (!(posY == string::npos && posO == string::npos))
        {
            size_t next;
            string operador;
            if (posY != string::npos && (posO == string::npos || posY < posO))
            {
                next = posY;
                operador = operador_conjuncion;
            }
            else
            {
                next = posO;
                operador = operador_disyuncion;
            }
            regla.antecedentes.push_back(
                parteAntecedentes.substr(pos, next - pos));
            regla.operadores.push_back(operador);

            pos = next + 3;

            posY = parteAntecedentes.find(CONJUNCION, pos);
            posO = parteAntecedentes.find(DISYUNCION, pos);
        }
        string ult = parteAntecedentes.substr(pos);
        if (!ult.empty())
            regla.antecedentes.push_back(ult);

        reglas.push_back(regla);
        i++;
    }

    fichero.close();
    return 0;
}
