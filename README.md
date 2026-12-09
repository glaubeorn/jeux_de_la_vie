# jeux_de_la_vie
Projet de recreation du jeux de la vie de Conway en C++. projet du bloc POO CESI.

# Diagramme de classes

```mermaid
classDiagram
    direction TB

    namespace model {
        class EtatCellule {
            <<abstract>>
            +estVivante() bool*
            +symbole() char*
        }
        class EtatVivant {
            +estVivante() bool
            +symbole() char
            +instance()$ const EtatVivant&
        }
        class EtatMort {
            +estVivante() bool
            +symbole() char
            +instance()$ const EtatMort&
        }
        class Cellule {
            -const EtatCellule* etat
            -const EtatCellule* etatSuivant
            +Cellule(etat: const EtatCellule*)
            +estVivante() bool
            +getEtat() const EtatCellule&
            +setEtat(e: const EtatCellule*) void
            +preparerSuivant(regle: const Regle&, VoisinsVivants: int) void
            +appliquer() bool
        }
        class Grille {
            -int lignes
            -int colonnes
            -vector~Cellule~ Cellules
            +Grille(lignes: int, colonnes: int)
            +getLignes() int
            +getColonnes() int
            +getCellule(l: int, c: int) Cellule&
            +compteVoisinsVivants(l: int, c: int) int
            +calculerSuivant(regle: const Regle&) void
            +appliquerSuivant() bool
            +operator==(autre: const Grille&) bool
        }
        class Jeu {
            -Grille grille
            -Regle* regle
            -int iteration
            -int maxIterations
            -bool stable
            +Jeu(grille, regle, maxIterations: int)
            +etape() bool
            +estTermine() bool
            +getIteration() int
            +getGrille() const Grille&
        }
    }

    namespace Regles {
        class Regle {
            <<interface>>
            +etatSuivant(courant: const EtatCellule&, VoisinsVivants: int) const EtatCellule*
        }
        class RegleConway {
            +etatSuivant(courant: const EtatCellule&, VoisinsVivants: int) const EtatCellule*
        }
    }

    namespace io {
        class GridLoader {
            +load(path: string) Grille
        }
        class GridWriter {
            +write(grid: const Grille&, path: string) void
        }
    }

    namespace console {
        class ModeExecution {
            <<interface>>
            +lancer(jeu: Jeu&) void
        }
        class ModeConsole {
            -string dossierSortie
            -GridWriter ecrivain
            +ModeConsole(cheminEntree: string)
            +lancer(jeu: Jeu&) void
        }
        class ModeGraphique {
            -AfficheurSfml afficheur
            -int delaiMs
            +ModeGraphique(lignes: int, colonnes: int, delaiMs: int)
            +lancer(jeu: Jeu&) void
            -gererEvenements() void
        }
        class AfficheurSfml {
            -RenderWindow fenetre
            -int tailleCellule
            +AfficheurSfml(lignes: int, colonnes: int, tailleCellule: int)
            +estOuverte() bool
            +lireEvenement() optional~Event~
            +dessiner(grille: const Grille&) void
        }
    }

    namespace app {
        class Application {
            +lancer(argc: int, argv: char**) int
            -creerMode(mode: string, chemin: string, grille: const Grille&) ModeExecution*
        }
    }

    namespace tests {
        class TesteurJeu {
            +testerApresIterations(initiale: Grille, attendue: const Grille&, n: int) bool
            +lancerTous() void
        }
    }

    %% ----- Relations -----
    EtatCellule <|-- EtatVivant
    EtatCellule <|-- EtatMort
    Cellule --> "1" EtatCellule : état courant
    Grille *-- "lignes*colonnes" Cellule
    Jeu *-- "1" Grille
    Jeu *-- "1" Regle
    Grille ..> Regle : utilise
    Regle <|.. RegleConway
    Regle ..> EtatCellule : renvoie

    GridLoader ..> Grille : crée
    GridWriter ..> Grille : lit

    ModeExecution <|.. ModeConsole
    ModeExecution <|.. ModeGraphique
    ModeConsole *-- GridWriter
    ModeGraphique *-- AfficheurSfml
    ModeExecution ..> Jeu : pilote
    AfficheurSfml ..> Grille : affiche

    Application ..> GridLoader
    Application ..> Jeu : crée
    Application ..> ModeExecution : choisit

    TesteurJeu ..> Jeu
    TesteurJeu ..> GridLoader
```

## Explication du diagramme de classes

Le diagramme de classes montre **la structure statique** du programme : quelles classes existent, ce qu'elles contiennent (attributs `-` privés, méthodes `+` publiques) et comment elles sont reliées entre elles. Les classes sont regroupées en *namespaces* selon leur responsabilité.

**Le cœur du jeu (`model`)**
- `EtatCellule` est une classe **abstraite** (ses méthodes `estVivante()` et `symbole()` sont virtuelles pures). `EtatVivant` et `EtatMort` en **héritent** (flèche à triangle vide) et donnent chacune leur propre réponse : c'est le **polymorphisme d'héritage**. Chaque état n'existe qu'en **un seul exemplaire**, obtenu avec la méthode statique `instance()` (soulignée par le `$`), et partagé par toutes les cellules.
- Une `Cellule` ne stocke pas de booléen : elle pointe vers son état courant (`etat`) et vers l'état qu'elle aura à l'itération suivante (`etatSuivant`).
- La `Grille` **contient** ses cellules (losange plein = *composition* : si la grille disparaît, ses cellules aussi). Elle sait compter les voisines vivantes d'une cellule et faire évoluer toute la grille en deux temps : `calculerSuivant()` puis `appliquerSuivant()`.
- Le `Jeu` **possède** une grille et une règle (composition). Sa méthode `etape()` fait avancer la simulation d'une itération, et `estTermine()` indique si la grille est stable ou si le nombre maximal d'itérations est atteint.

**Les règles (`Regles`)**
- `Regle` est une **interface** : elle dit seulement « donne-moi l'état suivant d'une cellule à partir de son état et de son nombre de voisines vivantes ». `RegleConway` l'**implémente** (flèche pointillée à triangle vide) avec les règles de Conway. Pour changer de règle, il suffit d'écrire une nouvelle classe, sans toucher au reste : c'est le pattern **Strategy**.

**Les fichiers (`io`)**
- `GridLoader` lit le fichier d'entrée et **crée** la grille ; `GridWriter` **écrit** une grille dans un fichier, au même format. Les flèches pointillées simples sont des **dépendances** : la classe *utilise* l'autre sans la posséder.

**L'affichage (`console`)**
- `ModeExecution` est une interface avec une seule méthode, `lancer(jeu)`. `ModeConsole` (écrit chaque itération dans un fichier) et `ModeGraphique` (affiche la grille dans une fenêtre SFML grâce à `AfficheurSfml`) l'implémentent. Le reste du programme manipule un `ModeExecution` sans savoir lequel c'est : **l'interface graphique est séparée de la logique du jeu**.

**Le lancement (`app`) et les tests (`tests`)**
- `Application` lit les arguments, charge la grille, crée le `Jeu` et **choisit** le mode avec `creerMode()`.
- `TesteurJeu` fait évoluer une grille pendant `n` itérations et la compare à la grille attendue (`Grille::operator==`).

**Légende des flèches**

| Flèche | Signification | Exemple |
|---|---|---|
| `<\|--` (trait plein, triangle vide) | héritage | `EtatVivant` hérite de `EtatCellule` |
| `<\|..` (pointillé, triangle vide) | implémentation d'une interface | `RegleConway` implémente `Regle` |
| `*--` (losange plein) | composition : le tout possède la partie | `Grille` contient ses `Cellule` |
| `-->` (trait plein) | association : garde un lien vers | `Cellule` pointe vers son `EtatCellule` |
| `..>` (pointillé) | dépendance : utilise | `GridLoader` crée une `Grille` |

## Namespaces

| Namespace C++ | Rôle | Classes |
|---|---|---|
| `model` | Fonctionnement du jeu de la vie, indépendamment de l'affichage : cellules, grille, calcul des itérations | `EtatCellule`, `EtatVivant`, `EtatMort`, `Cellule`, `Grille`, `Jeu` |
| `Regles` | Règles d'évolution, hiérarchie indépendante | `Regle`, `RegleConway` |
| `io` | Lecture / écriture des fichiers | `GridLoader`, `GridWriter` |
| `console` | Modes d'exécution et affichage (console, SFML) | `ModeExecution`, `ModeConsole`, `ModeGraphique`, `AfficheurSfml` |
| `app` | Point d'entrée, choix du mode | `Application` |
| `tests` | Tests unitaires | `TesteurJeu` |

`model` et `Regles` ne dépendent jamais de `console` : la partie graphique est découplée du fonctionnement du jeu (règles, cellules, grille, calcul des itérations).

## Principes SOLID
- **S** : chargement (`GridLoader`), écriture (`GridWriter`), affichage (`AfficheurSfml`), logique (`Jeu`/`Grille`) sont séparés.
- **O** : une nouvelle règle ou un nouveau mode = une nouvelle classe, sans modifier l'existant.
- **L** : tout `EtatCellule`, `Regle`, `ModeExecution` est substituable à sa base.
- **I** : interfaces petites (une ou deux méthodes).
- **D** : `Jeu` dépend de `Regle` (abstraction), `Application` dépend de `ModeExecution`.

# Diagramme de séquence

```mermaid
sequenceDiagram
    participant ModeGraphique
    participant AfficheurSFML
    participant Jeu
    participant Grille

    Note over ModeGraphique: lancer(jeu)
    ModeGraphique->>Jeu: getGrille()
    Jeu-->>ModeGraphique: grille de départ
    ModeGraphique->>AfficheurSFML: dessiner(grille)

    loop Tant que la fenêtre est ouverte et que le jeu continue
        ModeGraphique->>ModeGraphique: gererEvenements()
        loop Evénements en attente
            ModeGraphique->>AfficheurSFML: lireEvenement()
            opt Clic sur la croix
                ModeGraphique->>AfficheurSFML: fermer()
            end
        end

        opt Si la fenêtre est encore ouverte
            Note over ModeGraphique: Pause de delaiMs
            ModeGraphique->>Jeu: etape()
            Jeu->>Grille: calculerSuivant(regle)
            Jeu->>Grille: appliquerSuivant()
            Grille-->>Jeu: vrai si au moins une cellule a changé

            ModeGraphique->>Jeu: getGrille()
            Jeu-->>ModeGraphique: grille mise à jour
            ModeGraphique->>AfficheurSFML: dessiner(grille)
        end
    end
```

## Explication du diagramme de séquence

Le diagramme de séquence montre **le déroulement dans le temps** d'un scénario : quels objets s'envoient quels messages, et dans quel ordre. Ici, le scénario est **l'exécution du mode graphique**, une fois que `ModeGraphique::lancer(jeu)` a été appelé.

- Chaque **colonne** est un objet qui participe : `ModeGraphique`, `AfficheurSFML`, `Jeu` et `Grille`. Le temps s'écoule **de haut en bas**.
- Une **flèche pleine** (`->>`) est un appel de méthode ; une **flèche pointillée** (`-->>`) est la valeur renvoyée.

**Déroulement**
1. **Affichage de départ** : `ModeGraphique` demande la grille au `Jeu` (`getGrille()`) et la fait dessiner par l'`AfficheurSFML`. On voit donc la grille initiale avant toute évolution.
2. **Boucle principale** (cadre `loop`), répétée tant que la fenêtre est ouverte et que le jeu n'est pas terminé :
   - **Gestion des événements** : `ModeGraphique` lit un par un les événements en attente avec `lireEvenement()`. Le cadre `opt` (optionnel) indique que la fenêtre n'est fermée (`fermer()`) **que si** l'utilisateur a cliqué sur la croix.
   - **Évolution** (seulement si la fenêtre est encore ouverte) : après une pause de `delaiMs` millisecondes, `ModeGraphique` appelle `etape()` sur le `Jeu`. Le `Jeu` délègue le travail à la `Grille` en deux temps :
     - `calculerSuivant(regle)` : chaque cellule calcule son prochain état **sans encore le changer** ;
     - `appliquerSuivant()` : toutes les cellules passent à leur nouvel état **en même temps**, et la grille renvoie `vrai` si au moins une cellule a changé (sinon la grille est stable et le jeu se termine).
   - **Affichage** : `ModeGraphique` récupère la grille mise à jour et la fait redessiner.

Ce diagramme met en évidence la **séparation des responsabilités** : `ModeGraphique` orchestre, `AfficheurSFML` est le seul à parler à SFML, le `Jeu` gère les itérations et la `Grille` applique les règles. Le calcul en deux temps garantit que chaque cellule est évaluée à partir de l'état de ses voisines à l'instant *t*, et non d'un mélange entre *t* et *t+1*.



# Diagramme d'activité

![Diagramme d'activité du jeu de la vie](diagramme_activite.svg)

## Explication du diagramme d'activité

Le diagramme d'activité montre **le déroulement complet du programme**, du lancement à la fin, avec toutes les décisions possibles. Il se lit de haut en bas comme un organigramme :
- les **rectangles arrondis** sont des actions (« Lire le fichier de départ ») ;
- les **losanges** sont des décisions, avec une sortie par réponse possible (Oui / Non, Console / Graphique) ;
- le **rond plein** est le début, le **rond entouré** est la fin.

**1. Démarrage et vérifications**
- L'utilisateur **lance le programme**. Si les arguments sont absents, le programme **affiche les instructions d'utilisation** et s'arrête.
- **Mode test ?** Si l'utilisateur a demandé `test`, le programme **lance les tests** unitaires puis s'arrête.
- Sinon, il **vérifie les itérations et le délai** donnés en argument. **Paramètres valides ?** Si non, il **affiche une erreur et les instructions**, puis s'arrête.

**2. Chargement**
- Le programme **lit le fichier de départ**. **Lecture réussie ?** Si le fichier est absent ou mal formé, il **affiche une erreur** et s'arrête.
- Sinon, il **crée la grille et le jeu**.

**3. Choix du mode** (*Mode choisi ?*) : le diagramme se sépare en deux branches.

- **Branche Console**
  1. **Créer le dossier de sortie** (`<fichier>_out`).
  2. Boucle : **Jeu terminé ?** Tant que non, **calculer la génération suivante** puis **écrire la grille dans un fichier**. **Écriture réussie ?** Si non, le programme affiche une erreur et s'arrête.
  3. Quand le jeu est terminé (grille stable ou nombre maximal d'itérations atteint), il **affiche le nombre d'itérations** réalisées.

- **Branche Graphique**
  1. **Ouvrir la fenêtre et afficher la grille** de départ.
  2. Boucle : **Fenêtre ouverte et jeu non terminé ?** Tant que oui :
     - **lire les événements** (clic sur la croix…) ;
     - **Fenêtre toujours ouverte ?** Si l'utilisateur l'a fermée, on sort de la boucle ;
     - sinon, **attendre le délai**, **calculer la génération suivante** et **afficher la nouvelle grille**.
  3. À la sortie de la boucle, le programme **affiche le nombre d'itérations**.

Les deux branches se rejoignent à la **fin** du programme. Ce diagramme montre que le programme est **robuste** : chaque étape qui peut échouer (arguments, lecture du fichier, écriture) est suivie d'une décision qui mène à un message d'erreur clair plutôt qu'à un plantage. Il montre aussi que les deux modes suivent **la même logique** (calculer, puis afficher ou écrire, jusqu'à la fin du jeu) : seule la façon de présenter le résultat change.