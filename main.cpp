#include <iostream>
#include "List.hpp"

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

    std::cout << "Enter k: ";
    std::cin >> k;

    try {
        int result = list.find_from_end(k);
        std::cout << "Result: " << result << std::endl;
    }
    catch (const std::out_of_range& e) {
        std::cout << e.what() << std::endl;
    }

    return 0;
}