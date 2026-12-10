#include "AbstractService.h"

using namespace server;

AbstractService::AbstractService(std::string pattern) : pattern_(std::move(pattern)) {}

boost::beast::http::status AbstractService::get(boost::json::value&, std::optional<int>) const
{
    throw ServiceException(boost::beast::http::status::method_not_allowed, "GET not supported by " + pattern_);
}

boost::beast::http::status AbstractService::post(boost::json::value&, const boost::json::value&)
{
    throw ServiceException(boost::beast::http::status::method_not_allowed, "POST not supported by " + pattern_);
}

boost::beast::http::status AbstractService::patch(std::optional<int>, const boost::json::value&)
{
    throw ServiceException(boost::beast::http::status::method_not_allowed, "PATCH not supported by " + pattern_);
}

boost::beast::http::status AbstractService::remove(std::optional<int>)
{
    throw ServiceException(boost::beast::http::status::method_not_allowed, "DELETE not supported by " + pattern_);
}

AbstractService::~AbstractService() = default;

const std::string& AbstractService::getPattern() const
{
    return pattern_;
}
