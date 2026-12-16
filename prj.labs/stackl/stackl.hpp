#ifndef STACKL_HPP
#define STACKL_HPP

#include <cstdint>

class stackl{
private:
    struct Node{
        int64_t data;
        Node* next;
    };
    Node* head;
public:
    stackl();
    ~stackl();
    void push(int64_t value);
    int64_t top() const;
    void pop();
    bool is_empty() const;
    void clear();
    stackl(const stackl& other);
    stackl& operator=(const stackl& other); 
};

#endif