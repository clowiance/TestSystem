#include "user.h"

user::user() : login(""), password_hash(""), is_admin(false) {}

user::user(const std::string& login, const std::string& password, bool admin)
    : login(login), password_hash(simple_hash(password)), is_admin(admin) {
}

user::user(const std::string& login, const std::string& password_hash, bool admin, bool already_hashed)
    : login(login), password_hash(password_hash), is_admin(admin) {
}

std::string user::simple_hash(const std::string& input) {
    std::string result = input;
    for (char& c : result) {
        c = c + 1;
    }

    return result;
}
