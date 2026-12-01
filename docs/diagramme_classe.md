# Diagramme de classes — Jeu de la vie

Tous les namespaces sont imbriqués dans le namespace racine `jdlv` (ex. `jdlv::model::Cell`).

```mermaid
classDiagram
    direction TB

    namespace model {
        class EtatCellule {
            <<abstract>>
            +isAlive() bool*
            +symbol() char*
        }
        class EtatVivant {
            +isAlive() bool
            +symbol() char
            +instance()$ const EtatVivant&
        }
        class EtatMort {
            +isAlive() bool
            +symbol() char
            +instance()$ const EtatMort&
        }
        class Cellule {
            -const EtatCellule* state
            -const EtatCellule* nextState
            +Cellule(state: const EtatCellule*)
            +isAlive() bool
            +getState() const EtatCellule&
            +setState(s: const EtatCellule*) void
            +prepareNext(rule: const Rule&, aliveNeighbours: int) void
            +commit() bool
        }
        class Grid {
            -int rows
            -int cols
            -vector~Cellule~ Cellules
            +Grid(rows: int, cols: int)
            +getRows() int
            +getCols() int
            +getCell(r: int, c: int) Cell&
            +countAliveNeighbours(r: int, c: int) int
            +computeNext(rule: const Rule&) void
            +applyNext() bool
            +operator==(other: const Grid&) bool
        }
        class Game {
            -unique_ptr~Grid~ grid
            -unique_ptr~Rule~ rule
            -int iteration
            -int maxIterations
            -bool stable
            +Game(grid, rule, maxIterations: int)
            +step() bool
            +isFinished() bool
            +getIteration() int
            +getGrid() const Grid&
        }
    }

    namespace Regles {
        class Regle {
            <<interface>>
            +nextState(current: const EtatCellule&, aliveNeighbours: int) const EtatCellule*
        }
        class ConwayRule {
            +nextState(current: const EtatCellule&, aliveNeighbours: int) const EtatCellule*
        }
    }

    namespace io {
        class GridLoader {
            +load(path: string) unique_ptr~Grid~
        }
        class GridWriter {
            +write(grid: const Grid&, path: string) void
        }
    }

    namespace console {
        class Runner {
            <<interface>>
            +run(game: Game&) void
        }
        class ConsoleRunner {
            -string outputDir
            -GridWriter writer
            +ConsoleRunner(inputPath: string)
            +run(game: Game&) void
        }
        class GraphicRunner {
            -SfmlRenderer renderer
            -int delayMs
            +GraphicRunner(rows: int, cols: int, delayMs: int)
            +run(game: Game&) void
            -handleEvents() void
        }
        class SfmlRenderer {
            -RenderWindow window
            -int cellSize
            +SfmlRenderer(rows: int, cols: int, cellSize: int)
            +isOpen() bool
            +pollEvent(e: Event&) bool
            +draw(grid: const Grid&) void
        }
    }

    namespace app {
        class Application {
            +run(argc: int, argv: char**) int
            -createRunner(mode: string, path: string, grid: const Grid&) unique_ptr~Runner~
        }
    }

    namespace tests {
        class GameTester {
            +testAfterIterations(initial: unique_ptr~Grid~, expected: const Grid&, n: int) bool
            +runAll() void
        }
    }

    %% ----- Relations -----
    EtatCellule <|-- EtatVivant
    EtatCellule <|-- EtatMort
    Cellule --> "1" EtatCellule : état courant
    Grid *-- "rows*cols" Cellule
    Game *-- "1" Grid
    Game *-- "1" Regle
    Grid ..> Regle : utilise
    Regle <|.. ConwayRule
    Regle ..> EtatCellule : renvoie

    GridLoader ..> Grid : crée
    GridWriter ..> Grid : lit

    Runner <|.. ConsoleRunner
    Runner <|.. GraphicRunner
    ConsoleRunner *-- GridWriter
    GraphicRunner *-- SfmlRenderer
    Runner ..> Game : pilote
    SfmlRenderer ..> Grid : affiche

    Application ..> GridLoader
    Application ..> Game : crée
    Application ..> Runner : choisit

    GameTester ..> Game
    GameTester ..> GridLoader
```

## Namespaces

| Namespace C++ | Rôle | Classes |
|---|---|---|
| `jdlv::model` | Logique métier du jeu de la vie | `EtatCellule`, `EtatVivant`, `EtatMort`, `Cellule`, `Grid`, `Game` |
| `jdlv::rules` | Règles d'évolution, hiérarchie indépendante | `Rule`, `ConwayRule` |
| `jdlv::io` | Lecture / écriture des fichiers | `GridLoader`, `GridWriter` |
| `jdlv::view` | Modes d'exécution et affichage (console, SFML) | `Runner`, `ConsoleRunner`, `GraphicRunner`, `SfmlRenderer` |
| `jdlv::app` | Point d'entrée, choix du mode | `Application` |
| `jdlv::tests` | Tests unitaires | `GameTester` |

`model` et `rules` ne dépendent jamais de `view` : la partie graphique est découplée de la logique métier.

## Justification des choix (lien avec l'énoncé)

| Exigence de l'énoncé | Réponse dans le diagramme |
|---|---|
| Jeu, grille, cellules en classes | `Game`, `Grid`, `Cell` |
| État des cellules = hiérarchie + polymorphisme d'héritage | `EtatCellule` abstraite → `EtatVivant`, `EtatMort` (une seule instance partagée par état → efficace) |
| Règles redéfinissables, hiérarchie indépendante | Interface `Rule` → `ConwayRule` (pattern *Strategy*) |
| GUI découplée de la logique métier | `Runner` → `ConsoleRunner` / `GraphicRunner`. Aucune classe de `model` ne connaît SFML |
| Lecture du fichier d'entrée (taille + matrice 0/1) | `GridLoader` |
| Mode console : n itérations écrites dans `<fichier>_out` | `ConsoleRunner` + `GridWriter` |
| Mode graphique, délai entre itérations contrôlable | `GraphicRunner.delayMs` + `SfmlRenderer` (version objet du `main.cpp` fourni) |
| Arrêt si l'automate n'évolue plus ou après n itérations | `Grid.applyNext()` renvoie `true` si une cellule a changé → `Game.isFinished()` vérifie `stable` ou `iteration >= maxIterations` |
| Calcul de t → t+1 sans fausser les voisins | Deux phases : `Cell.prepareNext()` pour toute la grille, puis `Cell.commit()` |
| Tests unitaires (grille attendue + nb d'itérations) | `GameTester.testAfterIterations(initial, expected, n)` + `Grid::operator==` |

### Principes SOLID
- **S** : chargement (`GridLoader`), écriture (`GridWriter`), affichage (`SfmlRenderer`), logique (`Game`/`Grid`) sont séparés.
- **O** : une nouvelle règle ou un nouveau mode = une nouvelle classe, sans modifier l'existant.
- **L** : tout `CellState`, `Rule`, `Runner` est substituable à sa base.
- **I** : interfaces petites (une ou deux méthodes).
- **D** : `Game` dépend de `Rule` (abstraction), `Application` dépend de `Runner`.
