#include <libnotify/notify.h>
#include <stdio.h>
#include <time.h>
#include <string.h>
// Representacion de una tarea en codigo
typedef struct {
  const char* titulo; // importante ponerle limite al titulo, sino, puede hacer stackoverflow
  time_t fecha_limite;
} Tarea;

typedef struct {
  int cant_dias;
  char* mensaje;
} mensajes; 
// una tabla con los mensajes a armar
static const mensajes avisos[] = {
  {3600, "1 hora"},
  {10800, "3 horas"},
  {21600, "6 horas"},
  {43200, "12 horas"},
  {86400, "1 dia"},
  {172800, "2 dias"},
  {259200, "3 dias"},
  {604800, "una semana"}
}; // si se quieren agregar mas mensajes, solo se agrega el numero de dias y el mensaje de la noti

// Se explica sola, pero basicamente lanza una notificacion al sistema
int notificar(const char* titulo, char* descripcion){
      // Define un objecto notificacion
      NotifyNotification *notificacion;
      notificacion = notify_notification_new(
          titulo,descripcion,"dialog-information"
      ); // Aqui crea lo que acabamos de definir
      notify_init("Gradex"); // inicializa los componentes, Gradex es el nombre del proyecto, y el que se muestra en la noti
      notify_notification_show(notificacion,NULL);
      g_object_unref(notificacion);
      notify_uninit();
      return 0;
} 
int armar_descripcion(Tarea tarea, char* descripcion, size_t tam,const char* mensaje){ 
  int escritos = snprintf(descripcion, tam,"%s vence en menos de %s",tarea.titulo,mensaje);
    if (escritos < 0 || (size_t)escritos >= tam) {
      fprintf(stderr, "No se pudo preparar el aviso, probablemente el título es demasiado largo\n");
      return -1;
  }
  return 0;
}
int verificar(Tarea tarea){
  // calcula el tiempo restante a la tarea
  double tiempo_restante = difftime(tarea.fecha_limite,time(NULL));
  int tiempo = (int)tiempo_restante; // Solo para imprimirlo sin castearlo en cada linea
  printf("Tiempo restante: %d segundos (%d horas con %d minutos)\n",tiempo,tiempo/3600,(tiempo%3600)/60);
  if(tiempo_restante > 0 ){ // si es positivo, no ha vencido
    char descripcion[512];
    int largo = sizeof(avisos)/sizeof(avisos[0]);
    for(int i = 0; i<largo;i++){
      if(tiempo_restante <= avisos[i].cant_dias){
        if(armar_descripcion(tarea,descripcion,sizeof(descripcion),avisos[i].mensaje) != -1){
          notificar("Aviso",descripcion);
          return(avisos[i].cant_dias);
        } else{
          return -1;
        } 
      }
    }
  } 
  return 0; 
}
int main(int argc, char *argv[]){
  if(argc==3){
    char *fin;
    double tiempo = strtol(argv[2],&fin,10);
    if(*fin != '\0'){
      printf("ERROR: la conversion de tiempo fallo, compruebe los datos ingresados\n");
      return -1;
    } 
    Tarea tarea = {
        .titulo = argv[1], .fecha_limite = (time_t) tiempo
    };
    if(verificar(tarea)!=-1){
      return 0;
    }
  printf("Error, faltan argumentos\nUso: titulo de la tarea, unixtime de vencimiento");
  return -2; // no hay suficientes argumentos
  } 
}

