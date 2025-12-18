#include "funciones.h"
#include "sock-lib.h"

int main(void)
{
    int alumno_fd;
    int puerto=1608;
    int dni;
    int leg;
    int val;
    char buffer[MAXBUFF];
    int bytesleidos;

    listaAlumnos = leerLista(NOMBRE_ARCHIVO);
    imprimirLista(listaAlumnos);
    liberarLista(listaAlumnos);

    printf("Ingrese N°de legajo:\n");
    printf("\n");
    scanf("%d",&leg);
    printf("\n");
    printf("Ingrese DNI:\n");
    printf("\n");
    scanf("%d",&dni);
    printf("\n");
    printf("Usted a ingresado:\n\n-Leg:%d  - DNI:%d\n\nSon correctos los datos?\nPulse:\n1 - Si  2 - No\n\n", leg, dni);
    printf("\n");
    scanf("%d",&val);
    printf("\n");

    while(val != 1 && val != 2)
    {
        printf("Ingrese un valor valido:\n\n1 - Si\n\n 2 - No\n\n");
        scanf("%d",&val);
        printf("\n");
    }

    while(val == 2)
    {
        printf("Ingrese N°de legajo:\n");
        printf("\n");
        scanf("%d",&leg);
        printf("\n");
        printf("Ingrese DNI:\n");
        printf("\n");
        scanf("%d",&dni);
        printf("\n");
        printf("Usted a ingresado:\n\n-Leg:%d  - DNI:%d\n\nSon correctos los datos?\nPulse:\n\1 - Si  2 - No\n\n", leg, dni);
        printf("\n");
        scanf("%d",&val);
        printf("\n");

        while(val != 1 && val != 2)
        {
            printf("Ingrese un valor valido:\n1 - Si  2 - No\n\n");
            scanf("%d",&val);
            printf("\n");
        }
    }

    if((alumno_fd=ConectarAlServidor("localhost",puerto))==-1)
    {
        perror("Fallo conexion con el servidor");
        exit(EXIT_FAILURE);
    }

    send(alumno_fd,&dni,sizeof(dni),0);
    send(alumno_fd,&leg,sizeof(leg),0);
    bytesleidos=recv(alumno_fd, buffer ,MAXBUFF-1,0);
    buffer[bytesleidos]=0;
    printf("%s",buffer);
    fflush(stdout);
    char nombre_examen[20];
    recv(alumno_fd,nombre_examen,20,MSG_WAITALL);
    printf("Se descargara el examen %s\n", nombre_examen);

}