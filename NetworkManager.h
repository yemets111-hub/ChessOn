#pragma once
#include <SFML/Network.hpp>
#include "NetworkMove.h"
#include <string>
#include <vector>

class NetworkManager
{
public:
    bool startListening(unsigned short port);
    bool acceptClient();

    bool join(const sf::IpAddress& ip, unsigned short port);

    bool sendMove(const NetworkMove& move);
    bool receiveMove(NetworkMove& move);

    void setBlocking(bool b);

    void broadcastServer();
    void scanServers();

    std::vector<sf::IpAddress> foundServers;
    bool discoveryBound = false;
    sf::UdpSocket discoverySocket;
    unsigned short discoveryPort = 54001;

private:
    sf::TcpListener listener;
    sf::TcpSocket socket;
};