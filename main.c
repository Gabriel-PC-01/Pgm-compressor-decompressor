#include <stdio.h>
#include <stdlib.h>
#include "include/pgmio.h"


int main(int argc, char *argv[]){

	pgmImage img;


	if (argc!=3){
		printf("Formato: \n\t %s <imagemEntrada.pgm> <imagemSaida.pgm>\n",argv[0]);
		exit(1);
	}

	readPgmImage(&img,argv[1]);

	writePgmImage(&img, argv[2]);

	return 0;


}

