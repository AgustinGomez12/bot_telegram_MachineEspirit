#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <curl/curl.h>
//https://github.com/AgustinGomez12/bot_telegram_MachineEspirit <--link repo
struct memory {
  char *response;
  size_t size;
};
static size_t cb(char *data, size_t size, size_t nmemb, void *clientp);
void lecturaSegura(FILE *);
void revicionPedido(char *);
void busquedaTiempo(char*,char*,char[]);
void imprecionComand(char*,char[],char[],char[]);
int main(int argc, char *argv[]){
  char token[300] = {0};
  FILE *archToken = fopen("token.txt","r");
  FILE *guardadoEmiciones = NULL;
  FILE *explicacion = NULL;
  fscanf(archToken,"%s",token);
  fclose(archToken);
  
  char url[6][300] = {
	"https://api.telegram.org/bot%s/getUpdates",
	"https://api.telegram.org/bot%s/getUpdates?offset=%ld",
	"https://api.telegram.org/bot%s/sendMessage?chat_id=%ld&text=%s%s%s",
	"https://api.telegram.org/bot%s/sendMessage?chat_id=%ld&text=%s",
	"https://api.telegram.org/bot%s/sendMessage?chat_id=%ld&text=%s%s%s%s",
	"https://api.telegram.org/bot%s/sendPhoto?chat_id=%ld&photo=%s&caption=%s"
  };
  
  size_t tam = sizeof(token) * sizeof(url[0]);
  char *api_url = NULL,*updateId = NULL,*chatId = NULL,*textoChat = NULL;
  char *firstNameChat = NULL,firstName[100] = {0};
  
  long offset = 0,id = 0;

  char sld[2][100] = {
	"%20el%20espiritud%20maquina%20dise%20hola",
	"%0APara%20empezar%20introduzca--->comandos"
  };
  
  char desp[100] = "adios%20que%20el%20emperador%20te%20proteja";
  char img[7][400] = {
	"https://i.pinimg.com/1200x/69/af/74/69af74b4c6fb0ad8ede658043d9546d5.jpg",
	"https://i.pinimg.com/736x/cd/fb/1a/cdfb1a43c69891e0af2b9b91a4927350.jpg",
	"https://i.pinimg.com/736x/e9/3f/d6/e93fd6ca1187d233c1a6f39bbb1a46ea.jpg",
	"https://i.pinimg.com/1200x/90/a4/ed/90a4eda3fff1cce47ad75aae99f37dca.jpg",
	"https://i.pinimg.com/1200x/2a/d1/ee/2ad1ee9decd35d00f8ded12dfafd2cb2.jpg",
	"https://i.pinimg.com/736x/0a/75/28/0a75284543db3794d55aea9347f45912.jpg",
	"https://i.pinimg.com/736x/3d/54/cc/3d54cce51ca750adc3e6a66786e6d619.jpg"	
  };
  
 
  char com[4][200] = {
	"Recopilacion%20de%20datos%20del%20espiritud%20maquina:%0A",  
	"que%20es%20warhammer%2040k%20--->1%0A",
	"Orkos%20--->2%0AMarines%20Espaciales--->3%0AEldars--->4%0A",
	"Caos--->5%0AImperio%20Tau--->6%0ATiranidos%20--->7%0A"	
  };
  
  int validacionTexto[3] = {100,100,100};
  int validacionTexto2[9] = {1,1,1,1,1,1,1,1};
  char textIncial[50] = {0},*tiempoUnix = NULL,tiempo[100] = {0};
  char lorem[900] = {0};
  
  
  CURLcode res;
  while(1){
  CURL *curl = curl_easy_init();
  struct memory chunk = {0};
  if(curl) {
	  api_url = malloc(tam);
	  revicionPedido(api_url);
	  snprintf(api_url,tam,url[0],token);
	  if(offset > 0){
		  api_url = realloc(api_url, tam * sizeof(url[1]));
		  revicionPedido(api_url);
		  snprintf(api_url,tam,url[1],token,offset);
		   
	  }
	  
	  if(validacionTexto[0] == 0){
		  api_url = realloc(api_url, tam * sizeof(url[2]));
		  revicionPedido(api_url);
		  snprintf(api_url,tam,url[2],token,id,firstName,sld[0],sld[1]);
		  guardadoEmiciones = fopen("mensajesEnviados.txt","a");
		  fprintf(guardadoEmiciones,"%s %s %s\n",firstName,sld[0],sld[1]);
		  fprintf(guardadoEmiciones,"Tiempo:%s\n------\n",tiempo);
		  fclose(guardadoEmiciones);
		  validacionTexto[0] = 100;
	  }
	  
	  if(validacionTexto[1] == 0){
		  api_url = realloc(api_url, tam * sizeof(url[3]));
		  revicionPedido(api_url);
		  snprintf(api_url,tam,url[3],token,id,desp);
		  guardadoEmiciones = fopen("mensajesEnviados.txt","a");
		  fprintf(guardadoEmiciones,"Tiempo:%s\n",tiempo);
		  fprintf(guardadoEmiciones,"%s",firstName);
		  fprintf(guardadoEmiciones,"%s \n------\n",desp);
		  fclose(guardadoEmiciones);
		  validacionTexto[1] = 100;		  
	  }
      
	 if(validacionTexto[2] == 0){
		  api_url = realloc(api_url, tam * sizeof(url[3]));
		  revicionPedido(api_url);
		  snprintf(api_url,tam,url[4],token,id,com[0],com[1],com[2],com[3]);
		  guardadoEmiciones = fopen("mensajesEnviados.txt","a");
		  fprintf(guardadoEmiciones,"%s\n",firstName);
		  fprintf(guardadoEmiciones,"Tiempo:%s\n",tiempo);
		  fprintf(guardadoEmiciones,"%s %s %s %s\n",com[0],com[1],com[2],com[3]);
		  fprintf(guardadoEmiciones,"\n-----\n");
		  fclose(guardadoEmiciones);
		  validacionTexto[2] = 100;
	  }
		 
	 if(validacionTexto2[0] == 0){
		 api_url = realloc(api_url, tam * sizeof(url[5])); 
		 revicionPedido(api_url);
		 explicacion = fopen("introduccion.txt","r");
		 guardadoEmiciones = fopen("mensajesEnviados.txt","a");
		 fprintf(guardadoEmiciones,"%s\n",firstName);
		 fprintf(guardadoEmiciones,"Tiempo:%s\n",tiempo);
		 fprintf(guardadoEmiciones,"Introduccion");
		 fprintf(guardadoEmiciones,"\n-----\n");
		 lecturaSegura(explicacion);
		 fscanf(explicacion,"%800[^\n]s",lorem);
		 snprintf(api_url,tam,url[5],token,id,img[0],lorem);
		 fclose(explicacion);
		 fclose(guardadoEmiciones);
		 validacionTexto2[0] = 1;
	 }
	 if(validacionTexto2[1] == 0){
		 api_url = realloc(api_url, tam * sizeof(url[5])); 
		 revicionPedido(api_url);
		 explicacion = fopen("orkos.txt","r");
		 guardadoEmiciones = fopen("mensajesEnviados.txt","a");
		 fprintf(guardadoEmiciones,"%s\n",firstName);
		 fprintf(guardadoEmiciones,"Tiempo:%s\n",tiempo);
		 fprintf(guardadoEmiciones,"Orkos");
		 fprintf(guardadoEmiciones,"\n-----\n");
		 fscanf(explicacion,"%800[^\n]s",lorem);
		 lecturaSegura(explicacion);
		 snprintf(api_url,tam,url[5],token,id,img[1],lorem);
		 fclose(explicacion);
		 fclose(guardadoEmiciones);
		 validacionTexto2[1] = 1;
	 }
	 if(validacionTexto2[2] == 0){
		 api_url = realloc(api_url, tam * sizeof(url[5])); 
		 revicionPedido(api_url);
		 explicacion = fopen("marines.txt","r");
		 guardadoEmiciones = fopen("mensajesEnviados.txt","a");
		 fprintf(guardadoEmiciones,"%s\n",firstName);
		 fprintf(guardadoEmiciones,"Tiempo:%s\n",tiempo);
		 fprintf(guardadoEmiciones,"Marines");
		 fprintf(guardadoEmiciones,"\n-----\n");
		 fscanf(explicacion,"%800[^\n]s",lorem);
		 lecturaSegura(explicacion);
		 snprintf(api_url,tam,url[5],token,id,img[2],lorem);
		 fclose(explicacion);
		 fclose(guardadoEmiciones);
		 validacionTexto2[2] = 1;
	 } 
	 if(validacionTexto2[3] == 0){
		 api_url = realloc(api_url, tam * sizeof(url[5])); 
		 revicionPedido(api_url);
		 explicacion = fopen("eldars.txt","r");
		 guardadoEmiciones = fopen("mensajesEnviados.txt","a");
		 fprintf(guardadoEmiciones,"%s\n",firstName);
		 fprintf(guardadoEmiciones,"Tiempo:%s\n",tiempo);
		 fprintf(guardadoEmiciones,"Eldars");
		 fprintf(guardadoEmiciones,"\n-----\n");
		 fscanf(explicacion,"%950[^\n]s",lorem);
		 lecturaSegura(explicacion);
		 snprintf(api_url,tam,url[5],token,id,img[3],lorem);
		 fclose(explicacion);
		 fclose(guardadoEmiciones);
		 validacionTexto2[3] = 1;
	 }
	 if(validacionTexto2[4] == 0){
		 api_url = realloc(api_url, tam * sizeof(url[5])); 
		 revicionPedido(api_url);
		 explicacion = fopen("caos.txt","r");
		 guardadoEmiciones = fopen("mensajesEnviados.txt","a");
		 fprintf(guardadoEmiciones,"%s\n",firstName);
		 fprintf(guardadoEmiciones,"Tiempo:%s\n",tiempo);
		 fprintf(guardadoEmiciones,"Caos");
		 fprintf(guardadoEmiciones,"\n-----\n");
		 fscanf(explicacion,"%950[^\n]s",lorem);
		 lecturaSegura(explicacion);
		 snprintf(api_url,tam,url[5],token,id,img[4],lorem);
		 fclose(explicacion);
		 fclose(guardadoEmiciones);
		 validacionTexto2[4] = 1;
	 }
	 if(validacionTexto2[5] == 0){
		 api_url = realloc(api_url, tam * sizeof(url[5])); 
		 revicionPedido(api_url);
		 explicacion = fopen("tau.txt","r");
		 guardadoEmiciones = fopen("mensajesEnviados.txt","a");
		 fprintf(guardadoEmiciones,"%s\n",firstName);
		 fprintf(guardadoEmiciones,"Tiempo:%s\n",tiempo);
		 fprintf(guardadoEmiciones,"Tau");
		 fprintf(guardadoEmiciones,"\n-----\n");
		 fscanf(explicacion,"%950[^\n]s",lorem);
		 lecturaSegura(explicacion);
		 snprintf(api_url,tam,url[5],token,id,img[5],lorem);
		 fclose(explicacion);
		 fclose(guardadoEmiciones);
		 validacionTexto2[5] = 1;
	 }
	 if(validacionTexto2[6] == 0){
		 api_url = realloc(api_url, tam * sizeof(url[5])); 
		 revicionPedido(api_url);
		 explicacion = fopen("tiranidos.txt","r");
		 guardadoEmiciones = fopen("mensajesEnviados.txt","a");
		 fprintf(guardadoEmiciones,"%s\n",firstName);
		 fprintf(guardadoEmiciones,"Tiempo:%s\n",tiempo);
		 fprintf(guardadoEmiciones,"Tiranidos");
		 fprintf(guardadoEmiciones,"\n-----\n");
		 fscanf(explicacion,"%950[^\n]s",lorem);
		 lecturaSegura(explicacion);
		 snprintf(api_url,tam,url[5],token,id,img[6],lorem);
		 fclose(explicacion);
		 fclose(guardadoEmiciones);
		 validacionTexto2[6] = 1;
	 }
	 
    curl_easy_setopt(curl, CURLOPT_URL, api_url);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, cb);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, (void *)&chunk);
  
    res = curl_easy_perform(curl);
    if(res != 0){
      printf("Error Codigo: %d\n", res);
	}
	
	printf("%s\n", chunk.response);
	
	
	
	updateId = strstr(chunk.response,"\"update_id\":");
	if(updateId != NULL){
		updateId = strstr(updateId,":");
		updateId += 1;
		offset = strtol(updateId,NULL,10) + 1;
		chatId = strstr(chunk.response,"\"chat\":");
		chatId = strstr(chatId,"id");
		chatId = strstr(chatId,":");
		chatId += 1;
		id = strtol(chatId,NULL,10);
		firstNameChat = strstr(chunk.response,"\"first_name\":");
		firstNameChat = strstr(firstNameChat,":");
		firstNameChat = strstr(firstNameChat,"\"");
		firstNameChat += 1;
		for(int i = 0;i < 100; i++)
			firstName[i] = '\0';
		for(int i = 0; firstNameChat[i] != '"'; i++){
			firstName[i] = firstNameChat[i];
		}
		busquedaTiempo(tiempoUnix,chunk.response,tiempo);

		
		if(id > 0){
			textoChat = strstr(chunk.response,"\"text\":");
			textoChat = strstr(textoChat,":");
			textoChat += 1;
			for(int i = 0; i < 50; i++)
			textIncial[i] = '\0';
			for(int i = 0; textoChat[i] != '}' ; i++){
				textIncial[i] = *(textoChat + i);
			}
	
			validacionTexto[0] = strcmp(textIncial,"\"hola\"");
			validacionTexto[1] = strcmp(textIncial,"\"chau\"");
			validacionTexto[2] = strcmp(textIncial,"\"comandos\"");
			
			validacionTexto2[0] = strcmp(textIncial,"\"1\"");
			validacionTexto2[1] = strcmp(textIncial,"\"2\"");
			validacionTexto2[2] = strcmp(textIncial,"\"3\"");
			validacionTexto2[3] = strcmp(textIncial,"\"4\"");
			validacionTexto2[4] = strcmp(textIncial,"\"5\"");
			validacionTexto2[5] = strcmp(textIncial,"\"6\"");
			validacionTexto2[6] = strcmp(textIncial,"\"7\"");
		}
		
	}
		
	free(api_url);
    free(chunk.response);
    curl_easy_cleanup(curl);
	sleep(2);
  }
  }
  }

static size_t cb(char *data, size_t size, size_t nmemb, void *clientp){
	size_t realsize = size * nmemb;
	struct memory *mem = clientp;
	
	char *ptr = realloc(mem->response, mem->size + realsize + 1);
	if(!ptr)
		return 0;  /* out of memory */
	
	mem->response = ptr;
	memcpy(&(mem->response[mem->size]), data, realsize);
	mem->size += realsize;
	mem->response[mem->size] = 0;
	
	return realsize;
}
void lecturaSegura(FILE *x){
	if(x == NULL){
		printf("No se pudo abrir el archivo");
		exit(5);
	}
}	
void revicionPedido(char *y){
	if(y == NULL){
		printf("No se puedo reservar :( \n");
		exit(4);
	}
}
void busquedaTiempo(char *tiempoUnix,char *response,char tiempo[]){
	tiempoUnix = strstr(response,"\"date\":");
	tiempoUnix = strstr(tiempoUnix,":");
	tiempoUnix += 1;
	for(int i = 0; i < 100;i++)
		tiempo[i] = '\0';
	for(int i = 0; tiempoUnix[i] != ',';i++)
		tiempo[i] = tiempoUnix[i];
}

	
