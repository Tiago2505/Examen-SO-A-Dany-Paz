/* examen.cpp
   Completar el cuerpo de cada funcion. No cambiar el nombre, los
   parametros ni el tipo de retorno de ninguna funcion. */

   //hola
#include "examen.h"

/* Ej: direccion 8193 -> en que pagina cae y que tan adentro de esa pagina esta. */
pair<int, int> dividir_direccion(int direccion_logica)
{
    int numero_pagina = direccion_logica / TAMANO_PAGINA;
    int desplazamiento = direccion_logica % TAMANO_PAGINA;

    return {numero_pagina, desplazamiento};
}

/* Ej: lo contrario a la anterior, arma la direccion real a partir del marco y el desplazamiento. */
int calcular_direccion_fisica(int marco, int desplazamiento)
{
    return (marco * TAMANO_PAGINA) + desplazamiento;
}

/* Ej: dado el numero de pagina, en que marco de memoria fisica esta guardada. */
int buscar_marco(const vector<int> &tabla_paginas, int numero_pagina)
{
    if (numero_pagina < 0 || numero_pagina >= tabla_paginas.size())
    {
        return -1;
    }

    return tabla_paginas[numero_pagina];
    ;
}

/* Ej: revisar si la pagina ya esta en la TLB antes de ir a la tabla completa. */
int consultar_tlb(const vector<pair<int, int>> &tlb, int numero_pagina)
{
    for (auto elemento : tlb)
    {
        if (elemento.first == numero_pagina)
        {
            return elemento.second;
        }
    }

    return -1;
}

/* Ej: si la memoria esta llena, cual pagina sacar (la que llevas mas tiempo sin usar). */

int pagina_a_reemplazar_lru(const vector<int> &historial_acceso, int cantidad_marcos)
{
    vector<int> paginas;

    for (int i = historial_acceso.size() - 1; i >= 0; i--)
    {

        bool existe = false;

        for (int pagina : paginas)
        {
            if (pagina == historial_acceso[i])
            {
                existe = true;
                break;
            }
        }

        if (!existe)
        {
            paginas.push_back(historial_acceso[i]);
        }

        if (paginas.size() == cantidad_marcos)
        {
            break;
        }
    }

    if (paginas.empty())
    {
        return -1;
    }

    return paginas.back();
}

/* Ej: hay espacio libre en total pero ningun hueco individual alcanza para el proceso. */
bool hay_fragmentacion_externa(const vector<int> &huecos_libres, int tamano_proceso)
{
    int suma = 0;

    for (int hueco : huecos_libres)
    {
        suma += hueco;

        if (hueco >= tamano_proceso)
        {
            return false;
        }
    }

    return suma >= tamano_proceso;
}

/* Ej: igual que buscar_marco pero en dos pasos, primero nivel1 y luego nivel2. */
int buscar_marco_jerarquico(
    const vector<int> &tabla_nivel1,
    const vector<vector<int>> &tablas_nivel2,
    int indice_nivel1,
    int indice_nivel2)
{
    if (indice_nivel1 < 0 || indice_nivel1 >= tabla_nivel1.size())
    {
        return -1;
    }

    int indice_tabla = tabla_nivel1[indice_nivel1];

    if (indice_tabla < 0 || indice_tabla >= tablas_nivel2.size())
    {
        return -1;
    }

    if (indice_nivel2 < 0 || indice_nivel2 >= tablas_nivel2[indice_tabla].size())
    {
        return -1;
    }

    return tablas_nivel2[indice_tabla][indice_nivel2];
}

/* Ej: quiero el registro 3 de un archivo con registros de tamano fijo, sin leer todo lo demas. */
string leer_registro_directo(
    const string &contenido_archivo,
    int tamano_registro,
    int numero_registro)
{
    int posicion = tamano_registro * numero_registro;

    if (tamano_registro <= 0 || numero_registro < 0 || posicion >= contenido_archivo.size())
    {
        return "";
    }

    return contenido_archivo.substr(posicion, tamano_registro);
}

/* Ej: tamano del archivo y tamano de bloque, en cuantos bloques completos se guarda. */
int calcular_bloques_necesarios(int tamano_archivo, int tamano_bloque)
{
    if (tamano_bloque <= 0 || tamano_archivo <= 0)
    {
        return 0;
    }

    return (tamano_archivo + tamano_bloque - 1) / tamano_bloque;
}

/* Ej: si borras el original, con hard link el contenido sigue ahi, con symbolic link se rompe. */
string leer_desde_enlace(const string &contenido_original, bool es_hard_link)
{
    if (es_hard_link)
    {
        return contenido_original;
    }

    return "";
}
