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
            +testerApresIterations(initiale: unique_ptr~Grille~, attendue: const Grille&, n: int) bool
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

## Namespaces

| Namespace C++ | Rôle | Classes |
|---|---|---|
| `model` | Logique métier du jeu de la vie | `EtatCellule`, `EtatVivant`, `EtatMort`, `Cellule`, `Grille`, `Jeu` |
| `Regles` | Règles d'évolution, hiérarchie indépendante | `Regle`, `RegleConway` |
| `io` | Lecture / écriture des fichiers | `GridLoader`, `GridWriter` |
| `console` | Modes d'exécution et affichage (console, SFML) | `ModeExecution`, `ModeConsole`, `ModeGraphique`, `AfficheurSfml` |
| `app` | Point d'entrée, choix du mode | `Application` |
| `tests` | Tests unitaires | `TesteurJeu` |

`model` et `Regles` ne dépendent jamais de `console` : la partie graphique est découplée de la logique métier.

## Justification des choix (lien avec l'énoncé)

| Exigence de l'énoncé | Réponse dans le diagramme |
|---|---|
| Jeu, grille, cellules en classes | `Jeu`, `Grille`, `Cellule` |
| État des cellules = hiérarchie + polymorphisme d'héritage | `EtatCellule` abstraite → `EtatVivant`, `EtatMort` (une seule instance partagée par état → efficace) |
| Règles redéfinissables, hiérarchie indépendante | Interface `Regle` → `RegleConway` (pattern *Strategy*) |
| GUI découplée de la logique métier | `ModeExecution` → `ModeConsole` / `ModeGraphique`. Aucune classe de `model` ne connaît SFML |
| Lecture du fichier d'entrée (taille + matrice 0/1) | `GridLoader` |
| Mode console : n itérations écrites dans `<fichier>_out` | `ModeConsole` + `GridWriter` |
| Mode graphique, délai entre itérations contrôlable | `ModeGraphique.delaiMs` + `AfficheurSfml` (version objet du `main.cpp` fourni) |
| Arrêt si l'automate n'évolue plus ou après n itérations | `Grille.appliquerSuivant()` renvoie `true` si une cellule a changé → `Jeu.estTermine()` vérifie `stable` ou `iteration >= maxIterations` |
| Calcul de t → t+1 sans fausser les voisins | Deux phases : `Cellule.preparerSuivant()` pour toute la grille, puis `Cellule.appliquer()` |
| Tests unitaires (grille attendue + nb d'itérations) | `TesteurJeu.testerApresIterations(initiale, attendue, n)` + `Grille::operator==` |

### Principes SOLID
- **S** : chargement (`GridLoader`), écriture (`GridWriter`), affichage (`AfficheurSfml`), logique (`Jeu`/`Grille`) sont séparés.
- **O** : une nouvelle règle ou un nouveau mode = une nouvelle classe, sans modifier l'existant.
- **L** : tout `EtatCellule`, `Regle`, `ModeExecution` est substituable à sa base.
- **I** : interfaces petites (une ou deux méthodes).
- **D** : `Jeu` dépend de `Regle` (abstraction), `Application` dépend de `ModeExecution`.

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
                ModeGraphique->>AfficheurSFLM: fermer()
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



# Diagramme d'activité

![Diagramme d'activité du jeu de la vie](diagramme_activite.svg)