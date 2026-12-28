#include <iostream>
#include <stdexcept>
#include "List.hpp"
#include "Task3.hpp"

int main() {
    List<int> list;
    int n, x, k;

    std::cout << "Enter list size: ";
    std::cin >> n;

    std::cout << "Enter list elements: ";
    for (int i = 0; i < n; i++) {
        std::cin >> x;
        list.push_back(x);
    }

    std::cout << "List elements: ";
    for (int x : list) {
        std::cout << x << " ";
    }
    std::cout << std::endl;

    std::cout << "Enter k: ";
    std::cin >> k;

    try {
        std::cout << "Result: " << find_from_end(list, k) << std::endl;
    }
    catch (const std::out_of_range&) {
        std::cout << "Invalid index" << std::endl;
    }

    return 0;
}
