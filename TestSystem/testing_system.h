#include <string>
#include <vector>
#include "user.h"
#include "test.h"
#include "pair.h"

class testing_system {
private:
    pair<user> users;
    pair<pair<test>> tests;
    pair<std::pair<std::string, int>> paused_tests;
    user* admin;

public:
    testing_system();
    user* login();
    void register_user();
    void change_admin_credentials(user* user);
    void manage_users(user* admin);
    void add_question(user* admin);
    void view_statistics(user* admin);
    void take_test(user* user, const std::string& category, const std::string& test_name, int start_question = 0);
    void view_results(user* user);
    void user_menu(user* user);
    void admin_menu(user* admin);

private:
    void save_users();
    void load_users();
    void save_tests();
    void load_tests();
    void save_results();
    void load_results();
    int calculate_grade(double percentage);
};
