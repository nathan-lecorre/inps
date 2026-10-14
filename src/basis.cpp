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
    rho_mat.load("rho.arma", arma::arma_ascii);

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

int Basis::get_indice(int m, int n, int n_z)
{
    int res = 0;
    while (m >= 0)
    {
        res += n_z;

        if (n == 0)
        {
            m -= 1;
            n = (m >= 0) ? nMax(m) : 0;
        }

        n -= 1;
        n_z = (m >= 0) ? n_zMax(m,n) : 0;
    }

    return res;
}

double Basis::rho(int m, int n, int n_z, int mp, int np, int n_zp)
{
    int a = get_indice(m, n, n_z);
    int b = get_indice(mp, np, n_zp);

    return rho_mat(a,b);
}

arma::mat Basis::basisFunc(int m, int n, int n_z, arma::vec zVals, arma::vec rVals)
{
    arma::vec rRes = rPart(rVals, m, n);
    arma::vec zRes = zPart(zVals,n_z);
    return rRes * zRes.t();
}

arma::mat Basis::density(arma::vec zVals, arma::vec rVals)
{
    int nbR = rVals.n_elem;
    int nbZ = zVals.n_elem;
    int indMax = get_indice(mMax - 1, nMax(0) - 1, n_zMax(0,0) - 1) + 1;

    arma::mat result = arma::zeros(nbR, nbZ); // number of points on r- and z- axes

    arma::ivec initB(mMax);
    arma::ivec initBend(mMax);
    for (int m = 0 ; m < mMax ; m++)
    {
        initB(m) = get_indice(m, 0, 0);
        initBend(m) = arma::sum(n_zMax.row(m));
    }

    initBend += initB;

    arma::cube basisFuncResult(nbR, nbZ, indMax);

    int indA = 0;
    for (int m = 0; m < mMax; m++)
    {
        for (int n = 0; n < nMax(m); n++)
        {
            for (int n_z = 0; n_z < n_zMax(m, n); n_z++)
            {
                basisFuncResult.slice(indA) = basisFunc(m, n, n_z, zVals, rVals);
                indA++;
            }
        }
    }

    indA = 0;
    for (int m = 0; m < mMax; m++)
    {
        int beginB = initB(m);
        int endB = initBend(m);
        arma::vec rho_vec(endB - beginB);

        for (int n = 0; n < nMax(m); n++)
        {
            for (int n_z = 0; n_z < n_zMax(m, n); n_z++)
            {
                for (int i = 0 ; i < endB - beginB ; i++)
                {
                    rho_vec(i) = rho_mat(indA, beginB + i);
                }
                
                const arma::mat& funcA = basisFuncResult.slice(indA);

                for (int indB = beginB ; indB < endB ; indB++)
                {
                    const arma::mat& funcB = basisFuncResult.slice(indB);
                    result += funcA % funcB * rho_vec(indB - beginB); // mat += mat % mat * double
                }
                indA++;
            }
        }
    }

    return result;
}



arma::mat Basis::densityNaive(arma::vec zVals, arma::vec rVals)
{
    arma::mat result = arma::zeros(rVals.n_elem, zVals.n_elem);

    for (int m = 0; m < mMax; m++)
    {
        for (int n = 0; n < nMax(m); n++)
        {
            for (int n_z = 0; n_z < n_zMax(m, n); n_z++)
            {
                for (int mp = 0; mp < mMax; mp++)
                {
                    for (int np = 0; np < nMax(mp); np++)
                    {
                        for (int n_zp = 0; n_zp < n_zMax(mp, np); n_zp++)
                        {
                            arma::mat funcA = basisFunc( m,  n,  n_z, zVals, rVals);
                            arma::mat funcB = basisFunc(mp, np, n_zp, zVals, rVals);
                            result += funcA % funcB * rho(m, n, n_z, mp, np, n_zp);
                        }
                    }
                }
            }
        }
    }

    return result;
}