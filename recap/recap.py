import sys
import os
import pandas as pd
import matplotlib.pyplot as plt
import numpy as np

# ── 1. Chargement des fichiers ───────────────────────────────────────────────
csv_base = "recap/benchmark.csv"
csv_tas = "recap/benchmark_tas.csv"

for path in [csv_base, csv_tas]:
    if not os.path.isfile(path):
        print(f"Erreur : fichier introuvable → {path}")
        sys.exit(1)

df_base = pd.read_csv(csv_base)
df_tas = pd.read_csv(csv_tas)

# Fusionner les deux DataFrames
df = pd.concat([df_base, df_tas], ignore_index=True)

required_cols = {"algo", "temps_clocks", "depart", "arriver", "visite"}
if not required_cols.issubset(df.columns):
    missing = required_cols - set(df.columns)
    print(f"Erreur : colonnes manquantes dans les CSV → {missing}")
    sys.exit(1)

output_dir = os.path.dirname(os.path.abspath(csv_base)) or "."
base_name  = "comparatif_global"
print(f"✔ Fichiers chargés et fusionnés : {len(df)} lignes au total.")

# ── 2. Nettoyage et classification des algorithmes ───────────────────────────
# Mapping pour déduire la famille de base
name_map = {
    "Djikstra": "Djikstra",
    "CSR Djikstra": "Djikstra",
    "A star": "A star",
    "A star CSR": "A star",
    "A star alternative": "A star alternative",
    "A star alternative CSR": "A star alternative",
    "Tas Djikstra": "Djikstra",
    "Tas Djikstra CSR": "Djikstra",
    "Tas A star": "A star",
    "Tas A star CSR": "A star",
    "Tas A star alternative": "A star alternative",
    "Tas A star alternative CSR": "A star alternative",
    "Tas CH": "CH",
    "Tas CH CSR": "CH"
}

df["famille"] = df["algo"].map(name_map).fillna("Autre")
df["csr"] = df["algo"].str.contains("CSR", case=False)
df["tas"] = df["algo"].str.contains("Tas", case=False)

# Définir la variante pour les groupements
conditions = [
    (df["tas"] == True) & (df["csr"] == True),
    (df["tas"] == True) & (df["csr"] == False),
    (df["tas"] == False) & (df["csr"] == True),
    (df["tas"] == False) & (df["csr"] == False)
]
choix = ["Tas + CSR", "Tas", "CSR", "Classique"]
df["variante"] = np.select(conditions, choix, default="Autre")

# ── 3. Palette & style ───────────────────────────────────────────────────────
BG      = "#0d1117"
PANEL   = "#161b22"
GRID    = "#21262d"
TEXT    = "#e6edf3"
SUBTEXT = "#8b949e"

# Couleurs pour le barplot global
ALGO_COLORS = {
    "Djikstra": "#1f6feb", "CSR Djikstra": "#58a6ff", 
    "Tas Djikstra": "#005cc5", "Tas Djikstra CSR": "#79c0ff",
    "A star": "#2ea043", "A star CSR": "#56d364", 
    "Tas A star": "#238636", "Tas A star CSR": "#7ee787",
    "A star alternative": "#da3633", "A star alternative CSR": "#f85149", 
    "Tas A star alternative": "#b62324", "Tas A star alternative CSR": "#ff7b72",
    "Tas CH": "#a371f7", "Tas CH CSR": "#d2a8ff"
}

# Couleurs par variante pour les comparaisons groupées
VAR_COLORS = {
    "Classique": "#58a6ff",  # Bleu clair
    "CSR":       "#f78166",  # Orange
    "Tas":       "#3fb950",  # Vert
    "Tas + CSR": "#bc8cff"   # Violet
}

def style_ax(ax, title="", xlabel="", ylabel=""):
    ax.set_facecolor(PANEL)
    ax.spines[:].set_color(GRID)
    ax.tick_params(colors=SUBTEXT, labelsize=9)
    ax.xaxis.label.set_color(SUBTEXT)
    ax.yaxis.label.set_color(SUBTEXT)
    ax.set_xlabel(xlabel, fontsize=10)
    ax.set_ylabel(ylabel, fontsize=10)
    if title:
        ax.set_title(title, color=TEXT, fontsize=12, fontweight="bold", pad=10)
    ax.yaxis.grid(True, color=GRID, linewidth=0.8)
    ax.set_axisbelow(True)

# ═══════════════════════════════════════════════════════════════════════════════
# Figure 1 — Temps & nœuds par algorithme (toutes paires confondues)
# ═══════════════════════════════════════════════════════════════════════════════
algos   = list(df["algo"].unique())
x       = np.arange(len(algos))
colors  = [ALGO_COLORS.get(a, "#888888") for a in algos]

fig1, axes1 = plt.subplots(1, 2, figsize=(18, 7))
fig1.patch.set_facecolor(BG)
fig1.suptitle("Comparaison globale des algorithmes", color=TEXT, fontsize=16, fontweight="bold", y=1.02)

# ── Temps moyen
ax = axes1[0]
means_t = [df[df["algo"] == a]["temps_clocks"].mean() for a in algos]
bars = ax.bar(x, means_t, color=colors, width=0.6, zorder=3, edgecolor=BG, linewidth=0.5)
for bar, val in zip(bars, means_t):
    ax.text(bar.get_x() + bar.get_width()/2, bar.get_height() + (max(means_t)*0.02),
            f"{int(val):,}", ha="center", va="bottom", color=TEXT, fontsize=8, rotation=45)
ax.set_xticks(x)
ax.set_xticklabels(algos, rotation=45, ha="right", color=SUBTEXT, fontsize=9)
style_ax(ax, "Temps moyen (clocks)", ylabel="Clocks")

# ── Nœuds visités moyens
ax = axes1[1]
means_v = [df[df["algo"] == a]["visite"].mean() for a in algos]
bars = ax.bar(x, means_v, color=colors, width=0.6, zorder=3, edgecolor=BG, linewidth=0.5)
for bar, val in zip(bars, means_v):
    ax.text(bar.get_x() + bar.get_width()/2, bar.get_height() + (max(means_v)*0.02),
            f"{val:.0f}", ha="center", va="bottom", color=TEXT, fontsize=8)
ax.set_xticks(x)
ax.set_xticklabels(algos, rotation=45, ha="right", color=SUBTEXT, fontsize=9)
style_ax(ax, "Nœuds visités moyens", ylabel="Nœuds")

plt.tight_layout()
out1 = os.path.join(output_dir, f"{base_name}_fig1_comparaison_algos.png")
plt.savefig(out1, dpi=150, bbox_inches="tight", facecolor=BG)
plt.close()

# ═══════════════════════════════════════════════════════════════════════════════
# Figure 2 — Moyenne par algo (tableau + scatter)
# ═══════════════════════════════════════════════════════════════════════════════
summary = df.groupby("algo")[["temps_clocks", "visite"]].mean().round(1).sort_values("temps_clocks")
summary.columns = ["Temps moy. (clocks)", "Nœuds visités moy."]

fig2, axes2 = plt.subplots(1, 2, figsize=(18, 7), gridspec_kw={"width_ratios": [1.2, 1]})
fig2.patch.set_facecolor(BG)
fig2.suptitle("Moyennes par algorithme (Trié par temps croissant)", color=TEXT, fontsize=15, fontweight="bold", y=1.01)

# ── Table
ax_t = axes2[0]
ax_t.set_facecolor(PANEL)
ax_t.axis("off")
rows  = [[a, f"{row['Temps moy. (clocks)']:,.0f}", f"{row['Nœuds visités moy.']:.0f}"] for a, row in summary.iterrows()]
cols  = ["Algorithme", "Temps moy.", "Nœuds moy."]
table = ax_t.table(cellText=rows, colLabels=cols, loc="center", cellLoc="center")
table.auto_set_font_size(False)
table.set_fontsize(9)
table.scale(1, 1.4)
for (r, c), cell in table.get_celld().items():
    if r == 0:
        cell.set_facecolor("#1f6feb")
        cell.set_text_props(color=TEXT, fontweight="bold")
    else:
        algo_name = rows[r-1][0]
        cell.set_facecolor(PANEL)
        cell.set_text_props(color=ALGO_COLORS.get(algo_name, TEXT) if c == 0 else TEXT)
    cell.set_edgecolor(GRID)

# ── Scatter
ax_s = axes2[1]
ax_s.set_facecolor(PANEL)
for algo, row in summary.iterrows():
    c = ALGO_COLORS.get(algo, "#ffffff")
    ax_s.scatter(row["Nœuds visités moy."], row["Temps moy. (clocks)"],
                 color=c, s=120, zorder=5, edgecolors=BG, linewidth=0.8)
    ax_s.annotate(algo, (row["Nœuds visités moy."], row["Temps moy. (clocks)"]),
                  textcoords="offset points", xytext=(6, 4), color=c, fontsize=8)
style_ax(ax_s, "Temps vs Nœuds visités (moyennes)", xlabel="Nœuds visités moy.", ylabel="Temps moy. (clocks)")

plt.tight_layout()
out2 = os.path.join(output_dir, f"{base_name}_fig2_moyennes.png")
plt.savefig(out2, dpi=150, bbox_inches="tight", facecolor=BG)
plt.close()

# ═══════════════════════════════════════════════════════════════════════════════
# Figure 3 — Comparaison des Variantes (Classique vs CSR vs Tas vs Tas+CSR)
# ═══════════════════════════════════════════════════════════════════════════════
agg = df.groupby(["famille", "variante"])[["temps_clocks", "visite"]].mean().reset_index()
familles = [f for f in df["famille"].unique() if f != "Autre"]
variantes = ["Classique", "CSR", "Tas", "Tas + CSR"]

fig3, axes3 = plt.subplots(1, 2, figsize=(18, 6))
fig3.patch.set_facecolor(BG)
fig3.suptitle("Impact des optimisations (CSR & Tas) par Famille", color=TEXT, fontsize=15, fontweight="bold", y=1.01)

xi = np.arange(len(familles))
width = 0.2

for idx, (metric, label, ylabel) in enumerate([
        ("temps_clocks", "Temps moyen (clocks)", "Clocks"),
        ("visite",       "Nœuds visités moyens", "Nœuds"),
]):
    ax = axes3[idx]
    
    for i, var in enumerate(variantes):
        vals = []
        for f in familles:
            sub = agg[(agg["famille"] == f) & (agg["variante"] == var)]
            vals.append(sub[metric].values[0] if not sub.empty else 0)
        
        # Ne pas dessiner les barres à 0 (ex: CH classique n'existe peut-être pas)
        x_pos = xi + (i - 1.5) * width
        ax.bar(x_pos, vals, width, color=VAR_COLORS[var], label=var, zorder=3, edgecolor=BG, linewidth=0.5)

    ax.set_xticks(xi)
    ax.set_xticklabels(familles, color=SUBTEXT, fontsize=10)
    ax.legend(facecolor=PANEL, edgecolor=GRID, labelcolor=TEXT, fontsize=9)
    style_ax(ax, label, ylabel=ylabel)

plt.tight_layout()
out3 = os.path.join(output_dir, f"{base_name}_fig3_comparaison_variantes.png")
plt.savefig(out3, dpi=150, bbox_inches="tight", facecolor=BG)
plt.close()

# ═══════════════════════════════════════════════════════════════════════════════
# Figure 4 — Gain détaillé par paire (Temps uniquement)
# ═══════════════════════════════════════════════════════════════════════════════
pairs = df[["depart", "arriver"]].drop_duplicates().values.tolist()
pair_labels = [f"Paire {i+1}" for i in range(len(pairs))]

# Ne prendre que les 3 familles principales pour éviter un graph surchargé
familles_principales = ["Djikstra", "A star", "A star alternative"]

fig4, axes4 = plt.subplots(1, 3, figsize=(20, 6), sharey=False)
fig4.patch.set_facecolor(BG)
fig4.suptitle("Comparaison détaillée par paire de nœuds (Temps en clocks)", color=TEXT, fontsize=15, fontweight="bold", y=1.02)

xi_pairs = np.arange(len(pairs))
width_p = 0.2

for col_idx, fam in enumerate(familles_principales):
    ax = axes4[col_idx]
    
    for i, var in enumerate(variantes):
        vals = []
        for dep, arr in pairs:
            sub = df[(df["famille"] == fam) & (df["variante"] == var) & (df["depart"] == dep) & (df["arriver"] == arr)]
            vals.append(sub["temps_clocks"].values[0] if not sub.empty else 0)
            
        x_pos = xi_pairs + (i - 1.5) * width_p
        ax.bar(x_pos, vals, width_p, color=VAR_COLORS[var], label=var, zorder=3, edgecolor=BG, linewidth=0.5)
        
    ax.set_xticks(xi_pairs)
    ax.set_xticklabels(pair_labels, rotation=30, ha="right", color=SUBTEXT, fontsize=8)
    if col_idx == 0:
        ax.legend(facecolor=PANEL, edgecolor=GRID, labelcolor=TEXT, fontsize=8)
    style_ax(ax, fam, ylabel="Clocks" if col_idx == 0 else "")

plt.tight_layout()
out4 = os.path.join(output_dir, f"{base_name}_fig4_gain_par_paire.png")
plt.savefig(out4, dpi=150, bbox_inches="tight", facecolor=BG)
plt.close()

print(f"✔ Terminé — 4 figures sauvegardées dans : {output_dir}")