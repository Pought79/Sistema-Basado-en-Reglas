#ifndef BaseDeHechos_H
#define BaseDeHechos_H

#include <string>
#include <vector>
using namespace std;

struct Hecho
{
    string nombre;
    float fc;
};

/**
 * @brief Elimina un retorno de carro final ('\r') si existe.
 *
 * @param linea Cadena original.
 * @return Cadena sin el retorno de carro final.
 */
string eliminarRetornoCarro(const string &linea);

/**
 * @brief Comprueba si un hecho está contenido en la base de hechos (BH).
 *
 * @param hecho Nombre del hecho a buscar.
 * @param BH Base de hechos.
 * @return true si existe, false si no.
 */
bool contenida(const string &hecho, const vector<Hecho> &BH);

/**
 * @brief Obtiene el factor de certeza de un hecho dentro de BH.
 *
 * @param hecho Nombre del hecho.
 * @param BH Base de hechos.
 * @return FC si existe, 0.0 si no está.
 */
float getFCFromBH(string hecho, vector<Hecho> &BH);

/**
 * @brief Busca un hecho por nombre dentro de BH.
 *
 * @param nombre Nombre del hecho a buscar.
 * @param hechos Base de hechos.
 * @return Puntero al hecho si existe, nullptr si no.
 */
Hecho *encontrarHecho(const string &nombre, vector<Hecho> &hechos);

/**
 * @brief Añade o actualiza un hecho en BH.
 *
 * @param hecho Nombre del hecho.
 * @param BH Base de hechos.
 * @param fc Factor de certeza nuevo.
 */
void addBH(string hecho, vector<Hecho> &BH, float fc);

/**
 * @brief Devuelve la lista de factores de certeza para una lista de nombres de hechos.
 *
 * @param nombres Lista de nombres de hechos.
 * @param hechos Base de hechos.
 * @return Vector de factores de certeza.
 */
vector<float> obtenerListaFCFromHechos(vector<string> nombres, vector<Hecho> hechos);

/**
 * @brief Obtiene el FC del primer antecedente.
 *
 * @param antecedente Vector con un antecedente.
 * @param BH Base de hechos.
 * @return FC encontrado o 0.0 si no existe.
 */
float obtenerFCAntecedente(vector<string> antecedente, vector<Hecho> BH);

/**
 * @brief Elimina una meta de la lista de metas.
 *
 * @param meta Meta a eliminar.
 * @param metas Lista de metas.
 */
void eliminarMeta(const string &meta, vector<string> &metas);

/**
 * @brief Devuelve la siguiente meta a resolver.
 *
 * @param Metas Lista de metas pendientes.
 * @return Meta seleccionada (la primera).
 */
string seleccionarMeta(vector<string> &Metas);

/**
 * @brief Lee un fichero BH.txt y carga los hechos iniciales y la meta.
 *
 * @param hechosIniciales Vector donde se almacenarán los hechos.
 * @param meta Variable donde se guarda la meta leída.
 * @param nombreFichero Nombre del fichero a cargar.
 * @return 0 si todo fue bien, -1 si hubo error.
 */
int leerFicheroBH(vector<Hecho> &hechosIniciales, string &meta, string nombreFichero);

#endif
