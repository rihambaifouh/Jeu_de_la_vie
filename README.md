cd ~/Jeu_de_la_vie1
cat > README.md << 'FIN'
# Jeu de la Vie – Conway

Projet réalisé en binôme dans le cadre du bloc de **programmation orientée objet (POO)**.  
L'objectif est de modéliser et de simuler le Jeu de la Vie de John Conway en C++, avec deux modes d'affichage : console et interface graphique.

## Présentation

Le Jeu de la Vie est un automate cellulaire : une grille composée de cellules vivantes ou mortes évolue automatiquement au fil des générations, selon l'état de ses voisines.

Le programme permet de :
- charger une grille initiale depuis un fichier texte ;
- choisir le mode d'affichage : console ou graphique ;
- choisir le type de voisinage : classique ou torique ;
- définir le nombre maximal d'itérations ;
- observer l'évolution de la grille ;
- utiliser des motifs préprogrammés dans l'interface graphique.

## Règles du jeu

À chaque génération, chaque cellule évolue en fonction du nombre de cellules vivantes parmi ses huit voisines :

- **Naissance :** une cellule morte devient vivante si elle possède exactement 3 voisines vivantes.
- **Survie :** une cellule vivante reste vivante si elle possède 2 ou 3 voisines vivantes.
- **Mort :** dans les autres cas, la cellule meurt ou reste morte.

La simulation s'arrête lorsque le nombre maximal d'itérations est atteint ou lorsque la grille devient stable.

## Fonctionnalités

### Mode console
- Évolution de la grille sans fenêtre : chaque génération est écrite dans un fichier texte.
- Enregistrement de l'état initial et des générations successives dans un dossier de sortie.
- Arrêt lorsque la grille devient stable ou lorsque le nombre d'itérations demandé est atteint.

### Mode graphique (SFML)
- Fenêtre graphique avec une grille représentée par des cellules stylisées.
- Interface dans un thème marron, bois et briques.
- Bouton **Pause / Reprendre**.
- Réglage de la vitesse de simulation avec un curseur.
- Ajout de motifs préprogrammés :
  - **Planeur** (`G`)
  - **Bloc** (`B`)
  - **Clignotant** (`C`)
  - **Vaisseau** (`V`)

Raccourcis clavier disponibles :
| Touche | Action |
|---|---|
| `P` | Mettre en pause / reprendre |
| `G` | Ajouter un planeur |
| `B` | Ajouter un bloc |
| `C` | Ajouter un clignotant |
| `V` | Ajouter un vaisseau |
| `↑` | Accélérer la simulation |
| `↓` | Ralentir la simulation |

Les motifs peuvent également être ajoutés à l'aide des boutons de l'interface graphique. Avec les raccourcis clavier, le motif est placé sous la souris lorsque celle-ci se trouve dans la fenêtre ; sinon, il est placé au centre de la grille.

### Types de voisinage
- **Classique :** les cellules situées au-delà des bords de la grille ne sont pas prises en compte.
- **Torique :** les bords opposés de la grille sont reliés ; une cellule peut donc avoir des voisines de l'autre côté de la grille.

## Technologies utilisées

- **C++17**
- **CMake** pour la configuration et la compilation
- **SFML 2.5 ou SFML 3** pour l'interface graphique
- **CTest** pour l'exécution des tests unitaires

## Organisation du projet

```text
Jeu_de_la_vie/
├── CMakeLists.txt
├── README.md
├── exemples/
│   └── glider.txt
├── docs/
│   ├── diagramme_classes.mmd
│   ├── diagramme_activite.mmd
│   └── diagramme_sq.mmd
├── src/
│   ├── main.cpp
│   ├── composants/
│   │   ├── Cellule.cpp / Cellule.h
│   │   ├── Grille.cpp / Grille.h
│   │   ├── Jeu.cpp / Jeu.h
│   │   ├── Motif.cpp / Motif.h
│   │   ├── ModeVoisinage.h
│   │   ├── etats/
│   │   └── regles/
│   ├── ihm/
│   │   ├── Affichage.h
│   │   ├── InterfaceSFML.cpp / InterfaceSFML.h
│   │   └── ModeConsole.cpp / ModeConsole.h
│   └── services/
│       ├── LecteurGrille.cpp / LecteurGrille.h
│       └── EcrivainGrille.cpp / EcrivainGrille.h
└── tests/
    └── TestUnitaire.cpp
```

## Prérequis

- Un compilateur C++ compatible avec **C++17**.
- **CMake 3.16** ou une version plus récente.
- **SFML 2.5 ou SFML 3**, avec les composants Graphics, Window et System.

Le fichier `CMakeLists.txt` recherche d'abord SFML 3. Si elle n'est pas trouvée, il recherche SFML 2.5 ou une version compatible.

## Compilation

Depuis le répertoire racine du projet :

```bash
cmake -S . -B build
cmake --build build
```

## Lancer le programme

Le programme attend quatre arguments :

```text
./build/jeu_de_la_vie <fichier> <console|graphique> <classique|torique> <nbIterations>
```

Exemple en mode graphique :

```bash
./build/jeu_de_la_vie exemples/glider.txt graphique classique 50
```

Exemple en mode console :

```bash
./build/jeu_de_la_vie exemples/glider.txt console torique 50
```

- `<fichier>` : chemin vers le fichier contenant la grille initiale.
- `<console|graphique>` : mode d'exécution.
- `<classique|torique>` : type de voisinage.
- `<nbIterations>` : nombre maximal d'itérations, sous forme d'entier strictement positif.

### Format du fichier de grille

Le fichier commence par deux nombres : le nombre de lignes et le nombre de colonnes. Les lignes suivantes contiennent les valeurs des cellules (`0` pour morte et `1` pour vivante).

Exemple (`exemples/glider.txt`) :

```text
5 10
0 0 1 0 0 0 0 0 0 0
0 0 0 1 0 0 0 0 0 0
0 1 1 1 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0
```

En mode console, les états successifs sont enregistrés dans un dossier nommé à partir du nom du fichier d'entrée, suivi de `_out` (par exemple `glider_out/`).

## Exécuter les tests

Après la compilation :

```bash
ctest --test-dir build --output-on-failure
```

Ou directement :

```bash
./build/tests_unitaires
```

## Diagrammes

Les diagrammes du projet sont disponibles dans le dossier [`docs/`](docs/) :

- [Diagramme de classes](docs/diagramme_classes.mmd)
- [Diagramme d'activité](docs/diagramme_activite.mmd)
- [Diagramme de séquence](docs/diagramme_sq.mmd)

## Auteurs
Groupe 07
- Sarah
- Riham
FIN