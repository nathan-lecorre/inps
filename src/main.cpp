#include "../headers/poly.h"
#include "../headers/basis.h"



/**
 * @brief Créer une grille de points régulièrement espacés 
 * @param debut Premier point
 * @param fin Dernier point incluz
 * @param nb Nombre de points (au moins 2)
 * @return Vecteur des nb points entre debut et fin
 */
arma::vec grille(double debut, double fin, int nb)
{
    arma::vec vals(nb);
    for (int i = 0; i < nb; i++)
    {
        vals(i) = debut + (fin - debut) * i / (nb - 1);
    }
    return vals;
}

int main(int, char**)
{
    Basis basis(1.935801664793151, 2.829683956491218, 14, 1.3);
    arma::wall_clock wclock;

    // Densité dans le plan (x, z), pour le tracé 
    // On passe x à la place de r : la densité ne dépend que de r**2, donc rho(-x, z) = rho(x, z)
    arma::vec xVals = grille(-10.0, 10.0, 101);
    arma::vec zVals = grille(-15.0, 15.0, 151);

    wclock.tic();
    arma::mat density = basis.density(zVals, xVals);
    double duree = wclock.toc();
    std::cout << "Densité calculée sur " << density.n_rows << " x " << density.n_cols << " points en " << duree << " s" << std::endl;

    bool ok = density.save("results/density.txt", arma::raw_ascii) && xVals.save("results/x.txt", arma::raw_ascii) && zVals.save("results/z.txt", arma::raw_ascii);
    if (!ok)
    {
        std::cout << "Erreur : impossible d'écrire dans results/ (lancer depuis la racine du projet)" << std::endl;
        return 1;
    }

    // Benchmarks : algorithme naïf vs optimisé
    std::cout << "Benchmarks : " << std::endl;

    arma::ivec tailles = {11, 21, 41, 81, 121}; // nombre de points sur chaque axe
    int nbTailles = tailles.n_elem;
    arma::mat bench(nbTailles, 3);            // colonnes : nombre de points, temps naïf, temps optimisé

    for (int k = 0; k < nbTailles; k++)
    {
        int nb = tailles(k);
        arma::vec vals = grille(-10.0, 10.0, nb);

        wclock.tic();
        arma::mat naif = basis.densityNaive(vals, vals);
        double tNaif = wclock.toc();

        // L'optimisé ne dure que quelques millisecondes donc on le lance 5 fois et on garde le temps moyen pour éviter les erreurs de mesure à cause d'un autre processus
        int nbRep = 5;
        arma::mat opti;
        wclock.tic();
        for (int rep = 0; rep < nbRep; rep++)
        {
            opti = basis.density(vals, vals);
        }
        double tOpti = wclock.toc() / nbRep;

        bench(k, 0) = nb * nb;
        bench(k, 1) = tNaif;
        bench(k, 2) = tOpti;

        std::cout << nb << " x " << nb << " points : naïf " << tNaif << " s, optimisé " << tOpti
                  << " s, speed-up " << tNaif / tOpti
                  << ", écart " << arma::norm(naif - opti) << std::endl;
    }

    bench.save("results/bench.txt", arma::raw_ascii);
    std::cout << "Résultats écrits dans results/" << std::endl;

    return 0;
}
