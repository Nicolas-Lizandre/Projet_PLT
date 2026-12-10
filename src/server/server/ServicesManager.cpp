#include "ServicesManager.h"

#include <charconv>
#include <optional>
#include <utility>
using namespace server;
namespace http = boost::beast::http;
namespace json = boost::json;

void ServicesManager::registerService(std::unique_ptr<AbstractService> service)
{
    // Done Question 3
    (void)service;
    services_.push_back(std::move(service));
}

AbstractService* ServicesManager::findService(std::string_view url) const
{
    // Done Question 3
    (void)url;
    for(const auto& service : services_){
        std::string_view pattern = service->getPattern();
        if(url.starts_with(pattern)){
            std::string_view remain = url;
            remain.remove_prefix(pattern.size());
            if(remain.empty()|| remain.starts_with("/") ||remain.starts_with("?")){
                return service.get();
            }
        }
    }
    return nullptr;
}
/*
Decodage de l'identifiant */
static std::optional<int> decodeId(std::string_view remain)
{
    if (remain.empty() || remain == "/") {
        return std::nullopt;
    }
    remain.remove_prefix(1);
    int value = 0;
    auto [ptr, ec] = std::from_chars(remain.data(), remain.data() + remain.size(), value);
    if (ec != std::errc{} || ptr != remain.data() + remain.size()) {
        throw ServiceException(http::status::bad_request, "Invalid id");
    }
    return value;
}

http::status ServicesManager::queryService(std::string& out, const std::string& in,
                                           std::string_view url, http::verb method)
{
    // TODO Questions 
    //Done Questions 1, 3, 4,  5, 7, 9, 11

    (void)out; (void)in; (void)url; (void)method;
    AbstractService* service = findService(url);
    if(service == nullptr){
        throw ServiceException(http::status::not_found, "Wrong_verb_or_url!");
    } 

    std::string_view remain = url;
    remain.remove_prefix(service->getPattern().size());
    std::optional<int> id = -1;
    id = decodeId(remain);
    json::value result;
    switch (method){
        case http::verb::get:{
            http::status status = service->get(result, id);
            out = json::serialize(result);
            return status;
        }
        case http::verb::post:{
            boost::system::error_code code_error;
            json::value body;

            if(id != std::nullopt){
                throw ServiceException(http::status::method_not_allowed, "Can't overwrite an user with post");
            }
            
            body = json::parse(in, code_error);
            if(code_error){
                throw ServiceException(http::status::bad_request, "Invalid JSON syntax : invalid or missing body");
            }
            http::status status = service->post(result, body);
            out = json::serialize(result);
            return status;
        }
        case http::verb::patch:{
            
            boost::system::error_code code_error;
            json::value body = json::parse(in, code_error);
            if(code_error){
                throw ServiceException(http::status::bad_request, "No body found in patch");
            }
            return service->patch(id, body);
        }
        case http::verb::delete_:{
            
            return service->remove(id);
        }
            
        default:
            throw ServiceException(http::status::not_implemented, "Not yet");
        }
}
