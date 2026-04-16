import osmnx as ox

# 1. Télécharger le graphe piéton de Villetaneuse
print("Téléchargement des données...")
G = ox.graph_from_place('Seine-Saint-Denis, France', network_type='walk')

# 2. Convertir le graphe en deux tableaux (Noeuds et Arêtes)
nodes, edges = ox.graph_to_gdfs(G)

# 3. Sauvegarder les Noeuds (Intersections) dans un CSV simple pour le C
# On garde uniquement l'ID du noeud, sa latitude (y) et sa longitude (x)
nodes[['y', 'x']].to_csv('noeuds_seine-saint-denis.csv', index_label='node_id')

# 4. Sauvegarder les Arêtes (Routes) dans un CSV simple
# On garde le noeud de départ (u), d'arrivée (v) et la distance en mètres (length)
edges = edges.reset_index()
edges[['u', 'v', 'length']].to_csv('aretes_seine-saint-denis.csv', index=False)

print("Fichiers CSV générés avec succès !")