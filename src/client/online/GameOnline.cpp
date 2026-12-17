#include <boost/asio.hpp>
#include <boost/beast.hpp>
#include <boost/json.hpp>
#include "GameOnline.h"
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

GameOnline::GameOnline() : resolver_(io_), flux_(io_) {}

bool GameOnline::ConnectToServer() {
    try{
        this->flux_.connect(this->resolver_.resolve(HOST_ADDRESS, std::to_string(PORT)));
        std::cout << "Connected to server at " << HOST_ADDRESS << ":" << PORT << std::endl;
        return true;
    } catch (const std::exception& e) {
        std::cerr << "Error connecting to server: " << e.what() << std::endl;
    }
    return false;
}

bool GameOnline::createGame() {
    if(!flux_.socket().is_open() && !this->ConnectToServer()) {
        std::cerr << "Not connected to server. Please retry." << std::endl;
        return false;
    }
    try{
        
        // Create a POST request to create a new game
        http::request<http::string_body> request{http::verb::post, "/game", 11};
        request.set(http::field::host, HOST_ADDRESS);
        request.set(http::field::user_agent, BOOST_BEAST_VERSION_STRING);

        // Send the request
        request.set(http::field::content_type, "application/json");
        request.body() = "{}";
        request.prepare_payload();
        http::write(flux_, request);

        // Receive the response
        beast::flat_buffer buffer;
        http::response<http::dynamic_body> response;
        http::read(flux_, buffer, response);

        if (response.result() == http::status::created) {
            std::cout << "Game created successfully." << std::endl;
            return true;
        } else {
            std::cerr << "Failed to create game. Status: " << response.result_int() << std::endl;
            return false;
        }
    } catch (const std::exception& e) {
        std::cerr << "Error creating game: " << e.what() << std::endl;
        this->flux_.socket().close();// Close the socket on error
    }
    return false;
}
