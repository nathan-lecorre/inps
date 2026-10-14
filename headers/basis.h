#ifndef BASIS_H
#define BASIS_H

#include <armadillo>
#include <stdlib.h>

/**
 *  \brief     Une classe pour implémenter la troncation de la base et les calculs associés à la densité.
    \details   Cette classe contient un constructeur nous donnant la base de travail, ainsi que des méthodes permettant de calculer la densité recherchée
                (avec les fonctions intermédiaires incluses).
 */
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

    /**
        Valeur max pour le nombre quantique m
    */
    int mMax;

    /**
        Vecteur qui contient la valeur max de n pour un m fixé
    */
    arma::ivec nMax;

    /**
        Matrice qui contient la valeur max de n_z pour (n,m) fixé
    */
    arma::imat n_zMax;


    /**
     * @brief Valeurs de R en des valeurs de R données
     * @param r Vecteur des points r où évaluer R
     * @param m Nombre quantique m
     * @param n Nombre quantique n
     * @return Vecteur contenant R(r(i), m, n) pour chaque point r(i)
     */
    arma::vec rPart(arma::vec r, int m, int n);

    /**
     * @brief Valeurs de Z en des valeurs de z données
     * @param z   Vecteur des points z où évaluer Z
     * @param n_z Nombre quantique n_z
     * @return Vecteur contenant Z(z(i), n_z) pour chaque point z(i)
     */
    arma::vec zPart(arma::vec z, int n_z);

    /**
     * @brief Valeur de rho en fonction des nombres quantiques
     * @param m Nombre quantique principal m
     * @param n Nombre quantique secondaire n
     * @param n_z Nombre quantique magnétique n_z
     * @param mp Nombre quantique principal m de la deuxième particule
     * @param np Nombre quantique secondaire n de la deuxième particule
     * @param n_zp Nombre quantique magnétique n_z de la deuxième particule
     * @return La valeur de rho conrrespondante aux particules.
     * @warning La matrice contenant les valeurs de rho est de taille 374*374. \n
                Par conséquent, il est fortement recommandé de ne pas avoir une base de taille supérieure à 374, sous peine d'erreur de segmentation.
     */
    double rho(int m, int n, int n_z, int mp, int np, int n_zp);

    /**
     * @brief Valeur de psi en fonction des coordonnées et des nombres quantiques
     * @param m Nombre quantique m
     * @param n Nombre quantique n
     * @param n_z Nombre quantique n_z
     * @param rVals Vecteur des points r
     * @param zVals Vecteur des points z
     * @return Matrice contenant les valeurs de psi (les lignes correspondent à r et les colonnes à z)
     */
    arma::mat basisFunc(int m, int n, int n_z, arma::vec zVals, arma::vec rVals);

    /**
     * @brief Valeur de la densité en fonction des coordonnées
     * @param rVals Vecteur des points r
     * @param zVals Vecteur des points z
     * @return Matrice contenant les valeurs de la densité (les lignes correspondent à r et les colonnes à z)
     */
    arma::mat density(arma::vec zVals, arma::vec rVals);

    /**
     * @brief Valeur de la densité calculée avec l'algorithme naïf du sujet (6 boucles imbriquées)
     * @details Lent : sert uniquement de référence pour vérifier et chronométrer density.
     * @param zVals Vecteur des points z
     * @param rVals Vecteur des points r
     * @return Matrice contenant les valeurs de la densité (les lignes correspondent à r et les colonnes à z)
     */
    arma::mat densityNaive(arma::vec zVals, arma::vec rVals);

private:
    int get_indice(int m, int n, int n_z);

    // Matrice de densité
    arma::mat rho_mat;
};


#endif