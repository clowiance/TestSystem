#include <string>
#include <vector>
#include "test_result.h"

class user {
public:
    std::string login;
    std::string password_hash;
    bool is_admin;
    std::vector<test_result> results;

    user();
    user(const std::string& login, const std::string& password, bool admin = false);
    user(const std::string& login, const std::string& password_hash, bool admin, bool already_hashed);
    static std::string simple_hash(const std::string& input);
};
