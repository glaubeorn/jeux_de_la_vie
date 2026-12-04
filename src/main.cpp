#include <iostream>
#include <SFML/Graphics.hpp>
#include <vector>
#include <ctime>
#include <cstdlib>
#include <optional>

using namespace std;

////////////////////// fichier SFML de base (SFML 3) /////////////////////////
const int cellSize = 10;
const int gridWidth = 80;
const int gridHeight = 80;

vector<vector<int>> grid(gridWidth, vector<int>(gridHeight));

void initializeGrid() {
    srand(time(0));
    for (int x = 0; x < gridWidth; ++x) {
        for (int y = 0; y < gridHeight; ++y) {
            grid[x][y] = rand() % 2;  // Randomly initialize cells as alive or dead
        }
    }
}

void renderGrid(sf::RenderWindow &window) {
    int x, y;

    window.clear();
    sf::RectangleShape cell(sf::Vector2f(cellSize - 1.0f, cellSize - 1.0f));
    for (x = 0; x < gridWidth; ++x) {
        for (y = 0; y < gridHeight; ++y) {
            if (grid[x][y] == 1) {
                // SFML 3 : setPosition prend un sf::Vector2f
                cell.setPosition(sf::Vector2f(static_cast<float>(x * cellSize),
                                              static_cast<float>(y * cellSize)));
                window.draw(cell);
            }
        }
    }
    window.display();
}

int main() {
    // SFML 3 : VideoMode prend un sf::Vector2u
    sf::RenderWindow window(sf::VideoMode({static_cast<unsigned>(gridWidth * cellSize),
                                           static_cast<unsigned>(gridHeight * cellSize)}),
                            "Game of Life");

    initializeGrid();

    while (window.isOpen()) {
        // SFML 3 : pollEvent() renvoie un std::optional<sf::Event>
        while (const optional<sf::Event> event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        renderGrid(window);

        sf::sleep(sf::milliseconds(100));
    }

    return 0;
}
////////////////////////////////////////////////////////////////////////////////////////////



