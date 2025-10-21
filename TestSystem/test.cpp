#include "test.h"

test::test() : category(""), name("") {}

test::test(const std::string& category, const std::string& name) : category(category), name(name) {}
