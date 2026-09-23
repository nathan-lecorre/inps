#ifndef BASIS_H
#define BASIS_H

#include <armadillo>
#include <stdlib.h>


class Basis
{

private:
    double br;
    double bz;
    
public:


    /**
     * @brief Constructeur de la classe Basis
     * @param br Paramètre de base r
     * @param bz Paramètre de base z
     * @param N Paramètre de troncature N
     * @param Q Paramètre de troncature Q
     */
    Basis(double _br, double _bz, int N, double Q);

    // Valeur max pour le nombre quantique m
    int mMax;

    // Vecteur qui contient la valeur max de n pour un m fixé
    arma::ivec nMax;

    //  Matrice qui contient la valeur max de n_z pour (n,m) fixé
    arma::imat n_zMax;


    /**
     *
     * @param r Vecteur des points r_perp où évaluer R
     * @param m Nombre quantique m
     * @param n Nombre quantique n
     * @return Vecteur contenant R(r(i), m, n) pour chaque point r(i)
     */
    arma::vec rPart(arma::vec &r, int m, int n);

    /**
     *
     * @param z   Vecteur des points z où évaluer Z
     * @param n_z Nombre quantique n_z
     * @return Vecteur contenant Z(z(i), n_z) pour chaque point z(i)
     */
    arma::vec zPart(arma::vec &z, int n_z);

private:
    /**
     * @brief Attention : factorielle croit très vite donc il nous faut un petit parametre. 
     * @param n  Entier dont on veut la factorielle
     * @return Factorielle de n
     */
    int factorielle(int n);

    /**
     * @return pi
     */
    double pi();

    /**
     * @param v  Vecteur dont on veut l'orthogonal
     * @return L'orthogonal à v
     */
    arma::vec orthogonal(arma::vec v);
};

#endif 