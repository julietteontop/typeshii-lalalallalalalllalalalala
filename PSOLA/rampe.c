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
//met la valeur de x en int16
int16_t saturer(double x){
    if (x > 32767.0) return 32767;
    if (x < 32768.0) return -32768;
    return (int16_t) lround(x);
}



/*fondu entre périodes proches: fondu hann 
s1 est A, s2 est B*/
sound_t** separe_sons_rampe(sound_t* s1, sound_t* s2, int L, int a, int b){
    int n1 = s1->n_samples ;
    int n2 = s2-> n_samples; 
    demi_L = lround(L/2);
    
    sound_t* debs1 = malloc(sizeof(sound_t));
    debs1-> n_samples = a- demi_L;
    debs1->samples = malloc((a- lround(L/2))* sizeof(int16_t));

    sound_t* fins1 = malloc(sizeof(sound_t));
    fins1-> n_samples = L;
    fins1->samples = malloc((L)* sizeof(int16_t));

    sound_t* debs2 = malloc(sizeof(sound_t));
    debs2-> n_samples = L;
    debs2->samples = malloc((L)* sizeof(int16_t));

    sound_t* fins2 = malloc(sizeof(sound_t));
    fins2-> n_samples = b + demi_L;
    fins2->samples = malloc((b + demi_L)* sizeof(int16_t));

    sound_t** res = malloc(sizeof(sound_t*)*4);
    res[0]=debs1;
    res[1]= fins1;
    res[2] = debs2;
    res[3] = fins2;
    //je suis vrm pas sure du tt des indices...
    for (int i = a-1 ; i >-1 ; i--){
        if (i< (debs1 -> n_samples)) {
            debs1->samples [i] = s1->samples[i];
        }
        else {
            fins1->samples [i -(debs1 -> n_samples)] = s1->samples[i];
        }
    }

    for (int i = 0 ; i < b ; i++){
        if (i< (nb_ech)) {
            debs2->samples [i] = s2->samples[i];
        }
        else {
            fins2->samples [i - nb_ech] = s2->samples[i];
        }
    }
    printf("separe son ok \n");
    return res;

}

/*transition simple pour la rampe
forme : og A, fondu de A pris en [a-L/2;a+L/2] et 
B pris en [b-L/2;b+L/2], og B*/
sound_t* trans_fondue(sound_t* s1, sound_t* s2, int L, int a, int b){
    sound_t** tab = separe_son_rampe (s1, s2, L, a, b);
    sound_t* fond = fenetre_hann(tab[1], tab[2], fe);
    track_t* tr = malloc(sizeof(track_t));
    
    tr->n_sounds = 3;
    tr->sounds = malloc(3*sizeof(sound_t*));
    tr->sounds[0] = tab[0];
    tr->sounds[1]=fond;
    tr->sounds[2]=tab[3];
    sound_t* res = reduce_track (tr);
    free_track_t(tr);
    free_sound_t(tab[1]);
    free_sound_t(tab[2]);
    free(tab);
    printf("fondu ok \n");
    return res ; 
}


/*cas où les périodes sont trop éloignées
prends en entrée : 
    -A, B les sons
    -TA, TB les périodes de fin et de début
    -a et b les indices de début et fin de la rampe
    
renvoie :
    -un son de forme :
    og A jusqu'à l'indice a, grain 1 ... grain n, og B depuis l'indice b,
    le grain j de periode Tj*/
sound_t* rampe (sound_t* A, sound_t* B, int TA, int TB, int a, int b){
    //calcule du nombre de grain 
    int N = lround (fabs (TB - TA)/(TA*0.025)); 
    double* T = calloc(N, sizeof(int));
    int* marques = calloc(N, sizeof(int));
    marques[0]= a;
    //calcule des périodes et des marques des périodes : 
    for (int i =0; i<N ; i++){
        T[i]= TA + (TB-TA)*i/N ;
        marques[i] = marques[i-1] + lround(T[i]);
    } 
    //longueur de la sortie ( A + rampe + B)
    int out = marques[N] + (B->n_samples - b);
    //on calcule les termes pour l'équation 7 :
    double* num = calloc(out, sizeof(int));
    double* den = calloc(out, sizeof(int));
    for (int i = 0; i < N; i++){
        //poids pour passer de A a B
        double alpha = N/i; 
        //période rendue entière 
        int h = lround(T[i]); 
        //on calcule le signal centré autour de marque[i]
        for (int k = 0; k < 2*h; k++){
            //poids local, pour passer d'un grain a l'autre 
            double w = hann(k, 2*h); 
            double x =(1 - alpha)* A->samples[a-h+k] 
                    + alpha*B->samples[b-h+k]; 
            num[marques[i] - h + k] += w*w*x;
            den[marques[i] - h + k] += w*w;
        }
    }
    sound_t* res = malloc(sizeof(sound_t));
    res->n_samples = out;
    res-> samples=malloc(out * sizeof(int16_t));
    //si c'est avant a on prend A, après b B, entre A et B
    //la rampes avec la formule
    for (int i = 0; i < out; i++){
        if (i<a){
            res->samples[i] = A->samples[i];
        }
        if (i > marques[N]){
            res->samples[i] = B->samples[i];
        }
        else {
            res->samples[i] = saturer(num[i]/den[i]);
        }
    }
    free(T); 
    free(marques); 
    free(num); 
    free(den);
    return res;
}

int main(){
    return 0;
}