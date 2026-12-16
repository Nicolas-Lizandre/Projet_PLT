#include "server/HttpServer.h"
#include "server/ServicesManager.h"
#include "server/UserDB.h"
#include "server/UserService.h"
#include "server/GameService.h"

#include <cstdlib>
#include <iostream>
#include <memory>
#include <string>
using namespace server;

int main(int argc, char* argv[])
{
    // Usage : ./server [port] [adresse]
    unsigned short port = 8080;
    if (argc > 1)
        port = static_cast<unsigned short>(std::atoi(argv[1]));

    std::string address = "127.0.0.1";
    if (argc > 2)
        address = argv[2];

    UserDB userDB;
    userDB.addUser({"Paul", 23});                // id 1

    ServicesManager manager;
    // Done Question 6 : enregistrer une instance de UserService
    manager.registerService(std::make_unique<UserService>(userDB));
    manager.registerService(std::make_unique<GameService>());

    try {
        HttpServer server(manager, address, port);
        server.run();
    }
    catch (const std::exception& e) {
        std::cerr << "Erreur : " << e.what() << std::endl;
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
