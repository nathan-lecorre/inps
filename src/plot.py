#!/usr/bin/env python3
"""
Trace la densité locale nucléaire rho(x, z) à partir des fichiers
écrits par le programme C++ (Armadillo) :

    densite.csv : matrice rho(r, z), une ligne par valeur de r, une colonne par valeur de z
    r.csv       : valeurs de r (r >= 0), en fm
    z.csv       : valeurs de z, en fm

Utilisation :
    python3 plot.py  
"""

import argparse
import os
import sys

import numpy as np
import matplotlib.pyplot as plt


def load_arma(path, ndim):
    """Charge un fichier sauvegardé par Armadillo (csv_ascii ou raw_ascii)."""
    if not os.path.isfile(path):
        sys.exit(f"Erreur : fichier introuvable : {path}")
    with open(path) as f:
        delimiter = "," if "," in f.read() else None
    data = np.loadtxt(path, delimiter=delimiter)
    return np.atleast_2d(data) if ndim == 2 else np.ravel(data)


def main():
    parser = argparse.ArgumentParser(description="Plot de la densité locale nucléaire dans le plan (x, z)")
    parser.add_argument("--dir", default=".", help="dossier contenant densite.csv, r.csv et z.csv")
    parser.add_argument("-o", "--output", default="density.png", help="image de sortie")
    parser.add_argument("--cmap", default="inferno", help="palette de couleurs matplotlib")
    parser.add_argument("--no-show", action="store_true", help="ne pas ouvrir de fenêtre")
    args = parser.parse_args()

    rho = load_arma(os.path.join(args.dir, "densite.csv"), ndim=2)
    r = load_arma(os.path.join(args.dir, "r.csv"), ndim=1)
    z = load_arma(os.path.join(args.dir, "z.csv"), ndim=1)

    # Vérification des dimensions : rho doit être (nbR, nbZ)
    if rho.shape == (len(z), len(r)) and len(r) != len(z):
        print("Attention : densite.csv est en (nbZ, nbR), transposition automatique.")
        rho = rho.T
    if rho.shape != (len(r), len(z)):
        sys.exit(f"Erreur : densite.csv a la forme {rho.shape}, attendu ({len(r)}, {len(z)}) = (nbR, nbZ)")

    # Symétrie cylindrique : rho(x, z) = rho(|x|, z)
    # On construit x de -rmax à +rmax par miroir de r (sans dupliquer r = 0).
    if np.isclose(r[0], 0.0):
        x = np.concatenate((-r[:0:-1], r))
        rho_xz = np.vstack((rho[:0:-1, :], rho))
    else:
        x = np.concatenate((-r[::-1], r))
        rho_xz = np.vstack((rho[::-1, :], rho))

    # Quelques infos utiles pour vérifier le résultat
    print(f"Grille : {len(r)} points en r, {len(z)} points en z")
    print(f"rho min = {rho.min():.4e}, rho max = {rho.max():.4e}")
    if rho.min() < -1e-10:
        print("Attention : valeurs négatives détectées, le calcul de la densité est peut-être faux.")

    # Tracé
    fig, ax = plt.subplots(figsize=(9, 4.5))
    mesh = ax.pcolormesh(z, x, rho_xz, shading="auto", cmap=args.cmap)
    fig.colorbar(mesh, ax=ax, label=r"$\rho$ (fm$^{-3}$)")
    ax.set_xlabel(r"$z$ (fm)")
    ax.set_ylabel(r"$x$ (fm)")
    ax.set_title("Densité locale nucléaire dans le plan $(x, z)$")
    ax.set_aspect("equal")

    fig.savefig(args.output, dpi=150, bbox_inches="tight")
    print(f"Image sauvegardée : {args.output}")

    if not args.no_show:
        plt.show()


if __name__ == "__main__":
    main()