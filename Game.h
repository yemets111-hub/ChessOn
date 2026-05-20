#pragma once
#include <SFML/Graphics.hpp>
#include "Board.h"
#include "NetworkManager.h"
#include <SFML/Network.hpp>
#include "CheckManager.h"

enum class GameState
{
    Menu,
    LobbySearch,
    Playing
};

class Game
{
public:
    void setup();

    void handleInput( sf::Vector2i mousePos,float tileSize);
    void render(sf::RenderWindow& window, float tileSize);

    Board& getBoard();

    void updateNetwork();

    bool isOnline = false;
    bool isServer = false;

    bool flipped() const;

    GameState state = GameState::Menu;
    void handleMenuClick(sf::Vector2i mousePos);
    void renderLobby(sf::RenderWindow& window);
    void renderMenu(sf::RenderWindow& window);
    void handleLobbyClick(sf::Vector2i mousePos);

private:
    Board board;

    Piece* selectedPiece = nullptr;
    sf::Vector2i selectedPos = { -1, -1 };
    bool whiteTurn = true;

    std::vector<sf::Vector2i> highlightedSquares;

    NetworkManager network;
    bool connectionReady = false;

    bool myTurn = true;
    bool myColorWhite = true;
    std::string getBoardSnapshot();
    void checkDrawConditions();

    int halfMoveClock = 0;                       
    std::map<size_t, int> positionHistory;
    bool gameEnded = false;                
    std::string endReason = "";             
};