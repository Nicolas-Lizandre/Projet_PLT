
#include "GameOnline.h"
#include <boost/asio.hpp>
#include <boost/beast.hpp>
#include <boost/json.hpp>
#include <iostream>
#include <string>

namespace beast = boost::beast;
namespace http = beast::http;
namespace json = boost::json;
using tcp = boost::asio::ip::tcp;
using namespace std;
using namespace online;

#define HOST_ADDRESS "127.0.0.1"
#define PORT 8080

bool GameOnline::ConnectToServer() {
    boost::asio::io_context io;
    tcp::resolver resolver(io);
    beast::tcp_stream flux(io);
    try{
        flux.connect(resolver.resolve(HOST_ADDRESS, std::to_string(PORT)));
        std::cout << "Connected to server at " << HOST_ADDRESS << ":" << PORT << std::endl;
        return true;
    } catch (const std::exception& e) {
        std::cerr << "Error connecting to server: " << e.what() << std::endl;
    }
    return false;
}

