import sys
import os
import pandas as pd
import matplotlib.pyplot as plt
import numpy as np

csv_path = "./benchmark.csv"
if not os.path.isfile(csv_path):
    print(f"Erreur : fichier introuvable → {csv_path}")
    sys.exit(1)

df = pd.read_csv(csv_path)
required_cols = {"algo", "temps_clocks", "depart", "arriver", "visite"}
if not required_cols.issubset(df.columns):
    missing = required_cols - set(df.columns)
    print(f"Erreur : colonnes manquantes dans le CSV → {missing}")
    sys.exit(1)

# Dossier de sortie = même dossier que le CSV d'entrée
output_dir = os.path.dirname(os.path.abspath(csv_path))
base_name  = os.path.splitext(os.path.basename(csv_path))[0]
print(f"✔ Fichier chargé : {csv_path} ({len(df)} lignes)")

# ── Palette & style ──────────────────────────────────────────────────────────
BG      = "#0d1117"
PANEL   = "#161b22"
GRID    = "#21262d"
TEXT    = "#e6edf3"
SUBTEXT = "#8b949e"

ALGO_COLORS = {
    "Djikstra":            "#58a6ff",
    "A star":              "#3fb950",
    "A star alternative":  "#f78166",
    "CH":                  "#d2a8ff",
    "CSR Djikstra":        "#79c0ff",
    "A star CSR":          "#56d364",
    "A star alternative CSR": "#ffa657",
    "CH CSR":              "#d2a8ff",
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
print(ALGO_COLORS.keys())
colors  = [ALGO_COLORS[a] for a in algos]

fig1, axes1 = plt.subplots(1, 2, figsize=(16, 6))
fig1.patch.set_facecolor(BG)
fig1.suptitle("Comparaison des algorithmes — toutes paires", color=TEXT,
              fontsize=15, fontweight="bold", y=1.01)

# ── Temps moyen ────────────────────────────────────────────────────────────────
ax = axes1[0]
means_t = [df[df["algo"] == a]["temps_clocks"].mean() for a in algos]
bars = ax.bar(x, means_t, color=colors, width=0.6, zorder=3, edgecolor=BG, linewidth=0.5)
for bar, val in zip(bars, means_t):
    ax.text(bar.get_x() + bar.get_width()/2, bar.get_height() + 200,
            f"{int(val):,}", ha="center", va="bottom", color=TEXT, fontsize=8)
ax.set_xticks(x)
ax.set_xticklabels(algos, rotation=30, ha="right", color=SUBTEXT, fontsize=9)
style_ax(ax, "Temps moyen (clocks)", ylabel="Clocks")

# ── Nœuds visités moyens ───────────────────────────────────────────────────────
ax = axes1[1]
means_v = [df[df["algo"] == a]["visite"].mean() for a in algos]
bars = ax.bar(x, means_v, color=colors, width=0.6, zorder=3, edgecolor=BG, linewidth=0.5)
for bar, val in zip(bars, means_v):
    ax.text(bar.get_x() + bar.get_width()/2, bar.get_height() + 5,
            f"{val:.0f}", ha="center", va="bottom", color=TEXT, fontsize=8)
ax.set_xticks(x)
ax.set_xticklabels(algos, rotation=30, ha="right", color=SUBTEXT, fontsize=9)
style_ax(ax, "Nœuds visités moyens", ylabel="Nœuds")

plt.tight_layout()
out1 = os.path.join(output_dir, f"{base_name}_fig1_comparaison_algos.png")
plt.savefig(out1, dpi=150, bbox_inches="tight", facecolor=BG)
plt.close()
print(f"✔ fig1 → {out1}")


# ═══════════════════════════════════════════════════════════════════════════════
# Figure 2 — Moyenne par algo (tableau + scatter)
# ═══════════════════════════════════════════════════════════════════════════════
summary = df.groupby("algo")[["temps_clocks", "visite"]].mean().round(1)
summary.columns = ["Temps moy. (clocks)", "Nœuds visités moy."]

fig2, axes2 = plt.subplots(1, 2, figsize=(16, 6),
                           gridspec_kw={"width_ratios": [1.1, 1]})
fig2.patch.set_facecolor(BG)
fig2.suptitle("Moyennes par algorithme", color=TEXT,
              fontsize=15, fontweight="bold", y=1.01)

# ── Table ──────────────────────────────────────────────────────────────────────
ax_t = axes2[0]
ax_t.set_facecolor(PANEL)
ax_t.axis("off")
rows  = [[a, f"{row['Temps moy. (clocks)']:,.0f}", f"{row['Nœuds visités moy.']:.0f}"]
         for a, row in summary.iterrows()]
cols  = ["Algorithme", "Temps moy.", "Nœuds moy."]
table = ax_t.table(cellText=rows, colLabels=cols, loc="center", cellLoc="center")
table.auto_set_font_size(False)
table.set_fontsize(10)
for (r, c), cell in table.get_celld().items():
    if r == 0:
        cell.set_facecolor("#1f6feb")
        cell.set_text_props(color=TEXT, fontweight="bold")
    else:
        algo_name = rows[r-1][0]
        cell.set_facecolor(PANEL)
        cell.set_text_props(color=ALGO_COLORS.get(algo_name, TEXT) if c == 0 else TEXT)
    cell.set_edgecolor(GRID)
ax_t.set_title("Tableau récapitulatif", color=TEXT, fontsize=12,
               fontweight="bold", pad=10)

# ── Scatter temps vs nœuds ─────────────────────────────────────────────────────
ax_s = axes2[1]
ax_s.set_facecolor(PANEL)
for algo, row in summary.iterrows():
    c = ALGO_COLORS.get(algo, "#ffffff")
    ax_s.scatter(row["Nœuds visités moy."], row["Temps moy. (clocks)"],
                 color=c, s=120, zorder=5, edgecolors=BG, linewidth=0.8)
    ax_s.annotate(algo, (row["Nœuds visités moy."], row["Temps moy. (clocks)"]),
                  textcoords="offset points", xytext=(6, 4),
                  color=c, fontsize=8)
style_ax(ax_s, "Temps vs Nœuds visités (moyennes)",
         xlabel="Nœuds visités moy.", ylabel="Temps moy. (clocks)")

plt.tight_layout()
out2 = os.path.join(output_dir, f"{base_name}_fig2_moyennes.png")
plt.savefig(out2, dpi=150, bbox_inches="tight", facecolor=BG)
plt.close()
print(f"✔ fig2 → {out2}")


# ═══════════════════════════════════════════════════════════════════════════════
# Figure 3 — Gain CSR vs sans CSR
# ═══════════════════════════════════════════════════════════════════════════════
name_map = {
    "Djikstra":                "Djikstra",
    "CSR Djikstra":            "Djikstra",
    "A star":              "A star",
    "A star CSR":          "A star",
    "A star alternative":  "A star alternative",
    "A star alternative CSR": "A star alternative",
    "CH":                  "CH",
    "CH CSR":              "CH",
}
df["famille"] = df["algo"].map(name_map)
df["csr"]     = df["algo"].str.contains("CSR", case=False)

agg = df.groupby(["famille", "csr"])[["temps_clocks", "visite"]].mean().reset_index()

familles = ["Djikstra", "A star", "A star alternative", "CH"]
PAIR_COLORS = {
    "sans CSR": "#58a6ff",
    "CSR":      "#f78166",
}

fig3, axes3 = plt.subplots(1, 2, figsize=(14, 6))
fig3.patch.set_facecolor(BG)
fig3.suptitle("Gain CSR vs Sans CSR", color=TEXT,
              fontsize=15, fontweight="bold", y=1.01)

w = 0.35
xi = np.arange(len(familles))

for idx, (metric, label, ylabel) in enumerate([
        ("temps_clocks", "Temps moyen (clocks)", "Clocks"),
        ("visite",       "Nœuds visités moyens", "Nœuds"),
]):
    ax = axes3[idx]
    
    vals_no, vals_csr = [], []
    for f in familles:
        sub_no = agg[(agg["famille"]==f) & (~agg["csr"])][metric]
        sub_csr = agg[(agg["famille"]==f) & (agg["csr"])][metric]
        
        vals_no.append(sub_no.values[0] if not sub_no.empty else 0)
        vals_csr.append(sub_csr.values[0] if not sub_csr.empty else 0)

    b1 = ax.bar(xi - w/2, vals_no,  w, color=PAIR_COLORS["sans CSR"],
                label="Sans CSR", zorder=3, edgecolor=BG, linewidth=0.5)
    b2 = ax.bar(xi + w/2, vals_csr, w, color=PAIR_COLORS["CSR"],
                label="CSR",      zorder=3, edgecolor=BG, linewidth=0.5)

    # Annotation gain %
    for no, csr, xi_ in zip(vals_no, vals_csr, xi):
        if no > 0 and csr > 0:
            gain = (no - csr) / no * 100
            ymax = max(no, csr)
            ax.annotate(f"−{gain:.0f}%",
                        xy=(xi_, ymax), xytext=(0, 6),
                        textcoords="offset points",
                        ha="center", color="#ffa657", fontsize=9, fontweight="bold")

    ax.set_xticks(xi)
    ax.set_xticklabels(familles, color=SUBTEXT, fontsize=10)
    ax.legend(facecolor=PANEL, edgecolor=GRID, labelcolor=TEXT, fontsize=9)
    style_ax(ax, label, ylabel=ylabel)

plt.tight_layout()
out3 = os.path.join(output_dir, f"{base_name}_fig3_gain_csr.png")
plt.savefig(out3, dpi=150, bbox_inches="tight", facecolor=BG)
plt.close()
print(f"✔ fig3 → {out3}")


# ═══════════════════════════════════════════════════════════════════════════════
# Figure 4 — Gain CSR par paire de nœuds (temps)
# ═══════════════════════════════════════════════════════════════════════════════
pairs = df[["depart", "arriver"]].drop_duplicates().values.tolist()
pair_labels = [f"Paire {i+1}" for i in range(len(pairs))]

fig4, axes4 = plt.subplots(1, len(familles), figsize=(5 * len(familles) + 2, 5), sharey=False)
if len(familles) == 1:
    axes4 = [axes4]

fig4.patch.set_facecolor(BG)
fig4.suptitle("Gain CSR par paire de nœuds — Temps (clocks)", color=TEXT,
              fontsize=14, fontweight="bold", y=1.02)

for col_idx, fam in enumerate(familles):
    ax = axes4[col_idx]
    no_vals, csr_vals = [], []
    for dep, arr in pairs:
        sub = df[(df["famille"] == fam) & (df["depart"] == dep) & (df["arriver"] == arr)]
        if not sub[~sub["csr"]]["temps_clocks"].empty:
            no_vals.append(sub[~sub["csr"]]["temps_clocks"].values[0])
            csr_vals.append(sub[sub["csr"]]["temps_clocks"].values[0])
        else:
            no_vals.append(0)
            csr_vals.append(0)

    xi = np.arange(len(pairs))
    ax.bar(xi - w/2, no_vals,  w, color=PAIR_COLORS["sans CSR"], label="Sans CSR",
           zorder=3, edgecolor=BG, linewidth=0.5)
    ax.bar(xi + w/2, csr_vals, w, color=PAIR_COLORS["CSR"], label="CSR",
           zorder=3, edgecolor=BG, linewidth=0.5)
    ax.set_xticks(xi)
    ax.set_xticklabels(pair_labels, rotation=25, ha="right", color=SUBTEXT, fontsize=8)
    ax.legend(facecolor=PANEL, edgecolor=GRID, labelcolor=TEXT, fontsize=8)
    style_ax(ax, fam, ylabel="Clocks" if col_idx == 0 else "")

plt.tight_layout()
out4 = os.path.join(output_dir, f"{base_name}_fig4_gain_csr_par_paire.png")
plt.savefig(out4, dpi=150, bbox_inches="tight", facecolor=BG)
plt.close()
print(f"✔ fig4 → {out4}")

print(f"\nDone — 4 figures sauvegardées dans : {output_dir}")