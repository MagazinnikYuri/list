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

    std::cout << "List elements: ";
    for (int x : list) {
        std::cout << x << " ";
    }
    std::cout << std::endl;

    std::cout << "Enter k: ";
    std::cin >> k;

    if (k <= 0) {
        std::cout << "Invalid index" << std::endl;
        return 0;
    }

    auto first = list.get_head();
    auto second = list.get_head();

    int i = 0;

    while (first != nullptr) {
        if (i >= k) {
            second = second->next;
        }

        first = first->next;
        i++;
    }

    if (i < k) {
        std::cout << "Invalid index" << std::endl;
        return 0;
    }

    std::cout << "Result: " << second->data << std::endl;

    return 0;
}