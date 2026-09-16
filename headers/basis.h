#ifndef BASIS_H
#define BASIS_H

#include <armadillo>

class Basis
{
    public:
        arma::vec rPart(arma::vec r, int m, int n);
        arma::vec zPart(arma::vec z, int n);

        

    private:
        std::vector<arma::vec> resHermite;
        std::vector<std::vector<arma::vec>> resLaguerre;      
};

#endif