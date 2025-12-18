#include "funciones.h"
#include "sock-lib.h"


int main(void)
{

    srand(time(NULL));
    listaAlumnos=leerLista(NOMBRE_ARCHIVO);
    int puerto=1608;
    datos_t datos_cli;
    if(pthread_mutex_init(&mutex_lista,NULL)!=0)
    {
        perror("Fallo inicializacion del mutex");
        return 1;
    }
    socket_fd=AperturaDelSocket(puerto);
    if(socket_fd==-1)
    {
        perror("Error al abrir el socket");
    }

    pthread_t nuevoAlumno;

    pthread_t ctrlBanned;

    pthread_create(&ctrlBanned, NULL,controlBanned,NULL);

    pthread_detach(ctrlBanned);

    signal(SIGINT,sigint_handler);

    while(server==1)
    {
        AceptarConexion(socket_fd,&datos_cli);

        if(datos_cli.nu_socket==-1)
        {
            perror("Fallo conexion");
        }
        else
        {
            datos_t *datos;
            datos = malloc(sizeof(datos_t));
            memset(datos,0,sizeof(datos_t));
            *datos = datos_cli;
            pthread_create(&nuevoAlumno,NULL,atenderAlumno,(void *)datos);
            pthread_detach(nuevoAlumno);
        }
    }

    close(socket_fd);
    guardarLista(listaAlumnos);
    liberarLista(listaAlumnos);
    pthread_mutex_destroy(&mutex_lista);



    return 0;
};

