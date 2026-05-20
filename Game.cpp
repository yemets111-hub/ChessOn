#include <SFML/Graphics.hpp>
#include <map>
#include <format> // Для std::format (SFML 3.0 IP до рядка)
#include "Game.h"
#include <sstream>

#include "Pawn.h"
#include "Rook.h"
#include "Knight.h"
#include "Bishop.h"
#include "Queen.h"
#include "King.h"

std::vector<sf::Vector2i> getLegalMoves(int x, int y, Board& board)
{
    std::vector<sf::Vector2i> moves;

    Piece* piece = board.getPiece(x, y);
    if (!piece) return moves;

    bool isKing = (dynamic_cast<King*>(piece) != nullptr);

    for (int ny = 0; ny < 8; ny++)
    {
        for (int nx = 0; nx < 8; nx++)
        {
            if (nx == x && ny == y) continue;

            if (piece->isValidMove(x, y, nx, ny, board))
            {
                Piece* target = board.getPiece(nx, ny);
                if (target != nullptr && target->isWhite() == piece->isWhite())
                {
                    continue;
                }

                int dx = nx - x;
                int dy = ny - y;

                if (isKing && dy == 0 && std::abs(dx) == 2)
                {
                    if (piece->getHasMoved()) continue;

                    if (CheckManager::isKingInCheck(piece->isWhite(), board)) continue;

                    int row = y;

                    if (nx == x + 2)
                    {
                        if (board.isPathClear(x, row, 7))
                        {
                            MoveData tempMove = board.makeTemporaryMove(x, y, 5, row);
                            bool stepSquareUnderCheck = CheckManager::isKingInCheck(piece->isWhite(), board);
                            board.undoMove(tempMove);

                            tempMove = board.makeTemporaryMove(x, y, 6, row);
                            bool endSquareUnderCheck = CheckManager::isKingInCheck(piece->isWhite(), board);
                            board.undoMove(tempMove);

                            if (!stepSquareUnderCheck && !endSquareUnderCheck)
                            {
                                moves.push_back({ nx, ny });
                            }
                        }
                    }
                    else if (nx == x - 2)
                    {
                        if (board.isPathClear(x, row, 0))
                        {
                            MoveData tempMove = board.makeTemporaryMove(x, y, 3, row);
                            bool stepSquareUnderCheck = CheckManager::isKingInCheck(piece->isWhite(), board);
                            board.undoMove(tempMove);

                            tempMove = board.makeTemporaryMove(x, y, 2, row);
                            bool endSquareUnderCheck = CheckManager::isKingInCheck(piece->isWhite(), board);
                            board.undoMove(tempMove);

                            if (!stepSquareUnderCheck && !endSquareUnderCheck)
                            {
                                moves.push_back({ nx, ny });
                            }
                        }
                    }
                    continue;
                }

                MoveData tempMove = board.makeTemporaryMove(x, y, nx, ny);
                bool kingInCheck = CheckManager::isKingInCheck(piece->isWhite(), board);
                board.undoMove(tempMove);

                if (!kingInCheck)
                {
                    moves.push_back({ nx, ny });
                }
            }
        }
    }

    return moves;
}

void Game::render(sf::RenderWindow& window, float tileSize)
{
    if (state == GameState::Menu)
    {
        renderMenu(window);
        return;
    }

    if (state == GameState::LobbySearch)
    {
        renderLobby(window);
        return;
    }

    if (state == GameState::Playing)
    {
        static std::map<std::string, sf::Texture> textures;

        for (int r = 0; r < 8; r++)
        {
            for (int c = 0; c < 8; c++)
            {
                sf::RectangleShape tile(sf::Vector2f{ tileSize, tileSize });
                int rx = flipped() ? 7 - c : c;
                int ry = flipped() ? 7 - r : r;

                tile.setPosition({ rx * tileSize, ry * tileSize });

                bool isDark = (r + c) % 2;
                if (isDark)
                    tile.setFillColor(sf::Color(181, 136, 99));   
                else
                    tile.setFillColor(sf::Color(240, 217, 181));  

                window.draw(tile);
            }
        }

        for (auto& sq : highlightedSquares)
        {
            sf::RectangleShape highlight(sf::Vector2f{ tileSize, tileSize });
            int rx = flipped() ? 7 - sq.x : sq.x;
            int ry = flipped() ? 7 - sq.y : sq.y;

            highlight.setPosition({ rx * tileSize, ry * tileSize });
            highlight.setFillColor(sf::Color(0, 255, 0, 80)); 

            window.draw(highlight);
        }

        static bool loaded = false;
        if (!loaded)
        {
            textures["white_pawn"].loadFromFile("WhitePawn.png");
            textures["white_rook"].loadFromFile("WhiteRook.png");
            textures["white_knight"].loadFromFile("WhiteKnight.png");
            textures["white_bishop"].loadFromFile("WhiteBishop.png");
            textures["white_queen"].loadFromFile("WhiteQueen.png");
            textures["white_king"].loadFromFile("WhiteKing.png");

            textures["black_pawn"].loadFromFile("BlackPawn.png");
            textures["black_rook"].loadFromFile("BlackRook.png");
            textures["black_knight"].loadFromFile("BlackKnight.png");
            textures["black_bishop"].loadFromFile("BlackBishop.png");
            textures["black_queen"].loadFromFile("BlackQueen.png");
            textures["black_king"].loadFromFile("BlackKing.png");

            loaded = true;
        }

        Board& boardRef = board;
        for (int r = 0; r < 8; r++)
        {
            for (int c = 0; c < 8; c++)
            {
                Piece* piece = boardRef.getPiece(c, r);
                if (!piece) continue;

                std::string key = piece->isWhite() ? "white_" : "black_";

                if (dynamic_cast<Pawn*>(piece)) key += "pawn";
                else if (dynamic_cast<Rook*>(piece)) key += "rook";
                else if (dynamic_cast<Knight*>(piece)) key += "knight";
                else if (dynamic_cast<Bishop*>(piece)) key += "bishop";
                else if (dynamic_cast<Queen*>(piece)) key += "queen";
                else if (dynamic_cast<King*>(piece)) key += "king";

                sf::Sprite sprite(textures[key]);
                auto size = textures[key].getSize();

                float scaleX = tileSize / size.x;
                float scaleY = tileSize / size.y;
                sprite.setScale({ scaleX, scaleY });

                int rx = flipped() ? 7 - c : c;
                int ry = flipped() ? 7 - r : r;
                sprite.setPosition({ rx * tileSize, ry * tileSize });

                window.draw(sprite);
            }
        }

        if (gameEnded)
        {
            sf::RectangleShape overlay(sf::Vector2f(window.getSize().x, window.getSize().y));
            overlay.setFillColor(sf::Color(0, 0, 0, 220));
            window.draw(overlay);

            sf::Font font;
            if (font.openFromFile("PressStart2P-Regular.ttf"))
            {
                sf::Text text(font, endReason, 24);
                text.setFillColor(sf::Color(240, 217, 181));

                text.setOutlineColor(sf::Color::Black);
                text.setOutlineThickness(2.f);

                sf::FloatRect textRect = text.getLocalBounds();
                text.setOrigin({ textRect.position.x + textRect.size.x / 2.0f, textRect.position.y + textRect.size.y / 2.0f });
                text.setPosition({ window.getSize().x / 2.0f, window.getSize().y / 2.0f });

                window.draw(text);
            }
            else
            {
                static bool errorLogged = false;
                if (!errorLogged) {
                    printf("[ERROR] Failed to load any font for end screen!\n");
                    errorLogged = true;
                }
            }
        }
    }
}

Board& Game::getBoard()
{
    return board;
}

void Game::setup()
{
    if (!isOnline)
        return;

    if (isServer)
    {
        network.startListening(54000);

        myColorWhite = true;
        myTurn = true;

        network.broadcastServer();
    }
}

void Game::updateNetwork()
{

    if (gameEnded)
    {
        return;
    }

    checkDrawConditions();
    if (gameEnded) return;

    if ((state == GameState::Menu || state == GameState::LobbySearch) &&
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::L))
    {
        isOnline = true;
        isServer = false;

        if (network.join(sf::IpAddress::LocalHost, 54000))
        {
            network.setBlocking(false);
            myColorWhite = false;
            myTurn = false;
            connectionReady = true;
            state = GameState::Playing;
            return;
        }
    }

    if (!isOnline)
        return;

    static sf::Clock broadcastClock;

    if (isServer)
    {
        if (broadcastClock.getElapsedTime().asSeconds() > 1.f)
        {
            network.broadcastServer();
            broadcastClock.restart();
        }
    }

    if (isServer && !connectionReady)
    {
        if (network.acceptClient())
        {
            network.setBlocking(false);
            connectionReady = true;
        }
    }

    NetworkMove move;

    if (network.receiveMove(move))
    {
        board.movePiece(
            move.startX,
            move.startY,
            move.endX,
            move.endY
        );

        myTurn = true;

        std::string snap = getBoardSnapshot();
        size_t snapHash = std::hash<std::string>{}(snap);
        positionHistory[snapHash]++;

        checkDrawConditions();
    }

    if (state == GameState::LobbySearch)
    {
        network.scanServers();

        if (network.join(sf::IpAddress::LocalHost, 54000))
        {
            network.setBlocking(false);
            myColorWhite = false;
            myTurn = false;
            connectionReady = true;
            state = GameState::Playing;
        }

        if (!network.foundServers.empty())
        {
            sf::IpAddress ip = network.foundServers[0];
            isOnline = true;
            isServer = false;

            if (network.join(ip, 54000))
            {
                network.setBlocking(false);
                myColorWhite = false;
                myTurn = false;
                connectionReady = true;
                state = GameState::Playing;
            }
        }
    }
}

bool Game::flipped() const
{
    return isOnline && !myColorWhite;
}

void Game::renderMenu(sf::RenderWindow& window)
{
    sf::Font font;
    if (!font.openFromFile("PressStart2P-Regular.ttf")) return;

    float menuTile = 40.f;
    for (int r = 0; r < 6; r++) {
        for (int c = 0; c < 20; c++) {
            if ((r + c) % 2 == 0) {
                sf::RectangleShape bgTile(sf::Vector2f{ menuTile, menuTile });
                bgTile.setPosition({ c * menuTile, r * menuTile + 280.f });
                bgTile.setFillColor(sf::Color(35, 35, 35));
                window.draw(bgTile);
            }
        }
    }


    sf::Text title(font, "CHESS ONLINE", 36);
    title.setFillColor(sf::Color(240, 217, 181)); 
    title.setPosition({ 160.f, 100.f });

    sf::Text titleShadow(font, "CHESS ONLINE", 36);
    titleShadow.setFillColor(sf::Color(110, 80, 50));
    titleShadow.setPosition({ 163.f, 103.f });
    window.draw(titleShadow);
    window.draw(title);

    sf::Vector2i mousePos = sf::Mouse::getPosition(window);
    sf::Vector2f mousePosF(mousePos);

    sf::FloatRect createRect({ 220.f, 230.f }, { 360.f, 50.f });
    sf::RectangleShape createBtn(createRect.size);
    createBtn.setPosition(createRect.position);

    sf::Text createText(font, "CREATE GAME", 16);
    createText.setPosition({ 290.f, 245.f });

    if (createRect.contains(mousePosF)) {
        createBtn.setFillColor(sf::Color(181, 136, 99, 200)); 
        createBtn.setOutlineColor(sf::Color(240, 217, 181)); 
        createBtn.setOutlineThickness(2.f);
        createText.setFillColor(sf::Color::White);
    }
    else {
        createBtn.setFillColor(sf::Color(45, 45, 45));
        createBtn.setOutlineColor(sf::Color(100, 100, 100));
        createBtn.setOutlineThickness(1.f);
        createText.setFillColor(sf::Color(200, 200, 200));
    }
    window.draw(createBtn);
    window.draw(createText);

    sf::FloatRect joinRect({ 220.f, 310.f }, { 360.f, 50.f });
    sf::RectangleShape joinBtn(joinRect.size);
    joinBtn.setPosition(joinRect.position);

    sf::Text joinText(font, "JOIN GAME", 16);
    joinText.setPosition({ 310.f, 325.f });

    if (joinRect.contains(mousePosF)) {
        joinBtn.setFillColor(sf::Color(181, 136, 99, 200));
        joinBtn.setOutlineColor(sf::Color(240, 217, 181));
        joinBtn.setOutlineThickness(2.f);
        joinText.setFillColor(sf::Color::White);
    }
    else {
        joinBtn.setFillColor(sf::Color(45, 45, 45));
        joinBtn.setOutlineColor(sf::Color(100, 100, 100));
        joinBtn.setOutlineThickness(1.f);
        joinText.setFillColor(sf::Color(200, 200, 200));
    }
    window.draw(joinBtn);
    window.draw(joinText);

    sf::Text hint(font, "[ PRESS 'L' FOR QUICK LOCALHOST CONNECT ]", 11);
    hint.setFillColor(sf::Color(120, 120, 120));
    hint.setPosition({ 130.f, 520.f });
    window.draw(hint);
}

void Game::handleMenuClick(sf::Vector2i mousePos)
{
    sf::FloatRect createRect({ 220.f, 230.f }, { 360.f, 50.f });
    sf::FloatRect joinRect({ 220.f, 310.f }, { 360.f, 50.f });

    if (createRect.contains(sf::Vector2f(mousePos)))
    {
        isOnline = true;
        isServer = true;
        setup();
        state = GameState::Playing;
    }
    else if (joinRect.contains(sf::Vector2f(mousePos)))
    {
        state = GameState::LobbySearch;
    }
}

void Game::renderLobby(sf::RenderWindow& window)
{
    sf::Font font;
    if (!font.openFromFile("PressStart2P-Regular.ttf")) return;

    static sf::Clock pulseClock;
    float time = pulseClock.getElapsedTime().asSeconds();
    int alpha = static_cast<int>(175 + 80 * std::sin(time * 4.0f));

    sf::Text txt(font, "SEARCHING FOR LOCAL GAMES...", 14);
    txt.setFillColor(sf::Color(240, 217, 181, alpha));
    txt.setPosition({ 160.f, 120.f });
    window.draw(txt);

    sf::RectangleShape listBounds(sf::Vector2f{ 500.f, 300.f });
    listBounds.setPosition({ 150.f, 180.f });
    listBounds.setFillColor(sf::Color(30, 30, 30));
    listBounds.setOutlineColor(sf::Color(100, 100, 100));
    listBounds.setOutlineThickness(1.f);
    window.draw(listBounds);

    if (network.foundServers.empty()) {
        sf::Text noServers(font, "NO SERVERS FOUND YET", 12);
        noServers.setFillColor(sf::Color(100, 100, 100));
        noServers.setPosition({ 260.f, 320.f });
        window.draw(noServers);
    }

    float y = 200.f;
    sf::Vector2i mousePos = sf::Mouse::getPosition(window);
    sf::Vector2f mousePosF(mousePos);

    for (auto& ip : network.foundServers)
    {
        std::stringstream ss;
        ss << ip;
        std::string ipStr = ss.str() + " : 54000";

        sf::FloatRect rowRect({ 170.f, y }, { 460.f, 40.f });
        sf::RectangleShape rowBg(rowRect.size);
        rowBg.setPosition(rowRect.position);

        sf::Text serverText(font, ipStr, 14);
        serverText.setPosition({ 190.f, y + 12.f });

        if (rowRect.contains(mousePosF)) {
            rowBg.setFillColor(sf::Color(181, 136, 99, 150));
            serverText.setFillColor(sf::Color::White);
        }
        else {
            rowBg.setFillColor(sf::Color(45, 45, 45));
            serverText.setFillColor(sf::Color(200, 200, 200));
        }

        window.draw(rowBg);
        window.draw(serverText);

        y += 50.f;
    }

    sf::Text backHint(font, "PRESS 'L' TO BYPASS AND CONNECT LOCALHOST", 10);
    backHint.setFillColor(sf::Color(120, 120, 120));
    backHint.setPosition({ 140.f, 520.f });
    window.draw(backHint);
}

void Game::handleLobbyClick(sf::Vector2i mousePos)
{
    float y = 200.f;

    for (auto& ip : network.foundServers)
    {
        sf::FloatRect rect({ 170.f, y }, { 460.f, 40.f });

        if (rect.contains(sf::Vector2f(mousePos)))
        {
            isOnline = true;
            isServer = false;

            network.join(ip, 54000);
            network.setBlocking(false);

            myColorWhite = false;
            myTurn = false;

            state = GameState::Playing;
            break;
        }

        y += 50.f;
    }
}

void Game::handleInput(sf::Vector2i mousePos, float tileSize)
{
    if (gameEnded) return;

    if (state == GameState::Menu)
    {
        handleMenuClick(mousePos);
        return;
    }

    if (state == GameState::LobbySearch)
    {
        handleLobbyClick(mousePos);
        return;
    }

    if (state == GameState::Playing)
    {
        if (isOnline && !myTurn)
            return;

        int c = static_cast<int>(mousePos.x / tileSize);
        int r = static_cast<int>(mousePos.y / tileSize);

        if (flipped())
        {
            c = 7 - c;
            r = 7 - r;
        }

        if (c < 0 || c >= 8 || r < 0 || r >= 8)
            return;

        Piece* clicked = board.getPiece(c, r);

        if (!selectedPiece)
        {
            if (clicked)
            {
                if (isOnline && clicked->isWhite() != myColorWhite)
                    return;

                selectedPiece = clicked;
                selectedPos = { c, r };
                highlightedSquares = getLegalMoves(c, r, board);
            }
            return;
        }

        for (auto& sq : highlightedSquares)
        {
            if (sq.x == c && sq.y == r)
            {
                Piece* movingPiece = board.getPiece(selectedPos.x, selectedPos.y);
                Piece* targetPiece = board.getPiece(c, r);

                bool isPawnMove = (dynamic_cast<Pawn*>(movingPiece) != nullptr);
                bool isCapture = (targetPiece != nullptr);

                bool moved = board.movePiece(selectedPos.x, selectedPos.y, c, r);

                if (moved)
                {
                    if (isPawnMove || isCapture) {
                        halfMoveClock = 0;
                    }
                    else {
                        halfMoveClock++;
                    }

                    std::string snap = getBoardSnapshot();
                    size_t snapHash = std::hash<std::string>{}(snap);
                    positionHistory[snapHash]++; 

                    checkDrawConditions();

                    if (isOnline)
                    {
                        NetworkMove move;
                        move.startX = selectedPos.x;
                        move.startY = selectedPos.y;
                        move.endX = c;
                        move.endY = r;

                        network.sendMove(move);
                        myTurn = false;
                    }
                }
                break;
            }
        }

        selectedPiece = nullptr;
        highlightedSquares.clear();
    }
}

std::string Game::getBoardSnapshot()
{
    std::string snapshot = "";
    for (int r = 0; r < 8; r++)
    {
        for (int c = 0; c < 8; c++)
        {
            Piece* piece = board.getPiece(c, r);
            if (!piece) {
                snapshot += ".";
            }
            else {
                char code = ' ';
                if (dynamic_cast<Pawn*>(piece)) code = 'P';
                else if (dynamic_cast<Rook*>(piece)) code = 'R';
                else if (dynamic_cast<Knight*>(piece)) code = 'N';
                else if (dynamic_cast<Bishop*>(piece)) code = 'B';
                else if (dynamic_cast<Queen*>(piece)) code = 'Q';
                else if (dynamic_cast<King*>(piece)) code = 'K';

                if (!piece->isWhite()) code = std::tolower(code);
                snapshot += code;
            }
        }
    }
    return snapshot;
}

void Game::checkDrawConditions()
{
    if (gameEnded) return;

    bool currentTurnColor = myTurn ? myColorWhite : !myColorWhite;

    bool hasAnyLegalMoves = false;
    for (int r = 0; r < 8; r++)
    {
        for (int c = 0; c < 8; c++)
        {
            Piece* p = board.getPiece(c, r);
            if (p && p->isWhite() == currentTurnColor)
            {
                if (!getLegalMoves(c, r, board).empty())
                {
                    hasAnyLegalMoves = true;
                    break;
                }
            }
        }
        if (hasAnyLegalMoves) break;
    }

    if (!hasAnyLegalMoves)
    {
        gameEnded = true;

        bool isKingInCheck = CheckManager::isKingInCheck(currentTurnColor, board);

        if (isKingInCheck)
        {

            if (currentTurnColor == true) 
            {
                endReason = "CHECKMATE! BLACK WINS";
            }
            else 
            {
                endReason = "CHECKMATE! WHITE WINS";
            }
        }
        else
        {

            endReason = "STALEMATE (DRAW)";
        }
        return;
    }

    if (halfMoveClock >= 100)
    {
        gameEnded = true;
        endReason = "DRAW: 50 MOVES RULE";
        return;
    }

    std::string currentSnap = getBoardSnapshot();

    size_t currentHash = std::hash<std::string>{}(currentSnap);

    if (positionHistory[currentHash] >= 3)
    {
        gameEnded = true;
        endReason = "DRAW: 3-FOLD REPETITION";
        return;
    }
}