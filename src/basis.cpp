#include "../headers/basis.h"
#include "../headers/poly.h"
#include <math.h>
#include <cmath>

double factorielle(int n)
{
    double resultat = 1.0;
    for(int i=1; i<=n; i++)
    {
        resultat = resultat * i;
    }
    return resultat;
}

Basis::Basis(double _br, double _bz, int N, double Q) : br(_br), bz(_bz) 
{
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

arma::vec Basis::rPart(arma::vec r, int m, int n)
{

    Poly poly;
    poly.calcLaguerre(m + 1,n + 1, arma::pow(r / br, 2.0));

    double f1 = M_2_SQRTPI / (2 * br);
    double f2 = std::sqrt(factorielle(n) / factorielle(n + std::abs(m)));
    arma::vec f3 = arma::exp(- (r % r) / (2 * br * br));
    arma::vec f4 = arma::pow(r / br, std::abs(m));
    arma::vec f5 = poly.laguerre(m, n);

    return f1 * f2 * (f3 % f4 % f5);
}

arma::vec Basis::zPart(arma::vec z, int n_z)
{
    Poly poly;
    poly.calcHermite(n_z+1, z/bz);
    const double sqrt_pi = std::sqrt(M_PI);

    double f1 = 1 / std::sqrt(bz);
    double f2 = 1 / std::sqrt(std::pow(2,n_z) * sqrt_pi * factorielle(n_z));
    arma::vec f3 = arma::exp(- (z % z) / (2 * bz * bz));
    arma::vec f4 = poly.hermite(n_z);

    return f1 * f2 * (f3 % f4);
}
