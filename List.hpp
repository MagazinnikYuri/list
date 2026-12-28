#pragma once
#include <stdexcept>

template <class T>
class List {
	struct Node {
		T data;
		Node* next;

		Node(const T& x) : data(x), next(nullptr) {}
	};

	Node* head;
	Node* tail;
	size_t size;
public:
	List() : head(nullptr), tail(nullptr), size(0) {}

	bool empty() const {
		return size == 0;
	}

	size_t get_size() const {
		return size;
	}

	List(const List& other) : List() {
		const Node* node = other.head;

		while (node != nullptr) {
			push_back(node->data);
			node = node->next;
		}
	}

	List(List&& other) noexcept
		: head(other.head), tail(other.tail), size(other.size) {
		other.head = nullptr;
		other.tail = nullptr;
		other.size = 0;
	}

	List& operator=(const List& other) {
		if (this == &other) return *this;

		clear();

		const Node* node = other.head;

		while (node != nullptr) {
			push_back(node->data);
			node = node->next;
		}

		return *this;
	}

	List& operator=(List&& other) noexcept {
		if (this == &other)
			return *this;

		clear();

		head = other.head;
		tail = other.tail;
		size = other.size;

		other.head = nullptr;
		other.tail = nullptr;
		other.size = 0;

		return *this;
	}

	~List() {
		clear();
	}

	void push_front(const T& x) {
		Node* node = new Node(x);
		node->next = head;
		head = node;

		if (empty()) {
			tail = node;
		}
		size++;
	}

	void push_back(const T& x) {
		Node* node = new Node(x);

		if (empty()) {
			head = node;
		}
		else {
			tail->next = node;
		}
		tail = node;
		size++;
	}

	void pop_front() {
		if (empty()) {
			throw std::out_of_range("List is empty");
		}

		Node* node = head;
		head = head->next;
		delete node;
		size--;

		if (empty()) {
			tail = nullptr;
		}
	}

	void pop_back() {
		if (empty()) {
			throw std::out_of_range("List is empty");
		}

		if (size == 1) {
			pop_front();
			return;
		}

		Node* node = head;

		while (node->next != tail) {
			node = node->next;
		}

		delete tail;
		tail = node;
		tail->next = nullptr;
		size--;
	}

	void clear() {
		while (head != nullptr) {
			Node* node = head;
			head = head->next;
			delete node;
		}

		tail = nullptr;
		size = 0;
	}

	T& front() {
		if (empty()) {
			throw std::out_of_range("List is empty");
		}
		return head->data;
	}

	const T& front() const {
		if (empty()) {
			throw std::out_of_range("List is empty");
		}
		return head->data;
	}

	T& back() {
		if (empty()) {
			throw std::out_of_range("List is empty");
		}
		return tail->data;
	}

	const T& back() const {
		if (empty()) {
			throw std::out_of_range("List is empty");
		}
		return tail->data;
	}

	void insert(size_t ind, const T& x) {
		if (ind > size) {
			throw std::out_of_range("Invalid index");
		}

		if (ind == 0) {
			push_front(x);
			return;
		}

		if (ind == size) {
			push_back(x);
			return;
		}

		Node* node = head;

		for (size_t i = 0; i < ind - 1; i++) {
			node = node->next;
		}

		Node* new_node = new Node(x);
		new_node->next = node->next;
		node->next = new_node;
		size++;
	}

	void erase(size_t ind) {
		if (ind >= size) {
			throw std::out_of_range("Invalid index");
		}

		if (ind == 0) {
			pop_front();
			return;
		}

		if (ind == size - 1) {
			pop_back();
			return;
		}

		Node* node = head;

		for (size_t i = 0; i < ind - 1; i++) {
			node = node->next;
		}

		Node* del_node = node->next;
		node->next = del_node->next;
		delete del_node;
		size--;
	}

	T& operator[](size_t ind) {
		if (ind >= size) {
			throw std::out_of_range("Invalid index");
		}

		Node* node = head;

		for (size_t i = 0; i < ind; i++) {
			node = node->next;
		}

		return node->data;
	}

	const T& operator[](size_t ind) const {
		if (ind >= size) {
			throw std::out_of_range("Invalid index");
		}

		const Node* node = head;

		for (size_t i = 0; i < ind; i++) {
			node = node->next;
		}

		return node->data;
	}
	
	const Node* get_head() const {
		return head;
	}


	class Iterator {
		Node* current;

	public:
		Iterator(Node* node) : current(node) {}

		T& operator*() {
			return current->data;
		}

		Iterator& operator++() {
			current = current->next;
			return *this;
		}

		bool operator!=(const Iterator& other) {
			return current != other.current;
		}
	};

	Iterator begin() {
		return Iterator(head);
	}

	Iterator end() {
		return Iterator(nullptr);
	}
};
