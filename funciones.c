#include "funciones.h"

int socket_fd;

volatile sig_atomic_t server=1;

nodo_t *listaAlumnos;

pthread_mutex_t mutex_lista;

char nomex[20];

nodo_t* crearNodo(alumno_t a)
{
    nodo_t *nuevoNodo=(nodo_t*)malloc(sizeof(nodo_t));

    if(nuevoNodo == NULL)
    {
        perror("ERROR AL CREAR NODO");
        exit(1);
    };

    nuevoNodo->alum=a;
    nuevoNodo->next=NULL;
    return nuevoNodo;
};

nodo_t* insertarNodo(nodo_t**head, alumno_t a)
{
    nodo_t *nuevo = crearNodo(a);

    if(*head == NULL)
    {
        *head = nuevo;
    }
    else
    {
        nodo_t *temp = *head;
        while(temp->next != NULL)
        {
            temp = temp->next;
        };
        temp->next = nuevo;
    }
    return nuevo;
};

void liberarLista(nodo_t *h)
{
    nodo_t *actual = h;
    nodo_t *sig;
    while(actual !=NULL)
    {
        sig=actual->next;
        free(actual);
        actual=sig;
    }
};

nodo_t* leerLista(const char *nombre)
{
    FILE *archivo = fopen(nombre,"rb");
    if(archivo==NULL)
    {
        perror("Error al abrir el archivo\n");
    }
    alumno_t tempAl;
    nodo_t *head=NULL;
    
    while(fread(&tempAl,sizeof(alumno_t),1,archivo)==1)
    {
        insertarNodo(&head,tempAl);
    }
    if(ferror(archivo))
    {
        perror("Error al cargar alumnos.dat\n");
        liberarLista(head);
        head=NULL;
    }
    return head;
};

int guardarLista(nodo_t *l)
{
    int lista_fd=open(NOMBRE_TMP, O_CREAT | O_WRONLY | O_TRUNC, 0666);

if(lista_fd <0)
{
    perror("Fallo apetura de archivo\n");
    return -1;
}

nodo_t *actual= l;
while(actual != NULL)
{
if((write(lista_fd,&(actual->alum),sizeof(alumno_t)))!=sizeof(alumno_t))
{
    perror("error al escribir datos");
    close(lista_fd);
    unlink(NOMBRE_TMP);
    return -1;
}
actual=actual->next;
}

if(close(lista_fd)!=0)
{
    perror("error");
    return -1;
}
if((rename(NOMBRE_ARCHIVO,NOMBRE_BAK))!=0)
{
    perror("Error cambiando nombre");
}
if((rename(NOMBRE_TMP,NOMBRE_ARCHIVO))!=0)
{
    perror("Error cambiando nombre");
    return -1;
}
return 0;
}

int generarExamen(void)
{
    memset(nomex,0,sizeof(nomex));
    int num_ex=(rand()%4)+1;
    snprintf(nomex,20,"T%d.tar.gz",num_ex);
    int exam_fd = open(nomex,O_RDWR | O_CREAT | O_TRUNC,0666);
    if((exam_fd )==-1)
    {
        perror("fallo crear el archivo");
        return -1;
    }
    char contexam[]="algo algo algo algo algo algo algo algo.";
    if((write(exam_fd,contexam,sizeof(contexam)))!=sizeof(contexam))
    {
        perror("Error al escribir datos examen");
        return -1;
    }
    printf("Se ha generado el archivo %s.\n",nomex);
    return exam_fd;
}

void sigint_handler(int sig)
{
    server=0;
}

void imprimirLista(nodo_t *h)
{
    nodo_t *aux=h;
    alumno_t alumno;
    while(aux != NULL)
    {
        alumno=aux->alum;
        printf("Alumno:%s,%s\n", alumno.apellido,alumno.nombre);
        printf("Legajo:%d\nDNI:%d\n", alumno.legajo,alumno.DNI);
        aux=aux->next;
    }
}