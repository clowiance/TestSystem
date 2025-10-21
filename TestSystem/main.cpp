#include "testing_system.h"
#include <iostream>
#include "exceptions.h"

int main() {
    testing_system system;

    while (true) {
        std::cout << std::endl << "1. login" << std::endl << "2. register" << std::endl << "3. exit" << std::endl << "choice: ";
        int choice;
        std::cin >> choice;

        try {
            if (choice == 3) break;
            if (choice == 2) {
                system.register_user();
                continue;
            }
            if (choice == 1) {
                user* user = system.login();
                if (user->is_admin) {
                    system.admin_menu(user);
                }
                else {
                    system.user_menu(user);
                }
            }
        }
        catch (const exceptions& e) {
            std::cout << "error: " << e.what() << std::endl;
        }
    }

}