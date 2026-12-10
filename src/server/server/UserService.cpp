#include "UserService.h"
#include "UserDB.h"
using namespace server;
namespace http = boost::beast::http;
namespace json = boost::json;

namespace server {
    void tag_invoke(boost::json::value_from_tag, boost::json::value& jv, const User& u)
    {
        jv = {{"name", u.name}, {"age", u.age}};
    }
}

UserService::UserService(UserDB& userDB) : AbstractService("/user"), userDB_(userDB) {}

http::status UserService::get(json::value& out, std::optional<int> id) const
{
    // Done Question 6 
    // TODO (et Question 13 pour GET /user)
    (void)out; (void)id;
    
    if(id == std::nullopt){
        json::array list_users_JSON;
        auto list_users = userDB_.getUsers();
        for(const auto& [userId, user]: list_users){
            json::value item = json::value_from(user);
            item.as_object()["id"]=userId;
            list_users_JSON.push_back(item);
        }
        out = std::move(list_users_JSON);
        return http::status::ok;
    }

    const User *user_found = userDB_.getUser(*id);
    if(user_found == nullptr){
        return http::status::not_found;
    } else {
        out = json::value_from(*user_found);
        return http::status::ok;
    }
}

http::status UserService::post(json::value& out, const json::value& in)
{
    // TODO Question 8
    (void)out; (void)in;
    if(!in.is_object()){
        throw ServiceException(http::status::bad_request, "POST body should be a JSON");
    }
    json::object body = in.as_object();
    json::value* name = body.if_contains("name");
    json::value* age = body.if_contains("age");

    if (name == nullptr || !name->is_string() || name->as_string().empty() ){
        throw ServiceException(http::status::bad_request, "Name is not recognized in Body");
    }
    if(age == nullptr || !age->is_int64()){
        throw ServiceException(http::status::bad_request, "Age is not recognized in POST BODY");
    }
    if(age->as_int64() < 1 || age->as_int64() > 150){
        throw ServiceException(http::status::bad_request, "Age is out of bound!");
    }
    User new_user;
    new_user.age = age->as_int64();
    new_user.name = name->as_string();
    int id = userDB_.addUser(new_user);

    out = json::object{{"id", id}};
    return http::status::created;

}

http::status UserService::patch(std::optional<int> id, const json::value& in)
{
    // TODO Question 10
    (void)id; (void)in;
    if (id == std::nullopt){
        throw ServiceException(http::status::method_not_allowed, "No id found for patch");
    }
    const User* user_to_update;
    user_to_update = userDB_.getUser(*id);
    if(user_to_update == nullptr){
        throw ServiceException(http::status::not_found, "Unknown user");
    }
    if(!in.is_object()){
        throw ServiceException(http::status::bad_request, "Body in patch must be a JSON object");
    }
    User copy = *user_to_update;
    for(const auto& [key, value]: in.as_object()){
        if(key == "name"){
            if(!value.is_string() || value.as_string().empty()){
                throw ServiceException(http::status::bad_request, "Invalid name");
            }
            copy.name = value.as_string();
        }else if (key == "age") {
            if (!value.is_int64() || value.as_int64() < 0 || value.as_int64() > 150) {
                throw ServiceException(http::status::bad_request, "Invalid age");
            }
            copy.age = value.as_int64();
        } else {
            throw ServiceException(http::status::bad_request, "Unknown field");
        }
    }
    if(!userDB_.setUser(*id, copy)){
        throw ServiceException(http::status::not_found,"No user found for this id !");
    };
    return http::status::no_content;
}

http::status UserService::remove(std::optional<int> id)
{
    // TODO Question 12
    (void)id;
    if(id == std::nullopt){
        throw ServiceException(http::status::method_not_allowed, "No id found for DELETE");
    }
    if(!userDB_.removeUser(*id)){
        throw ServiceException(http::status::not_found, "Unknown id");
    }
    return http::status::no_content;
}
