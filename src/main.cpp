#include "../headers/poly.h"

int main(int,char**)
{
    



    /* Pour le PLOT : ecrit les valeurs de resultat dans density.csv, r.csv et z.csv puis le script Python plot.py avec Mathplotlib fait le plot */

    resultat.save("densite.csv", arma::csv_ascii);   // matrice nbR x nbZ
    rVals.save("r.csv", arma::csv_ascii);          // valeurs de r (r >= 0)
    zVals.save("z.csv", arma::csv_ascii);          // valeurs de z


}