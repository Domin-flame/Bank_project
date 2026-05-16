#include "include/systeme/Menu.h"
#include <iostream>

int main() {
    std::cout << "--- BIENVENUE DANS VOTRE SYSTEME BANCAIRE ---\n" << std::endl;
    Menu menu;
    menu.executer();
    return 0;
}