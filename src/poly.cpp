#include "../headers/poly.h"

void Poly::calcHermite(int n, arma::vec vals)
{
    arma::vec h0(vals.n_elem);
    h0.ones();
    arma::vec h1 = 2*vals;

    resHermite = {h0, h1};

    for (int i = 2 ; i < n ; i++) {
        arma::vec hi = 2 * vals % resHermite[i-1] - 2 * (i - 1) * resHermite[i-2];
        resHermite.push_back(hi);
    }
}

void Poly::calcLaguerre(int m, int n, arma::vec vals)
{
    resLaguerre = {};
    
    arma::vec l0(vals.n_elem);
    l0.ones();

    for (int i = 0 ; i < m ; i++)
    {
        arma::vec l1m = 1 + i - vals;
        std::vector<arma::vec> li = {l0,l1m};

        for (int j = 2 ; j < n ; j++)
        {
            arma::vec lij = (2.0 + (i - 1.0 - vals) / j) % li[j-1] - (1 + (i - 1.0) / j) * li[j-2];
            li.push_back(lij);
        }

        resLaguerre.push_back(li);
    }
}

arma::vec Poly::hermite(int n) 
{
    return resHermite[n];
}

arma::vec Poly::laguerre(int m, int n) 
{
    return resLaguerre[m][n];
}