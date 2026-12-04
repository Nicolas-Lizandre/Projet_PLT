#include "UserService.h"

#include <iostream>

UserService::UserService(UserDB& userDB) : AbstractService("/user"), userDB_(userDB) {}

http::status UserService::get(json::value& out, std::optional<int> id) const
{
    //Case id given
    std::cout << "try" << id.value()<< std::endl;

    if (id.has_value()) {
        if (userDB_.getUser(id.value()) != nullptr) {
            out = json::value_from(*userDB_.getUser(id.value()));
            std::cout << "try" << std::endl;
        }
        else {
            return http::status::not_found;
        }
    }
    //Case : no id given
    else {
        out = json::value_from(userDB_.getUsers());
    }
    return http::status::ok;
}

http::status UserService::post(json::value& out, const json::value& in) {
    std::string objt ="";

    if(in.is_object()) {
        json::object obj = in.as_object();
        if(obj.if_contains("name") && obj.if_contains("age")) {
            if(obj["name"].is_string() && obj["age"].is_int64()) {
                if(obj["name"].as_string() != "" && obj["age"].as_int64() >= 0 && obj["age"].as_int64() <= 150) {
                    out = userDB_.addUser({obj["name"].as_string().c_str(), static_cast<int>(obj["age"].as_int64())});
                    objt = json::serialize(out);
                    std::cout << userDB_.getUser(stoi(objt))->age << std::endl;
                    std::cout << userDB_.getUser(stoi(objt))->name << std::endl;

                    return http::status::created;
                }
            }
        }
    }
    return http::status::bad_request;
}

http::status UserService::patch(std::optional<int> id, const json::value& in)
{
    if(!id.has_value()) {
        return http::status::method_not_allowed;
    }
    bool exists = userDB_.getUser(id.value());
    if (!exists) {
        return http::status::not_found;
    }
    if (!in.is_object())
    {
        return http::status::bad_request;
    }

    json::object obj = in.as_object();
    for (auto& [cle, valeur] : obj){
        if (cle == "name") {
            if(valeur.is_string() && valeur!= "") {
                userDB_.setUser(id.value(),{valeur.as_string().c_str(),userDB_.getUser(id.value())->age});
            } else {
                return http::status::bad_request;
            }
        }
        if (cle == "age") {
            if(valeur.is_int64() && obj["age"].as_int64() >= 0 && obj["age"].as_int64() <= 150) {
                userDB_.setUser(id.value(),{userDB_.getUser(id.value())->name,static_cast<int>(valeur.as_int64())});
            } else {
                return http::status::bad_request;
            }

        }
    }
    return http::status::no_content;
}

http::status UserService::remove(std::optional<int> id){

    if(!id.has_value()) {
        return http::status::method_not_allowed;
    }

    bool exists = userDB_.getUser(id.value());
    if (!exists) {
        return http::status::not_found;
    }
    userDB_.removeUser(id.value());

    return http::status::no_content;

}
