#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <assert.h>
#include <math.h>
#include "wav.h"
#include "sound.h"
#include "normalise.h"
#include "fondu.h"

//calcule les coeff, en forme de cloche 
int hann (int k , int l){
    return 0.5 * (1- cos(2*M_PI * (k + 0.5)/ l));
}

//permet de gérer les doubles entiers
int16_t saturer(double x){
    if (x > 32767.0) return 32767;
    if (x < 32768.0) return -32768;
    return (int16_t) lround(x);
}



/*fondu entre périodes proches: fondu*/


















/*cas où les périodes sont trop éloignées

prends en entrée : 
    -A, B les sons
    -TA, TB les périodes de fin et de début
    -a et b les indices de début et fin de la rampe
    
renvoie :
    -un son de forme :
    og A jusqu'à l'indice a, grain 1 ... grain n, og B depuis l'indice b,
    le grain j de periode Tj*/
sound_t* rampe (soud_t* A, sound_t* B, int TA, int TB, int a, int b){
    //calcule du nombre de grain 
    int N = lround (fabs (TB - TA)/(TA*0.025)); 
    double* T = calloc(N, sizeof(int));
    int* marques = calloc(N, sizeof(int));
    marques[0]= a
    //calcule des périodes et des marques des périodes : 
    for (int i =0, i<N ; i++){
        T[i]= TA + (TB-TA)*i/N ;
        marques[i] = marques[i-1] + lround(T[i]);
    } 
    //longueur de la sortie ( A + rampe + B)
    int out = marques[N] + (B->n_samples - b)
    //on calcule les termes pour l'équation 7 :
    double* num = calloc(out, sizeof(int));
    double* den = calloc(out, sizeof(int));
    for (int i = 0; i < N; i++){
        //poids pour passer de A a B
        double alpha = N/j; 
        //période rendue entière 
        int h = lround(T[j]); 
        //on calcule le signal centré autour de marque[i]
        for (int k = 0; k < 2*h; k++){
            //poids local, pour passer d'un grain a l'autre 
            double w = hann(k, 2*h); 
            double x =(1 - alpha)* A->samples[a-h+k] 
                    + alpha*B->samples[b-h+k]; 
            num[tw[i] - h + k] += w*w*x
            den[tw[i] - h + k] += w*w
        }
    }
    sound_t* res = malloc(sizeof(sound_t));
    res->n_samples = out;
    res-> samples(n_out * sizeof(int16_t));
    //si c'est avant a on prend A, après b B, entre A et B
    //la rampes avec la formule
    for (int i = 0; i < n; i++){
        if (i<a){
            res->samples[i] = A->samples[i]
        }
        if (i > marques[N]){
            res->samples[i] = B->samples[i]
        }
        else {
            res->samples[i] = saturer(num[i]/den[i]);
        }
    }
    free(T); free(marques); free(num); free(den);
    return res;
}