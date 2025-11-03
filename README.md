# 🧩 Jeu du Labyrinthe – Projet C

> Jeu de société numérique développé en **langage C**, inspiré du célèbre jeu *Le Labyrinthe*.  
> Permet à **2 à 4 joueurs** de s’affronter sur un plateau dynamique où les couloirs se déplacent à chaque tour.  
> Le but : récupérer tous ses trésors et retourner à sa case de départ avant les autres !

---

## 🎮 Fonctionnalités principales
- Plateau de **7x7 tuiles** généré aléatoirement à chaque partie  
- Tuiles de type **L**, **T** et **I**, avec gestion de **rotation et d’insertion dynamique**  
- Système de **pioche de trésors** et d’attribution à chaque joueur  
- Déplacements tour par tour avec **vérification des chemins valides**  
- Mode **multijoueur local (2 à 4 joueurs)**  
- **Sauvegarde et chargement de partie** (`sauvtp.txt`)  
- Menu principal interactif :  
  - Nouvelle partie  
  - Charger une partie  
  - Règles du jeu  
  - Mode triche (désactivé 😄)  

---

## ⚙️ Technologies utilisées
- **Langage :** C  
- **IDE :** CLion / Code::Blocks / Dev-C++  
- **Bibliothèques :** `stdio.h`, `stdlib.h`, `conio.h`, `time.h`, `windows.h`  

> 💡 Le jeu utilise les fonctions de la console Windows (`windows.h`) pour gérer la couleur et le positionnement du curseur.

---

## 💾 Installation et exécution

### 🔧 Compilation
Depuis un terminal :
```bash
gcc main.c -o labyrinthe
