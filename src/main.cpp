#include "../headers/poly.h"
#include "../headers/basis.h"

int main(int,char**)
{
    Basis basis(1.935801664793151,      2.829683956491218,     14,     1.3);

    arma::vec zVals = {-10.1, -8.4, -1.0, 0.0, 0.1, 4.3, 9.2, 13.7};
    arma::vec rVals = {3.1, 2.3, 1.0, 0.0, 0.1, 4.3, 9.2, 13.7};

    arma::wall_clock wclock;

    wclock.tic();

    arma::mat result = basis.density(zVals, rVals);

    double length = wclock.toc();

    result.print("Result");

    std::cout << "total time (optimized algorithm): " << length << " [s]" << std::endl;
}