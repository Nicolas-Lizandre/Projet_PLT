#include <ostream>
#include <stdexcept>
#include "ServiceException.h"

using namespace server;

ServiceException::ServiceException(boost::beast::http::status status, const std::string& msg)
    : std::runtime_error(msg), status_(status) {}

boost::beast::http::status ServiceException::status() const
{
    return status_;
}