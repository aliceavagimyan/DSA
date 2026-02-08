#ifndef __STACK_HPP__
#define __STACK_HPP__

#include <stdio.h>
#include <deque>

template <typename T, typename Sequence = std::deque<T> >
class Stack
{
    typedef T            value_type;
    typedef size_t       size_type;
    typedef const T&     const_reference;

public:
    Stack();
    Stack(const Stack<T, Sequence>& rhv);

    Stack& operator=(const Stack<T, Sequence>& rhv);

    bool empty()     const;
    size_type size() const;
    value_type& top();
    const_reference top() const;
    void push(const_reference value);
    void pop();

    void clear();

    bool operator==(const Stack<T, Sequence>& rhv) const;
    bool operator<(const Stack<T, Sequence>& rhv)  const;
    bool operator>(const Stack<T, Sequence>& rhv)  const;
    bool operator<=(const Stack<T, Sequence>& rhv) const;
    bool operator>=(const Stack<T, Sequence>& rhv) const;
    bool operator!=(const Stack<T, Sequence>& rhv) const;

private:
    Sequence container_;
};

#include "../templates/Stack.cpp"

#endif /// __STACK_HPP__

