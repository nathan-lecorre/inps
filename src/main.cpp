#include "../headers/poly.h"
#include "../headers/basis.h"

int main(int,char**)
{
    Basis basis(1.935801664793151,      2.829683956491218,     14,     1.3);

    // Mettre ici les valeurs qui seront intéressantes pour le plot
    arma::vec zVals = {-7, -6, -5, -4, -3, -2, -1, 0, 1, 2, 3, 4, 5, 6, 7};
    arma::vec rVals = {-7, -6, -5, -4, -3, -2, -1, 0, 1, 2, 3, 4, 5, 6, 7};

    arma::mat result = basis.density(zVals, rVals);

    result.print("Result");
}