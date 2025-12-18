#include "funciones.h"

int main (void)
{

struct alumno datosAlumnos[5] = {
        {10101, 10101010, "Diego", "Maradona", 0, 0},
        {22222, 22222222, "Ernesto", "Guevara", 0, 0},
        {33333, 33333333, "Jose", "SanMartin", 0, 0},
        {44444, 44444444, "Juan", "Peron", 0, 0},
        {55555, 55555555, "Goku", "Son", 0, 0}
    };

nodo_t *lista;
lista = NULL;

for(int i = 0 ; i < 5 ; i++)
{
    insertarNodo(&lista , datosAlumnos[i]);
}

FILE *archivo = fopen(NOMBRE_ARCHIVO, "wb");

if(archivo == NULL)
{
    perror("Fallo apetura de archivo\n");
    return -1;
}

nodo_t *actual= lista;
while(actual != NULL)
{
fwrite(&(actual->alum),sizeof(alumno_t),1,archivo);
actual=actual->next;
}
fclose(archivo);
liberarLista(lista);
lista=NULL;
}