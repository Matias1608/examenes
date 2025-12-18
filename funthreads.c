#include "funciones.h"
#include "sock-lib.h"

void *atenderAlumno(void *d)
{
     int examen_fd;
    alumno_t alumno_th;
    datos_t datos_th;
    datos_th=*(datos_t*)d;
    char mensaje[MAXBUFF];
    memset(mensaje , 0 , MAXBUFF);
    printf("Conexion establecida desde %s\n", datos_th.direccion);
    if((recv(datos_th.nu_socket , &alumno_th.DNI , sizeof(int) , MSG_WAITALL))<=0)
    {
        perror("Error dni\n");
        close(datos_th.nu_socket);
        free(d);
        return NULL;
    };
    if((recv(datos_th.nu_socket , &alumno_th.legajo , sizeof(int) , MSG_WAITALL))<=0)
    {
        perror("Error leg\n");
        close(datos_th.nu_socket);
        free(d);
        return NULL;
    };

    pthread_mutex_lock(&mutex_lista);
    nodo_t *lista_aux=listaAlumnos;
    while(lista_aux != NULL)
    {
        if(alumno_th.legajo == lista_aux->alum.legajo)
        {
            if(alumno_th.DNI == lista_aux->alum.DNI)
            {
                
                if(lista_aux->alum.banned == FALSE)
                {
                    printf("--Alumno encontrado--\n");
                    printf("Se ha conectado el alumno: %s, %s.\n",lista_aux->alum.apellido,lista_aux->alum.nombre);
                    memset(mensaje,0,MAXBUFF);
                    snprintf(mensaje,MAXBUFF,"OK200\n\nBienvenido %s, %s.\n",lista_aux->alum.apellido,lista_aux->alum.nombre);
                    if((examen_fd=generarExamen())<0)
                    {
                        free(d);
                        close(datos_th.nu_socket);
                        pthread_mutex_unlock(&mutex_lista);
                        return NULL;
                    }
                    lista_aux->alum.repartido +=1;
                    break;
                }
                else
                {
                    printf("Alumno bloqueado temporalmente\n");
                    memset(mensaje,0,MAXBUFF);
                    snprintf(mensaje,MAXBUFF,"E403E - Alumno bloqueado temporalmente\n");
                    break;
                }
            }
            else
            {
               printf("El legajo no coincide con el DNI, se bloqueara al usuario por 5 minutos\n");
               memset(mensaje,0,MAXBUFF);
               snprintf(mensaje,MAXBUFF,"El legajo no coincide con el DNI, se bloqueara al usuario por 5 minutos. -E403E-\n");
               lista_aux->alum.banned=5;
               break;
            }
            
        }
        else
        {
            lista_aux=lista_aux->next;
        }
    }
    if(lista_aux == NULL)
    {
        printf("E404E - Alumno no encontrado\n");
        snprintf(mensaje,MAXBUFF,"E404E - Alumno no encontrado.\n");
    }
    if((guardarLista(listaAlumnos))==-1)
    {
        perror("Error al guardar la lista");
        pthread_mutex_unlock(&mutex_lista);
        return NULL;
    }
    pthread_mutex_unlock(&mutex_lista);
    int largoMsg=strlen(mensaje);
    send(datos_th.nu_socket, mensaje, largoMsg + 1, 0);
    send(datos_th.nu_socket,nomex, 20,0);


    free(d);
    close(datos_th.nu_socket);
    
    return NULL;
};

void *controlBanned(void *a)
{
    while(1)
    {
        sleep(60);

        pthread_mutex_lock(&mutex_lista);
        nodo_t *list_aux=listaAlumnos;
        
        while(list_aux != NULL)
        {
            if(list_aux->alum.banned>0)
            {
                list_aux->alum.banned -=1;
            }
            
            list_aux=list_aux->next;
        }
        pthread_mutex_unlock(&mutex_lista);
    }
    return NULL;
}