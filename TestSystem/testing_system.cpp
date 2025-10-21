#include "testing_system.h"
#include <iostream>
#include <fstream>
#include "exceptions.h"

int string_to_int(const std::string& str) {
    int result = 0;
    for (char c : str) {
        if (c < '0' || c > '9') return 0;
        result = result * 10 + (c - '0');
    }

    return result;
}

void testing_system::save_users() {
    std::ofstream file("users.txt");
    for (const auto& pair : users.get_all()) {
        file << pair.key << " "
            << pair.value.password_hash << " "
            << pair.value.is_admin << std::endl;
    }

    file.close();
}

void testing_system::load_users() {
    std::ifstream file("users.txt");
    if (!file) return;

    std::string login, password_hash;
    bool is_admin;
    while (file >> login >> password_hash >> is_admin) {
        users.insert(login, user(login, password_hash, is_admin, true));
    }

    file.close();
}

void testing_system::save_tests() {
    for (const auto& category : tests.get_all()) {
        for (const auto& test : category.value.get_all()) {
            std::string filename = category.key + "_" + test.key + ".txt";
            std::ofstream file(filename);
            for (const auto& q : test.value.questions) {
                file << q.text << std::endl;
                for (const auto& opt : q.options) {
                    file << opt << std::endl;
                }
                file << q.correct_answer << std::endl;
            }
            file.close();
        }
    }

}

void testing_system::load_tests() {
    std::string categories[] = { "math" };
    std::string test_names[] = { "discrete_math", "math_analysis" };

    for (const auto& category : categories) {
        for (const auto& test_name : test_names) {
            std::string filename = category + "_" + test_name + ".txt";
            std::ifstream file(filename);
            if (!file) continue;

            test new_test(category, test_name);
            std::string line;
            while (std::getline(file, line)) {
                question q;
                q.text = line;
                for (int i = 0; i < 4; ++i) {
                    std::getline(file, line);
                    q.options.push_back(line);
                }
                std::getline(file, line);
                q.correct_answer = string_to_int(line);
                new_test.questions.push_back(q);
            }

            pair<test> test_map = tests.find(category) ? *tests.find(category) : pair<test>();
            test_map.insert(test_name, new_test);
            tests.insert(category, test_map);

            file.close();
        }
    }
}

void testing_system::save_results() {
    std::ofstream file("results.txt");
    for (const auto& pair : users.get_all()) {
        for (const auto& result : pair.value.results) {
            file << pair.key << " "
                << result.category << " "
                << result.test_name << " "
                << result.total_questions << " "
                << result.correct_answers << " "
                << result.percentage << " "
                << result.grade << std::endl;
        }
    }

    file.close();
}

void testing_system::load_results() {
    std::ifstream file("results.txt");
    if (!file) return;

    std::string login, category, test_name;
    int total, correct, grade;
    double percentage;
    while (file >> login >> category >> test_name >> total >> correct >> percentage >> grade) {
        test_result result;
        result.category = category;
        result.test_name = test_name;
        result.total_questions = total;
        result.correct_answers = correct;
        result.percentage = percentage;
        result.grade = grade;
        user* user_ptr = users.find(login);
        if (user_ptr) {
            user modified_user = *user_ptr;
            modified_user.results.push_back(result);
            users.insert(login, modified_user);
        }
    }

    file.close();
}

int testing_system::calculate_grade(double percentage) {
    if (percentage >= 95) return 12;
    if (percentage >= 90) return 11;
    if (percentage >= 85) return 10;
    if (percentage >= 80) return 9;
    if (percentage >= 75) return 8;
    if (percentage >= 70) return 7;
    if (percentage >= 65) return 6;
    if (percentage >= 60) return 5;
    if (percentage >= 55) return 4;
    if (percentage >= 50) return 3;
    if (percentage >= 45) return 2;

    return 1;
}

testing_system::testing_system() {
    load_users();
    load_tests();
    load_results();
    if (users.get_all().empty()) {
        std::string login, password;
        std::cout << "creating administrator" << std::endl << "login: ";
        std::cin >> login;
        std::cout << "password: ";
        std::cin >> password;
        users.insert(login, user(login, password, true));
        admin = users.find(login);
        save_users();
    }
    else {
        for (auto& pair : users.get_all()) {
            if (pair.value.is_admin) {
                user temp = pair.value;
                users.insert(pair.key, temp);
                admin = users.find(pair.key);
                break;
            }
        }
    }

}

user* testing_system::login() {
    std::string login, password;
    std::cout << "login: ";
    std::cin >> login;
    std::cout << "password: ";
    std::cin >> password;

    user* user_ptr = users.find(login);
    if (!user_ptr || user_ptr->password_hash != user::simple_hash(password)) {
        throw invalid_credentials_exception();
    }
    return user_ptr;
}

void testing_system::register_user() {
    std::string login, password;
    std::cout << "new login: ";
    std::cin >> login;
    if (users.find(login)) {
        throw user_exists_exception();
    }
    std::cout << "password: ";
    std::cin >> password;
    users.insert(login, user(login, password));
    save_users();
}

void testing_system::change_admin_credentials(user* user_ptr) {
    if (!user_ptr->is_admin) throw access_denied_exception();

    std::string new_login, new_password;
    std::cout << "new admin login: ";
    std::cin >> new_login;
    std::cout << "new admin password: ";
    std::cin >> new_password;

    if (users.find(new_login) && new_login != user_ptr->login) {
        throw user_exists_exception();
    }

    users.erase(user_ptr->login);
    user_ptr->login = new_login;
    user_ptr->password_hash = user::simple_hash(new_password);
    users.insert(new_login, *user_ptr);
    save_users();
}

void testing_system::manage_users(user* admin) {
    if (!admin->is_admin) throw access_denied_exception();

    while (true) {
        std::cout << std::endl << "1. create user" << std::endl << "2. delete user" << std::endl << "3. modify user" << std::endl << "4. back" << std::endl << "choice: ";
        int choice;
        std::cin >> choice;

        if (choice == 4) break;

        if (choice == 1) {
            try {
                register_user();
                std::cout << "user created" << std::endl;
            }
            catch (const exceptions& e) {
                std::cout << e.what() << std::endl;
            }
        }
        else if (choice == 2) {
            std::string login;
            std::cout << "login to delete: ";
            std::cin >> login;
            if (login == admin->login) {
                std::cout << "cannot delete administrator" << std::endl;
                continue;
            }
            if (users.erase(login)) {
                save_users();
                std::cout << "user deleted" << std::endl;
            }
            else {
                std::cout << "user not found" << std::endl;
            }
        }
        else if (choice == 3) {
            std::string login, new_password;
            std::cout << "login to modify: ";
            std::cin >> login;
            user* user_ptr = users.find(login);
            if (!user_ptr) {
                std::cout << "user not found" << std::endl;
                continue;
            }
            std::cout << "new password: ";
            std::cin >> new_password;
            user modified_user = *user_ptr;
            modified_user.password_hash = user::simple_hash(new_password);
            users.insert(login, modified_user);
            save_users();
            std::cout << "password changed" << std::endl;
        }
    }
}

void testing_system::add_question(user* admin) {
    if (!admin->is_admin) throw access_denied_exception();

    std::string category, test_name;
    std::cout << "category: ";
    std::cin.ignore();
    std::getline(std::cin, category);
    std::cout << "test name: ";
    std::getline(std::cin, test_name);

    pair<test> test_map = tests.find(category) ? *tests.find(category) : pair<test>();
    test* test_ptr = test_map.find(test_name);
    if (!test_ptr) {
        test new_test(category, test_name);
        test_map.insert(test_name, new_test);
        test_ptr = test_map.find(test_name);
    }
    test_ptr->category = category;
    test_ptr->name = test_name;

    question q;
    std::cout << "question text: ";
    std::getline(std::cin, q.text);
    std::cout << "enter 4 answer options:" << std::endl;
    for (int i = 0; i < 4; ++i) {
        std::string option;
        std::cout << "option " << i + 1 << ": ";
        std::getline(std::cin, option);
        q.options.push_back(option);
    }
    std::cout << "correct answer number (1-4): ";
    std::cin >> q.correct_answer;
    q.correct_answer--;

    test_ptr->questions.push_back(q);
    tests.insert(category, test_map);
    save_tests();
    std::cout << "question added" << std::endl;
}

void testing_system::view_statistics(user* admin) {
    if (!admin->is_admin) throw access_denied_exception();

    std::cout << std::endl << "1. by categories" << std::endl << "2. by tests" << std::endl << "3. by users" << std::endl << "4. export to file" << std::endl << "5. back" << std::endl << "choice: ";
    int choice;
    std::cin >> choice;

    if (choice == 5) return;

    if (choice == 1) {
        for (const auto& cat : tests.get_all()) {
            std::cout << "category: " << cat.key << std::endl;
            for (const auto& test : cat.value.get_all()) {
                int total = 0, correct = 0, count = 0;
                for (const auto& user : users.get_all()) {
                    for (const auto& result : user.value.results) {
                        if (result.category == cat.key && result.test_name == test.key) {
                            total += result.total_questions;
                            correct += result.correct_answers;
                            count++;
                        }
                    }
                }
                if (count > 0) {
                    std::cout << "  test: " << test.key << " average %: "
                        << (double)correct / total * 100 << std::endl;
                }
            }
        }
    }
    else if (choice == 2) {
        std::string category, test_name;
        std::cout << "category: ";
        std::cin.ignore();
        std::getline(std::cin, category);
        std::cout << "test: ";
        std::getline(std::cin, test_name);
        pair<test>* test_map = tests.find(category);
        if (test_map && test_map->find(test_name)) {
            for (const auto& user : users.get_all()) {
                for (const auto& result : user.value.results) {
                    if (result.category == category && result.test_name == test_name) {
                        std::cout << "user: " << user.key
                            << " grade: " << result.grade
                            << " %: " << result.percentage << std::endl;
                    }
                }
            }
        }
        else {
            std::cout << "test not found" << std::endl;
        }
    }
    else if (choice == 3) {
        std::string login;
        std::cout << "user login: ";
        std::cin >> login;
        user* user_ptr = users.find(login);
        if (user_ptr) {
            for (const auto& result : user_ptr->results) {
                std::cout << result.category << " - " << result.test_name
                    << ": grade " << result.grade
                    << ", %: " << result.percentage << std::endl;
            }
        }
        else {
            std::cout << "user not found" << std::endl;
        }
    }
    else if (choice == 4) {
        std::ofstream file("stats.txt");
        for (const auto& user : users.get_all()) {
            file << "user: " << user.key << std::endl;
            for (const auto& result : user.value.results) {
                file << "  " << result.category << " - " << result.test_name
                    << ": grade " << result.grade
                    << ", %: " << result.percentage << std::endl;
            }
        }
        file.close();
        std::cout << "statistics saved to stats.txt" << std::endl;
    }

    view_statistics(admin);
}

void testing_system::take_test(user* user_ptr, const std::string& category, const std::string& test_name, int start_question) {
    pair<test>* test_map = tests.find(category);
    if (!test_map || !test_map->find(test_name)) {
        std::cout << "test not found" << std::endl;
        return;
    }

    test& test_ref = *test_map->find(test_name);
    int correct = 0;
    for (size_t i = start_question; i < test_ref.questions.size(); ++i) {
        std::cout << std::endl << "question " << i + 1 << ": " << test_ref.questions[i].text << std::endl;
        for (size_t j = 0; j < test_ref.questions[i].options.size(); ++j) {
            std::cout << j + 1 << ". " << test_ref.questions[i].options[j] << std::endl;
        }
        std::cout << "answer (1-4, 0 to pause): ";
        int answer;
        std::cin >> answer;

        if (answer == 0) {
            paused_tests.insert(user_ptr->login, { category + "_" + test_name, static_cast<int>(i) });
            std::cout << "test paused" << std::endl;
            return;
        }

        if (answer - 1 == test_ref.questions[i].correct_answer) {
            correct++;
        }
    }

    double percentage = (double)correct / test_ref.questions.size() * 100;
    int grade = calculate_grade(percentage);

    test_result result;
    result.category = category;
    result.test_name = test_name;
    result.total_questions = test_ref.questions.size();
    result.correct_answers = correct;
    result.percentage = percentage;
    result.grade = grade;

    user modified_user = *user_ptr;
    modified_user.results.push_back(result);
    users.insert(user_ptr->login, modified_user);
    save_results();

    std::cout << std::endl << "results:" << std::endl;
    std::cout << "correct answers: " << correct << "/" << test_ref.questions.size() << std::endl;
    std::cout << "percentage: " << percentage << "%" << std::endl;
    std::cout << "grade: " << grade << std::endl;

    paused_tests.erase(user_ptr->login);
}

void testing_system::view_results(user* user_ptr) {
    for (const auto& result : user_ptr->results) {
        std::cout << result.category << " - " << result.test_name
            << ": grade " << result.grade
            << ", %: " << result.percentage << std::endl;
    }
}

void testing_system::user_menu(user* user_ptr) {
    while (true) {
        std::cout << std::endl << "1. view results" << std::endl << "2. take test" << std::endl << "3. continue test" << std::endl << "4. exit" << std::endl << "choice: ";
        int choice;
        std::cin >> choice;

        if (choice == 4) break;

        if (choice == 1) {
            view_results(user_ptr);
        }
        else if (choice == 2) {
            std::string category, test_name;
            std::cout << "category: ";
            std::cin.ignore();
            std::getline(std::cin, category);
            std::cout << "test: ";
            std::getline(std::cin, test_name);
            take_test(user_ptr, category, test_name);
        }
        else if (choice == 3) {
            std::pair<std::string, int>* paused = paused_tests.find(user_ptr->login);
            if (paused) {
                size_t pos = paused->first.find("_");
                std::string category = paused->first.substr(0, pos);
                std::string test_name = paused->first.substr(pos + 1);
                take_test(user_ptr, category, test_name, paused->second);
            }
            else {
                std::cout << "no paused tests" << std::endl;
            }
        }
    }
}

void testing_system::admin_menu(user* admin) {
    while (true) {
        std::cout << std::endl << "1. manage users" << std::endl << "2. add question" << std::endl << "3. view statistics" << std::endl << "4. change login/password" << std::endl << "5. exit" << std::endl << "choice: ";
        int choice;
        std::cin >> choice;

        try {
            if (choice == 5) break;
            if (choice == 1) manage_users(admin);
            else if (choice == 2) add_question(admin);
            else if (choice == 3) view_statistics(admin);
            else if (choice == 4) change_admin_credentials(admin);
        }
        catch (const exceptions& e) {
            std::cout << "error: " << e.what() << std::endl;
        }
    }

}
