#ifndef __QUEUE_HPP__
#define __QUEUE_HPP__


#include <stdio.h>
#include <deque>

template <typename T, typename Sequence = std::deque<T> >
class Queue
{
    typedef T            value_type;
    typedef size_t       size_type;
    typedef const T&     const_reference;
    typedef T&           reference;

public:
    Queue();
    Queue(const Queue<T, Sequence>& rhv);

    Queue& operator=(const Queue<T, Sequence>& rhv);

    bool empty()     const;
    size_type size() const;
    reference front();
    const_reference front() const;
    reference back();
    const_reference back() const;

    void push(const_reference value);
    void pop();

    void clear();

    bool operator==(const Queue<T, Sequence>& rhv) const;
    bool operator<(const Queue<T, Sequence>& rhv)  const;
    bool operator>(const Queue<T, Sequence>& rhv)  const;
    bool operator<=(const Queue<T, Sequence>& rhv) const;
    bool operator>=(const Queue<T, Sequence>& rhv) const;
    bool operator!=(const Queue<T, Sequence>& rhv) const;

private:
    Sequence container_;
};

#include "../templates/Queue.cpp"


#endif /// __QUEUE_HPP__

