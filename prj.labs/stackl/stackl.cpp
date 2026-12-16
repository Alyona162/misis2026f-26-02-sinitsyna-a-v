#include "stackl.hpp"
#include <iostream>
#include <stdexcept>
stackl::stackl() : head(nullptr) {
}
void stackl::push(int64_t value){
    Node* new_node = new Node{value, head};
    head = new_node;
}
int64_t stackl::top() const{
    if (head == nullptr){
        throw std::out_of_range("Stack is empty");
    }
    return head->data;
}
void stackl::pop() {
    if (head == nullptr){
        return;
    }
    Node* old_head = head;
    head = head->next;
    delete old_head;
}
bool stackl::is_empty() const{
    if (head == nullptr){
        return true;
    }else{
        return false;
    }
}
void stackl::clear() {
    while (head != nullptr) {
        pop();
    }
}
stackl::~stackl(){
    clear();
}
stackl::stackl(const stackl& other) {
    head = nullptr;

    Node* current = other.head;
    Node* tail = nullptr;
    while (current != nullptr) {
        Node* new_node = new Node{current->data, nullptr};

        if (head == nullptr) {
            head = new_node;
        } else {
            tail->next = new_node;
        }

        tail = new_node;
        current = current->next;
    }
}
stackl& stackl::operator=(const stackl& other) {
    if (this == &other) {
        return *this;
    }

    clear();

    Node* current = other.head;
    Node* tail = nullptr;

    while (current != nullptr) {
        Node* new_node = new Node{current->data, nullptr};

        if (head == nullptr) {
            head = new_node;
        } else {
            tail->next = new_node;
        }

        tail = new_node;
        current = current->next;
    }

    return *this;
}