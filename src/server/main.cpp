#include <boost/asio.hpp>
#include <boost/beast/http.hpp>
#include <iostream>

int main()
{
    boost::asio::io_context ioc;
    std::cout << "Boost.Beast OK" << std::endl;
    return 0;
}