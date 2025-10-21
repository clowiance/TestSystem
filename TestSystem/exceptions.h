#include <string>

class exceptions {
private:
    std::string message;

public:
    exceptions(const std::string& msg) : message(msg) {}
    const std::string& what() const {
        return message;
    }
};

class invalid_credentials_exception : public exceptions {
public:
    invalid_credentials_exception() : exceptions("invalid login or password") {}
};

class user_exists_exception : public exceptions {
public:
    user_exists_exception() : exceptions("user already exists") {}
};

class access_denied_exception : public exceptions {
public:
    access_denied_exception() : exceptions("access denied") {}
};
