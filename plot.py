"""Trace la densité locale dans le plan (x, z) et les benchmarks.

À lancer depuis la racine du projet, après ./bin/main :
    python3 plot.py
Les images sont écrites dans pres/images/ pour la présentation.
"""
import numpy as np
import matplotlib.pyplot as plt

plt.rcParams["font.size"] = 13

BLEU = "#2a78d6"
ORANGE = "#eb6834"

# ===== 1. Carte de densité dans le plan (x, z) =====
x = np.loadtxt("results/x.txt")
z = np.loadtxt("results/z.txt")
rho = np.loadtxt("results/density.txt")  # lignes = x, colonnes = z

fig, ax = plt.subplots(figsize=(8, 5))
im = ax.imshow(rho, origin="lower", extent=[z[0], z[-1], x[0], x[-1]], cmap="Blues")
ax.set_xlabel("z [fm]")
ax.set_ylabel("x [fm]")
ax.set_title("Densité locale dans le plan (x, z)")
fig.colorbar(im, ax=ax, label=r"$\rho$ [fm$^{-3}$]", shrink=0.8)
fig.savefig("pres/images/densite_xz.png", dpi=150, bbox_inches="tight")

# ===== 2. Benchmarks : naïf contre optimisé =====
bench = np.loadtxt("results/bench.txt")
points = bench[:, 0]
tNaif = bench[:, 1]
tOpti = bench[:, 2]
speedup = tNaif / tOpti

fig, (axT, axS) = plt.subplots(1, 2, figsize=(12, 4.5))

axT.plot(points, tNaif, "o-", color=BLEU, label="naïf")
axT.plot(points, tOpti, "s-", color=ORANGE, label="optimisé")
axT.set_xscale("log")
axT.set_yscale("log")
axT.set_xlabel("nombre de points de la grille")
axT.set_ylabel("temps [s]")
axT.set_title("Temps de calcul de la densité")
axT.legend()

etiquettes = [str(int(p)) for p in points]
axS.bar(etiquettes, speedup, color=BLEU)
for i in range(len(speedup)):
    axS.text(i, speedup[i], "×" + str(int(round(speedup[i]))), ha="center", va="bottom")
axS.set_xlabel("nombre de points de la grille")
axS.set_ylabel("accélération (naïf / optimisé)")
axS.set_title("Accélération")
axS.set_ylim(0, 1.15 * speedup.max())

fig.tight_layout()
fig.savefig("pres/images/benchmark.png", dpi=150, bbox_inches="tight")

print("Images écrites : pres/images/densite_xz.png et pres/images/benchmark.png")
