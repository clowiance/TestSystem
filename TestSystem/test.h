#include <string>
#include <vector>

struct question {
    std::string text;
    std::vector<std::string> options;
    int correct_answer;
};

class test {
public:
    std::string category;
    std::string name;
    std::vector<question> questions;

    test();
    test(const std::string& category, const std::string& name);
};
