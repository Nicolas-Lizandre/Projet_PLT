#include "ServicesManager.h"

#include <charconv>
#include <iostream>
#include <optional>
#include <utility>
#include <boost/type_traits/is_unsigned.hpp>

void ServicesManager::registerService(std::unique_ptr<AbstractService> service)
{
    services_.emplace_back(std::move(service));

}

AbstractService* ServicesManager::findService(std::string_view url) const
{
    for (const auto& service : services_) {
        if(url.starts_with(service->getPattern())) {
            return service.get();
        }
    }
    return nullptr;
}

http::status ServicesManager::queryService(std::string& out, const std::string& in,
                                           std::string_view url, http::verb method)
{
    //-------------GET
    //Verification of id presence
    std::optional<int> id;
    int id_parsed = 0;
    constexpr std::string_view prefix = "/user/"; //if no prefix => no concern

    if (url.starts_with(prefix) && url != prefix) {

        auto [ptr, ec] = std::from_chars(
            url.data() + prefix.size(),
            url.data() + url.size(),
            id_parsed
        );

        if (ec == std::errc{} && ptr == url.data() + url.size()) {
            id = id_parsed;
        }
        else {
            std::cout << std::to_string(static_cast<int>(ec)) << std::endl;

            return http::status::not_found;
        }
    }





    json::value obj;
    http::status status;
    boost::system::error_code error_code;
    json::value in_parsed;

    AbstractService* service= findService(url);
    in_parsed = json::parse(in, error_code);


    if (service != nullptr) {
        switch (method) {
            case http::verb::get:
                    service->get(obj,id);
                    out = json::serialize(obj);
                return http::status::ok;
            break;
            case http::verb::post:
                //Parsing of potential instructions
                    if (error_code) { return  http::status::bad_request; }
                    status = service->post(obj,in_parsed);
                    out = json::serialize(obj);
                return status;
            break;
            case http::verb::put:
                return http::status::not_implemented;
            break;
            case http::verb::patch:
                //Parsing of potential instructions
                    if (error_code) { return  http::status::bad_request; }
                    status = service->patch(id,in_parsed);
                    out = json::serialize(obj);
                return status;
            break;
            case http::verb::delete_:
                    status = service->remove(id);
                return status;
            break;

        }

    }
    else {
        throw ServiceException(http::status::not_found, "Not found");
    }
    return http::status::not_implemented;

}
