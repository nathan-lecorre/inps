#include "../headers/basis.h"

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