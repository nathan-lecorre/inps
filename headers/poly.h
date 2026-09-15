#ifndef SOLVER_H
#define SOLVER_H

#include <armadillo>

class Poly
{
    public:
        void calcHermite(int n, arma::vec vals);
        void calcLaguerre(int m, int n, arma::vec vals);

        arma::vec hermite(int n);
        arma::vec laguerre(int m, int n);

    private:
        std::vector<arma::vec> resHermite;
        std::vector<std::vector<arma::vec>> resLaguerre;      
};

#endif