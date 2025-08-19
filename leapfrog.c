//Programacion y metodos numericos 1S-2023
//Profesora Dra. Patricia Arévalo
//Saulo Bernal Moreira

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct particula{
	double r[3], v[3], a[3];
	double m;
} particula;

int col_detector(particula *p, int n, double r){
	int is_col = 0;
	double rij[3], r2;

	for(int i = 0; i < n ; i++){
        for(int j = i+1; j < n ; j++){
        	
        	//calculamos rij
            for(int k = 0; k < 3; k++) rij[k] = p[j].r[k] - p[i].r[k];  //vector que va de particula i a particula j
            
            r2 = 0.0;
            for(int k = 0; k < 3; k++) r2 += pow(rij[k], 2);       //modulo cuadrado del vector entre i y j

            if(sqrt(r2) < r){
            	is_col = 1;
            	printf("Colision entre %d y %d!\n", i+1, j+1);
            }
    	}
    }

    return is_col;
}

void update_mov(particula *p, double dt, int n){
	for(int np = 0; np < n; np++){
		for(int i = 0; i < 3; i++){
			p[np].v[i] += 0.5 * p[np].a[i] * dt;
			p[np].r[i] += p[np].v[i] * dt;
		}
	}
}

void update_f(particula *p, int n){
	
	double rij[3], r2, r3;

	//Si la tercera masa no existe, no se considera para el calculo posterior
	if(p[n-1].m == 0) n = n - 1;

	for(int i = 0; i < n ; i++)
		for (int k = 0; k < 3; k++) p[i].a[k] = 0.0;

	for(int i = 0; i < n ; i++){
        for(int j = i+1; j < n ; j++){
        	
        	//calculamos rij
            for(int k = 0; k < 3; k++) rij[k] = p[j].r[k] - p[i].r[k];  //vector que va de particula i a particula j
            
            r2 = 0.0;
            for(int k = 0; k < 3; k++) r2 += pow(rij[k], 2);       //modulo cuadrado del vector entre i y j

            r3 = r2 * sqrt(r2);
            //printf("r_%d->%d: %lf\n", i+1, j+1, r3);

            for(int k = 0; k < 3; k++){
                p[i].a[k] += p[j].m * rij[k] / r3;  //vamos sumando las aceleraciones que siente i debido a cada j, para cada coordenada
                p[j].a[k] -= p[i].m * rij[k] / r3;  //aprovechamos acción y reacción
        	}

    	}
    }
}

double energia_actual(particula *p, int n){
	//
	double Ek, Ep;
	Ek = Ep = 0.0;

	double rij[3], r2, r;

	//Si la tercera masa no existe, no se considera para el calculo posterior
	//printf("m: %lf\n", p[n-1].m);
	if(p[n-1].m <= 0) n = n - 1;

	//printf("n: %d\n", n);

	for(int i = 0; i < n ; i++){
        for(int j = i+1; j < n ; j++){
        	
        	//calculamos rij
            for(int k = 0; k < 3; k++) rij[k] = p[j].r[k] - p[i].r[k];  //vector que va de particula i a particula j
            
            r2 = 0.0;
            for(int k = 0; k < 3; k++){
            	r2 += pow(rij[k], 2);       //modulo cuadrado del vector entre i y j
            }
            
            r = sqrt(r2);

        	Ep -= (p[i].m * p[j].m) / r;
        	//printf("mj: %lf\n", p[j].m);
        }
        
        for(int k = 0; k < 3; k++){
            Ek += 0.5 * p[i].m * pow(p[i].v[k], 2);
        }
        //printf("Ek:%lf\n", Ek);
    }

    return (Ek + Ep);
}

int main(int argc, char const *argv[]){	
	//Inicializamos el numero de particulas
	int n_part = 3;

	//Definimos el intervalo de tiempo y el paso
	float t, dt;

	//Definimos las variables de la particula 3
	double r_3[3], v_3[3], m_3;

	//Se extraen los datos de la linea de comandos
	if(argc > 9){
		t = atof(argv[1]);
		dt = atof(argv[2]);
		
		for(int i = 0; i < 3; i++){
			r_3[i] = atof(argv[i+3]);
			v_3[i] = atof(argv[i+6]);
		}
		m_3 = atof(argv[9]);
	}
	else{
		printf("No ha ingresado la cantidad necesaria de argumentos\n");
		printf("t dt r3x r3y r3z v3x v3y v3z m3\n");
		return 0;
	}	

	//Inicializamos el arreglo de particulas
	particula p[n_part];

	//Inicializamos las masas iniciales
	for(int i = 0; i < n_part - 1; i++){
		p[i].m = 2;
	}

	//Inicializamos las posiciones iniciales
	double phi;
	for(int i = 0; i < n_part - 1; i++){
		phi = i * 2 * M_PI / (float) (n_part - 1);
		p[i].r[0] = cos(phi);
		p[i].r[1] = sin(phi);
		p[i].r[2] = 0.0;

		printf("Pos inicial particula %d: %lf, %lf\n", i+1, p[i].r[0], p[i].r[1]);
	}

	//Inicializamos las velocidades iniciales
    double v_abs = 1.0 / 2;
    for(int i = 0; i < n_part - 1 ; i++){
        phi = i * 2 * M_PI / (float) (n_part - 1);
        p[i].v[0] = v_abs * sin(phi);
        p[i].v[1] = -v_abs * cos(phi);
        p[i].v[2] = 0.0;

        printf("Vel inicial particula %d: %lf, %lf\n", i+1, p[i].v[0], p[i].v[1]);
    }

    //Inicializamos los valores de la tercera particula
    if(m_3 > 0){
	    p[2].m = m_3;
	    for(int k = 0; k < 3; k++){
	    	p[2].r[k] = r_3[k];
	    	p[2].v[k] = v_3[k];
	    }
		printf("Pos inicial particula %d: %lf, %lf\n", 3, p[2].r[0], p[2].r[1]);
	    printf("Vel inicial particula %d: %lf, %lf\n", 3, p[2].v[0], p[2].v[1]);
	} else{
	    p[2].m = 0;
	    for(int k = 0; k < 3; k++){
	    	p[2].r[k] = 0;
	    	p[2].v[k] = 0;
	    }
	}
    
	//Actualizamos las aceleraciones de cada masa
	update_f(p, n_part);

    //Podemos definir una perturbacion en la velocidad
    //p[0].v[1] += 0.1;

	//Para detectar la primera colision y detener el simulacion (default desactivado: 0)
	int col = 0;
	//Inicializamos el radio minimo de colision
	double r_min;
	if(col){
		r_min = 0.1;
	}

	double Ei = 0.0;
	double Ef = 0.0;

	//Guardamos la energía inicial
	Ei = energia_actual(p, n_part);
	printf("Energia inicial del sistema: %lf\n", Ei);
	
	//Abrimos el archivo que guardara los datos de la simulacion
	FILE *archivo = fopen("datos.txt", "w");

	//Iniciamos la simulacion
	for(float i = 0.0; i < t; i += dt){
		//printf("%d\n", i);

		for(int j = 0; j < n_part; j++){
			//printf("Pos %d: (%f, %f)\n", j, p[j].r[0], p[0].r[1]);
			//printf("Vel %d: (%f, %f)\n", j, p[j].v[0], p[1].v[1]);

			//Dato guardado en 2D
			fprintf(archivo, "%f %f ", p[j].r[0], p[j].r[1]);

			//Dato guardado en 3D
			//fprintf(archivo, "%f %f %f ", p[j].r[0], p[j].r[1], p[j].r[2]);
		}
		fprintf(archivo, "\n");

		//Actualizamos las componentes de la posicion y velocidad
		update_mov(p, dt, n_part);

		//Actualizamos las componentes de la aceleracion
		update_f(p, n_part);


		//Detectamos colision y detenemos la simulacion si existe
		if(col){
			if(col && col_detector(p, n_part, r_min)){
				printf("Tiempo alcanzado de simulacion antes de la colision: %f\n", i);
				break;
			}
		}

	}
	
	fclose(archivo);

	//Guardamos la energía final
	Ef = energia_actual(p, n_part);

	printf("Energia final del sistema: %lf\n", Ef);
	printf("Trabajo total realizado: %lf\n", Ef-Ei);

	//Ploteamos con gnuplot a traves de la terminal (q para salir)
	FILE *gnuplot = popen("gnuplot", "w");
	

	fprintf(gnuplot, "set term svg\n");
	fprintf(gnuplot, "set output '(%.2lf_%.2lf)(%.2lf_%.2lf)%.2lf.svg'\n", r_3[0], r_3[1], v_3[0], v_3[1], m_3);
	fprintf(gnuplot, "set size square\n");

	fprintf(gnuplot, "set title 'Recorridos'\n");

	//Grafica en 2D
	fprintf(gnuplot, "plot 'datos.txt' u 1:2 title 'r1' with lines,\ 'datos.txt' u 3:4 title 'r2' with lines,\ 'datos.txt' u 5:6 title 'r3' with lines\n");
	//Grafica en 3D
	//fprintf(gnuplot, "splot 'datos.txt' u 1:2:3 title 'r1' with lines,\ 'datos.txt' u 4:5:6 title 'r2' with lines,\ 'datos.txt' u 7:8:9 title 'r3' with lines\n");
	
	fflush(gnuplot);
	pclose(gnuplot);

	// Eliminar el archivo
	remove("datos.txt");

	printf("Archivo svg generado!\n");

	return 0;
}