# SAE – Compression sans perte (Huffman)

Programme en C qui **compresse et décompresse n'importe quel fichier sans perte**, grâce au **codage de Huffman** : les caractères les plus fréquents reçoivent des codes binaires courts, les plus rares des codes plus longs.

Après décompression, le fichier obtenu est **identique octet par octet** à l'original.

---

## Contenu du dépôt

| Fichier / dossier | Rôle |
|---|---|
| `main.c` | Programme principal : lit la commande (`zip` ou `unzip`) et les fichiers |
| `huffmanlib.c` / `huffmanlib.h` | Implémentation de Huffman : comptage, arbre, codes, écriture bit à bit, décompression |
| `drafts/` | Notes de travail sur Huffman (exemple BANANA) et sur RLE |
| `test-run/` | Test sur un très petit fichier |
| `test-run-large/` | Test sur un grand fichier texte |

---

## Compilation

Avec `gcc` :

```bash
gcc main.c huffmanlib.c -o huffman
```

Sous Windows, cela produit `huffman.exe`.

---

## Utilisation

**Compresser un fichier :**

```bash
.\huffman.exe zip input.txt compressed.huf
```

**Décompresser :**

```bash
.\huffman.exe unzip compressed.huf restored.txt
```

> Sous Linux ou macOS, remplacer `.\huffman.exe` par `./huffman`.

Le fichier d'entrée et le fichier de sortie doivent être différents.

**Vérifier que la compression est sans perte** (les deux fichiers doivent être identiques) :

```bash
# Windows
fc /b input.txt restored.txt

# Linux / macOS
cmp input.txt restored.txt
```

---

## Fonctionnement

### Compression (`zip`)

1. **Comptage** : le programme lit le fichier et compte combien de fois apparaît chaque caractère.
2. **File triée** : chaque caractère devient une feuille, triée par fréquence croissante.
3. **Construction de l'arbre** : on fusionne toujours les deux nœuds les moins fréquents en un nouveau nœud, dont le poids est la somme des deux, jusqu'à n'avoir plus qu'un seul nœud : la racine.
4. **Attribution des codes** : on parcourt l'arbre depuis la racine. Aller à gauche ajoute un `0`, aller à droite un `1`. Le chemin jusqu'à une feuille donne le code du caractère.
5. **Écriture** : chaque caractère est remplacé par son code, écrit **bit par bit** dans le fichier compressé.

### Format du fichier `.huf`

| Partie | Contenu |
|---|---|
| En-tête | Nombre total de caractères (8 octets) |
| Arbre | L'arbre de Huffman, nécessaire pour décompresser |
| Données | Les codes de tous les caractères, à la suite, sans séparateur |

### Décompression (`unzip`)

Le programme relit l'arbre, puis lit les données bit par bit en descendant dans l'arbre : `0` à gauche, `1` à droite. Quand il atteint une feuille, il écrit le caractère et repart de la racine.

Aucun séparateur n'est nécessaire, car le code de Huffman est un **code préfixe** : aucun code n'est le début d'un autre.

---

## Résultats des tests

| Test | Fichier original | Fichier compressé | Résultat |
|---|---|---|---|
| `test-run-large` | 1 392 000 octets | 716 041 octets | environ **49 % de place en moins** |
| `test-run` | 7 octets | 18 octets | le fichier **grossit** |

Dans les deux cas, le fichier restauré est identique à l'original.

---

## Limites

- **Petits fichiers** : le fichier compressé doit contenir l'en-tête et l'arbre. Sur un très petit fichier, ce coût dépasse le gain, et le fichier compressé est plus gros que l'original (voir `test-run`).
- **Données sans répétition** : si tous les caractères apparaissent à peu près autant de fois (fichier aléatoire, fichier déjà compressé), Huffman ne peut presque rien gagner.
- **Huffman ne regarde que les fréquences**, pas l'ordre des caractères : il ne repère pas les séquences qui se répètent (par exemple `ABABAB`). Les formats réels comme ZIP ou PNG le combinent avec d'autres méthodes pour cette raison.

---

## Auteurs

Projet réalisé dans le cadre d'une SAE de L2 Informatique.

- Danish PUTTYAH
- Raphaël MONTFORT
- Younas DJAROUDI
- Yann CADIL
