#ifndef POLY_H
#define POLY_H

#include <armadillo>

/**
 *  \brief     Une classe pour implémenter les polynômes d'Hermite et de Laguerre généralisés.
    \details   Cette classe contient deux méthodes pour chaque type de polynôme : une pour calculer les valeurs et les stocker, et une pour accéder aux valeurs. \n
                Pour ne pas avoir à appeler un trop grand nombre de fois la classe, les valeurs seront donnés sous forme de vecteur compatible avec les opérations d'algèbre linéaire (arma::vec), 
                et un appel de fonction permettra de calculer les valeurs des polynômes pour chacun de ces nombres.
 */
class Poly
{
    public:
        /**
        *  \brief     Calcule les polynômes d'Hermite calculés en un certain nombre de valeurs.
        *  \details   Les polynômes d'Hermite sont calculés avec la formule suivante : \n
                        H_0(x) = 1 \n
                        H_1(x) = 2*x \n
                        H_n(x) = 2*x*H_{n-1}(x) - 2*(n-1)*H_{n-2}(x) pour n > 1
        *  \param n   Indique le nombre de polynômes à calculer (de 0 à n-1).
        *  \param vals Indique les valeurs auxquelles les polynômes doivent être calculés.
        *  \warning   La fonction calculera toujours H_0 et H_1, même si n est inférieur à 1.
        */
        void calcHermite(int n, arma::vec vals);

        /**
        *  \brief     Calcule les polynômes de Laguerre généralisés calculés en un certain nombre de valeurs.
        *  \details   Les polynômes de Laguerre sont calculés avec la formule suivante : \n
                        L_m0(x) = 1 \n
                        L_m1(x) = 1 + m - x \n
                        L_mn(x) = (2 + (m - 1 - x)/n)*L_m{n-1}(x) - (1 + (m - 1)/n)*L_m{n-2}(x) pour n > 1
        *  \param m   Indique l'intervalle de l'indice m pour lequelle on va calculer les polynômes (de 0 à m-1).
        *  \param n   Indique l'intervalle de l'indice n pour lequelle on va calculer les polynômes (de 0 à n-1).
        *  \param vals Indique les valeurs auxquelles les polynômes doivent être calculés.
        *  \warning   La fonction calculera toujours L_m0 et L_m1, même si n est inférieur à 1 (sauf dans le cas m <= 0).
        */
        void calcLaguerre(int m, int n, arma::vec vals);

        /**
        *  \brief     Permet d'accéder aux valeurs calculés avec calcHermite.
        *  \param n   L'indice du polynôme de Hermite dont il faut renvoyer les valeurs.
        *  \return    Les valeurs du polynôme concerné.
        *  \warning   Pour pouvoir accéder au polynôme d'indice n, il l'avoir calculé avec calcHermite(n') avec n' > n.
        */
        arma::vec hermite(int n);

        /**
        *  \brief     Permet d'accéder aux valeurs calculés avec calcLaguerre.
        *  \param m   L'indice m du polynôme de Laguerre dont il faut renvoyer les valeurs.
        *  \param n   L'indice n du polynôme de Laguerre dont il faut renvoyer les valeurs.
        *  \return    Les valeurs du polynôme concerné.
        *  \warning   Pour pouvoir accéder au polynôme d'indice m n, il l'avoir calculé avec calcLaguerre(m',n') avec m' > m et n' > n.
        */
        arma::vec laguerre(int m, int n);

    private:
        std::vector<arma::vec> resHermite;
        std::vector<std::vector<arma::vec>> resLaguerre;      
};

#endif