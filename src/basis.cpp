#include "../headers/basis.h"
#include <cmath>


Basis::Basis(double _br, double _bz, int N, double Q) : br(_br), bz(_bz){

    

    double nu_const = (N+2) * std::pow(Q, 2.0 /3.0) + 0.5;
    // std::floor est la fonction partie entière (on attend un entier, donc on l'utilise ici)
    mMax = std::floor((nu_const - 1) / Q); // v(i) >= 1 équivaut à i <= (nu_i -1)/Q
    nMax.set_size(mMax); // nMax est un vecteur de taille mMax

    // On remplit nMax 
    for (int i = 0; i < mMax; ++i) {
        nMax(i) = (mMax - i - 1) / 2 + 1;
        
    }

    int max_columns = nMax(0); // Le maximum est systématiquement le premier élément (car nMax décroit avec m)
    // On remplit n_zMax

    n_zMax.zeros(mMax, max_columns);
    for (int j = 0; j < mMax; ++j) {
        for (int k = 0; k < nMax(j); ++k) {
            double nu_val = nu_const - (j + 2 * k + 1) * Q;
            n_zMax(j, k) = std::floor(nu_val);
        }
    }
}

arma::vec Basis::rPart(arma::vec &r, int m, int n)
{

}

int Basis::factorielle(int n)
{
    int resultat = 1;
    for(int i=1; i<=n; i++)
    {
        resultat = resultat * i;
    }
    return resultat;
}

double Basis::pi()
{
    return std::acos(-1.0);
}

arma::vec orthogonal(arma::vec v)
{
    
}
