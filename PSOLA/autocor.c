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



//calcule la valeur moyenne d'un son sur l'intervalle [k;j]
//fais la moyenne des amplitudes 
int val_moyenne(sound_t* s, int k, int j){ 
    assert (j < s->n_samples);
    long int m = 0;
    for (int i = k ; i < j ; i++){
        m+= s->samples [i];
    }
    return (int)(m / (k - j));
}


/*calcule un coeff de s dans un intervalle  [k,j] suivant la formule
c = Somme pour i de k à j de (s[i] - m)(s[j-i] -m )
avec m la valeur moyenne du signal*/
long int autocorr(sound_t* s, int k, int j){
    assert (j < s->n_samples);
    int m = val_moyenne(s, k, j);
    long int c = 0;
    for (int i = k ; i < j ; i++){
        c+= (s->samples[i] - m)*(s->samples[j - i] - m);
    }
    return c;
} 

/*fonction d'autocorrelation de s : 
on va renvoyer l'indice i pour lequel le coeff d'autocorrelation est maximum, 
sur l'intervalle [a,b]
on se place un peu loin du début car le signal est proche de lui même quand
il est peu décalé.
la fenêtre de calcul est de l'ordre de quelques periodes à 300hz ,
donc environ 800 echantillons*/
int estimate_per(sound_t* s , int a){
    //on se plce sur un intervalle suffisant
    assert( (s->n_samples-a) > 1800);
    int taille_fenetre = 800;
    long int R_0 = autocorr(s , a , a + taille_fenetre);
    long int best_c = 0;
    int best_i = a + 100; 
    for (int i = 100; i < 990; i++){
        //on divise par R_0 pour normaliser et être moins sensibles aux variations de volume
        if ((autocorr( s, a + i, a + i + taille_fenetre))/R_0 > best_c){
            best_c = (autocorr( s, a + i, a + i + taille_fenetre))/R_0 ;
            best_i = i;
        }
    }
    printf("best_i : %d \n", best_i);
    return best_i*44100; //a voir..

} 




int main(){
    sound_t* s = wav_to_sound("E_.wav");
    printf (" taille de E : %d \n" ,s->n_samples);
    printf (" première période estimée : %d \n", estimate_per (s, 0 ));
    printf (" deux période estimée : %d \n", estimate_per (s, 2000 ));
    printf (" trois période estimée : %d \n", estimate_per (s, 4000));
    printf (" quatre période estimée : %d \n", estimate_per (s, 6000 ));
    printf (" cinq période estimée : %d \n", estimate_per (s, 8000 ));
    return 0;
}