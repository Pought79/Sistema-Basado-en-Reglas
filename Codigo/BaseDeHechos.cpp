#include <iostream>
#include <fstream>
#include <cstring>
#include "BaseDeHechos.h"

using namespace std;

#define RETORNO_CARRO '\r'
#define OBJETIVO "Objetivo"
#define FC ", FC="

string eliminarRetornoCarro(const string &linea)
{
    if (!linea.empty() && linea[linea.size() - 1] == RETORNO_CARRO)
    {
        return linea.substr(0, linea.size() - 1);
    }
    return linea;
}

bool contenida(const string &hecho, const vector<Hecho> &BH)
{
    for (size_t i = 0; i < BH.size(); i++)
    {
        if (hecho == BH[i].nombre)
        {
            return true;
        }
    }
    return false;
}
float getFCFromBH(string hecho, vector<Hecho> &BH)
{
    for (Hecho h : BH)
    {
        if (hecho == h.nombre)
        {
            return h.fc;
        }
    }
    return 0.0f;
}

Hecho *encontrarHecho(const string &nombre, vector<Hecho> &hechos)
{
    for (Hecho &h : hechos)
        if (h.nombre == nombre)
            return &h;

    return nullptr;
}
void addBH(string hecho, vector<Hecho> &BH, float fc)
{
    Hecho *h = encontrarHecho(hecho, BH);
    if (!h)
        BH.push_back({hecho, fc});
    else
    {
        h->fc = fc;
    }
}

vector<float> obtenerListaFCFromHechos(vector<string> nombres, vector<Hecho> hechos)
{
    vector<float> factoresDeCerteza;

    size_t i = 0;
    size_t j = 0;

    while (i < nombres.size())
    {
        j = 0;
        while (j < hechos.size() && nombres[i] != hechos[j].nombre)
        {

            j++;
        }
        if (j < hechos.size() && nombres[i] == hechos[j].nombre)
        {
            factoresDeCerteza.push_back(hechos[j].fc);
        }

        i++;
    }
    return factoresDeCerteza;
}
float obtenerFCAntecedente(vector<string> antecedente, vector<Hecho> BH)
{
    for (Hecho hecho : BH)
    {
        if (hecho.nombre == antecedente[0])
        {
            return hecho.fc;
        }
    }
    return 0.0f;
}

void eliminarMeta(const string &meta, vector<string> &metas)
{
    size_t i = 0;
    while (i < metas.size() && meta != metas[i])
    {
        i++;
    }
    if (i < metas.size() && meta == metas[i])
        metas.erase(metas.begin() + i);
}

string seleccionarMeta(vector<string> &Metas)
{
    return Metas.front();
}

int leerFicheroBH(vector<Hecho> &hechosIniciales, string &meta, string nombreFichero)
{
    ifstream fichero(nombreFichero);
    if (!fichero.is_open())
    {
        cerr << "Error al abrir el fichero BH.txt" << endl;
        return -1;
    }

    string linea;
    getline(fichero, linea);
    int numeroHechos = stoi(linea);

    for (int i = 0; i < numeroHechos; i++)
    {
        getline(fichero, linea);

        size_t posFC = linea.find(FC);
        string nombreHecho = linea.substr(0, posFC);
        string fcStr = linea.substr(posFC + strlen(FC));
        float fc = stof(fcStr);

        hechosIniciales.push_back({nombreHecho, fc});
    }

    getline(fichero, linea);

    linea = eliminarRetornoCarro(linea);
    if (linea == OBJETIVO)
    {
        getline(fichero, linea);
        linea = eliminarRetornoCarro(linea);
        meta = linea;
    }

    fichero.close();
    return 0;
}
