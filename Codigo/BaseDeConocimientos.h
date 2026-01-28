#ifndef BaseDeConocimientos_H
#define BaseDeConocimientos_H

#include <string>
#include <vector>

using namespace std;

struct Regla
{
    string nombre;
    vector<string> antecedentes;
    vector<string> operadores;
    string consecuente;
    float fc;
    float fc_consecuente;
};

/**
 * @brief Compara dos reglas campo a campo.
 *
 * @param r1 Primera regla.
 * @param r2 Segunda regla.
 * @return true si todas sus propiedades coinciden, false en caso contrario.
 */
bool compararReglas(const Regla &r1, const Regla &r2);

/**
 * @brief Extrae el consecuente de una regla.
 *
 * @param R Regla de la que se obtiene el consecuente.
 * @return Consecuente de la regla.
 */
string extraerConsecuente(const Regla &R);

/**
 * @brief Devuelve todas las reglas que tienen como consecuente el valor Meta.
 *
 * @param consecuentes Lista de consecuentes candidatos.
 * @param CC Conjunto de reglas.
 * @param Meta Consecuente buscado.
 * @return Vector con las reglas cuyo consecuente es Meta.
 */
vector<Regla> equiparar(vector<string> consecuentes, vector<Regla> &CC, string Meta);

/**
 * @brief Obtiene los consecuentes de todas las reglas del vector.
 *
 * @param reglas Vector de reglas.
 * @return Vector de consecuentes.
 */
vector<string> consecuentes(vector<Regla> &reglas);

/**
 * @brief Selecciona una regla del conjunto CC en base a su número de antecedentes, siendo elegida la regla con mayor número de antecedentes.
 *
 * @param CC Conjunto de reglas.
 * @return Regla seleccionada.
 */
Regla resolver(vector<Regla> CC);

/**
 * @brief Elimina del vector CC la regla que coincide con R.
 *
 * @param R Regla a eliminar.
 * @param CC Conjunto de reglas del que se elimina.
 */
void eliminarRegla(const Regla &R, vector<Regla> &CC);

/**
 * @brief Combina una lista de factores de certeza según los operadores lógicos asociados.
 *
 * @param listaFC Factores de certeza.
 * @param operadores Operadores que relacionan los antecedentes.
 * @return Factor de certeza resultante.
 */
float combinarAntecedentes(vector<float> listaFC, vector<string> operadores);

/**
 * @brief Combina varias reglas para obtener un nuevo factor de certeza final.
 *
 * @param regla Regla base.
 * @param reglas Reglas adicionales que influyen en el cálculo.
 * @return Factor de certeza combinado.
 */
float combinarReglas(Regla regla, vector<Regla> reglas);

/**
 * @brief Busca una regla equivalente a R dentro de la base de conocimiento.
 *
 * @param R Regla a buscar.
 * @param BC Base de conocimiento.
 * @return Puntero a la regla encontrada o nullptr si no existe.
 */
Regla *buscarEnBC(Regla &R, vector<Regla> &BC);

/**
 * @brief Devuelve los antecedentes de una regla.
 *
 * @param R Regla de la que se extraen los antecedentes.
 * @return Vector de antecedentes.
 */
vector<string> extraerAntecedentes(Regla R);

/**
 * @brief Lee un fichero de reglas y rellena el vector pasado por referencia.
 *
 * @param reglas Vector donde se almacenarán las reglas leídas.
 * @param nombreFichero Nombre del fichero de entrada.
 * @return 0 si todo ha ido correctamente o -1 si hay error.
 */
int leerFicheroBC(vector<Regla> &reglas, string nombreFichero);

#endif
