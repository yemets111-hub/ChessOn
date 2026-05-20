#include "NetworkManager.h"



bool NetworkManager::startListening(unsigned short port)
{
    listener.setBlocking(false);

    return listener.listen(port)
        == sf::Socket::Status::Done;
}

bool NetworkManager::acceptClient()
{
    return listener.accept(socket) == sf::Socket::Status::Done;
}

bool NetworkManager::join(const sf::IpAddress& ip, unsigned short port)
{
    return socket.connect(ip, port)
        == sf::Socket::Status::Done;
}

bool NetworkManager::sendMove(const NetworkMove& move)
{
    sf::Packet packet;
    packet << move.startX << move.startY << move.endX << move.endY;

    return socket.send(packet) == sf::Socket::Status::Done;
}

bool NetworkManager::receiveMove(NetworkMove& move)
{
    sf::Packet packet;

    if (socket.receive(packet) != sf::Socket::Status::Done)
        return false;

    packet >> move.startX >> move.startY >> move.endX >> move.endY;
    return true;
}

void NetworkManager::setBlocking(bool b)
{
    socket.setBlocking(b);
}
void NetworkManager::broadcastServer()
{
    static sf::UdpSocket udpSendSocket;
    static bool initialized = false;
    if (!initialized) {
        udpSendSocket.setBlocking(false);
        initialized = true;
    }

    sf::Packet packet;
    packet << std::string("CHESS_SERVER:54000");

    udpSendSocket.send(packet, sf::IpAddress::Broadcast, discoveryPort);

    udpSendSocket.send(packet, sf::IpAddress::LocalHost, discoveryPort);
}

void NetworkManager::scanServers()
{
    if (!discoveryBound)
    {
        if (discoverySocket.bind(discoveryPort) == sf::Socket::Status::Done)
        {
            discoverySocket.setBlocking(false);
            discoveryBound = true;
        }
        else
        {
            return; 
        }
    }

    sf::Packet packet;
    std::optional<sf::IpAddress> sender;
    unsigned short port = 0;

    auto status = discoverySocket.receive(packet, sender, port);

    if (status == sf::Socket::Status::Done && sender.has_value())
    {
        std::string msg;
        packet >> msg;

        if (msg.find("CHESS_SERVER") != std::string::npos)
        {
            bool alreadyExists = false;
            for (const auto& ip : foundServers)
            {
                if (ip == sender.value())
                {
                    alreadyExists = true;
                    break;
                }
            }

            if (!alreadyExists)
            {
                foundServers.push_back(sender.value());
            }
        }
    }
}