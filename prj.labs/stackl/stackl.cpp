#include "stackl.hpp"
#include <iostream>
#include <stdexcept>
// StackL::StackL() : head(nullptr) {
// }
void StackL::push(const T value){
    Node* new_node = new Node{value, head_};
    head_ = new_node;
}
StackL::T& StackL::top() &{
    if (head_ == nullptr){
        throw std::out_of_range("Stack is empty");
    }
    return head_->value;
}
const StackL::T& StackL::top() const & {
    if (head_ == nullptr){
        throw std::out_of_range("Stack is empty");
    }
    return head_->value;
}
void StackL::pop() noexcept{
    if (head_ == nullptr){
        return;
    }
    Node* old_head = head_;
    head_ = head_->next;
    delete old_head;
}
bool StackL::is_empty() const noexcept{
    if (head_ == nullptr){
        return true;
    }else{
        return false;
    }
}
void StackL::clear() noexcept {
    while (head_ != nullptr) {
        pop();
    }
}
StackL::~StackL(){
    clear();
}
StackL::StackL(const StackL& other) {
    head_ = nullptr;

    Node* current = other.head_;
    Node* tail = nullptr;
    while (current != nullptr) {
        Node* new_node = new Node{current->value, nullptr};

        if (head_ == nullptr) {
            head_ = new_node;
        } else {
            tail->next = new_node;
        }

        tail = new_node;
        current = current->next;
    }
}
StackL& StackL::operator=(const StackL& other) {
    if (this == &other) {
        return *this;
    }

    clear();

    Node* current = other.head_;
    Node* tail = nullptr;

    while (current != nullptr) {
        Node* new_node = new Node{current->value, nullptr};

        if (head_ == nullptr) {
            head_ = new_node;
        } else {
            tail->next = new_node;
        }

        tail = new_node;
        current = current->next;
    }

    return *this;
}