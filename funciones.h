#ifndef FUNCIONES_H
#define FUNCIONES_H

#include "sock-lib.h"
#include <time.h>
#include <signal.h>

#define TRUE 1
#define FALSE 0
#define MAXBUFF 100
#define NOMBRE_ARCHIVO "alumnos.dat"
#define NOMBRE_TMP "alumnos.dat.tmp"
#define NOMBRE_BAK "alumnos.dat.bak"

typedef struct alumno
{
	int legajo;
	int DNI;
	char nombre[20];
	char apellido[20];
	int repartido;
	int banned;
}alumno_t;

typedef struct nodo 
{
    alumno_t alum;
    struct nodo *next;
}nodo_t;

extern char nomex[20];

extern int socket_fd;

extern nodo_t *listaAlumnos;

extern pthread_mutex_t mutex_lista;

extern volatile sig_atomic_t server;

void *atenderAlumno(void*d);

nodo_t* crearNodo(alumno_t a);

nodo_t* insertarNodo(nodo_t**head, alumno_t a);

void liberarLista(nodo_t *h);

nodo_t* leerLista(const char *nombre);

int guardarLista(nodo_t *l);

int generarExamen(void);

void *controlBanned(void *a);

void sigint_handler(int sig);

void imprimirLista(nodo_t *h);

#endif //FUNCIONES_H