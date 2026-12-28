#pragma once
#include <stdexcept>
#include "List.hpp"


template <class T>
const T& find_from_end(const List<T>& list, int k) {
    if (k <= 0) {
        throw std::out_of_range("Invalid index");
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
        throw std::out_of_range("Invalid index");
    }

    return second->data;
}
