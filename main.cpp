#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <memory>

// A simple linked list node
template <typename T>
struct Node {
    T data;
    std::unique_ptr<Node<T>> next;

    Node(T val) : data(std::move(val)), next(nullptr) {}
};

// Stack implementation using linked list
template <typename T>
class Stack {
private:
    std::unique_ptr<Node<T>> top_;
    size_t size_ = 0;

public:
    void push(T value) {
        auto node = std::make_unique<Node<T>>(std::move(value));
        node->next = std::move(top_);
        top_ = std::move(node);
        ++size_;
    }

    T pop() {
        if (!top_) throw std::runtime_error("Stack is empty");
        T value = std::move(top_->data);
        top_ = std::move(top_->next);
        --size_;
        return value;
    }

    [[nodiscard]] bool empty() const { return size_ == 0; }
    [[nodiscard]] size_t size() const { return size_; }
};

int main() {
    std::cout << "⚡ C++ Project\n\n";

    // Demo: Stack
    Stack<std::string> stack;
    stack.push("Hello");
    stack.push("C++");
    stack.push("World");

    std::cout << "Stack (LIFO): ";
    while (!stack.empty()) {
        std::cout << stack.pop() << " ";
    }
    std::cout << "\n\n";

    // Demo: Sorting with lambdas
    std::vector<int> nums = {42, 17, 8, 99, 3, 55};
    std::sort(nums.begin(), nums.end());

    std::cout << "Sorted: ";
    for (int n : nums) std::cout << n << " ";
    std::cout << "\n";

    return 0;
}