#ifndef BASIS_H
#define BASIS_H

#include <armadillo>


class Basis
{
public:

    /**
     *
     * @param r Vecteur des points r_perp où évaluer R
     * @param m Nombre quantique m
     * @param n Nombre quantique n
     * @return Vecteur contenant R(r(i), m, n) pour chaque point r(i)
     */
    arma::vec rPart(const arma::vec &r, int m, int n) const;

    /**
     *
     * @param z   Vecteur des points z où évaluer Z
     * @param n_z Nombre quantique n_z
     * @return Vecteur contenant Z(z(i), n_z) pour chaque point z(i)
     */
    arma::vec zPart(const arma::vec &z, int n_z) const;

};

#endif // BASIS_H