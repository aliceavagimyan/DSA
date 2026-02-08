#ifndef __PRIORITY_QUEUE_CPP__
#define __PRIORITY_QUEUE_CPP__

#include "../headers/Priority_queue.hpp"
#include <algorithm>

template <class T, class Container, class Compare>
Priority_Queue<T, Container, Compare>::Priority_Queue()
    : container_(), comp_()
{
}

template <class T, class Container, class Compare>
Priority_Queue<T, Container, Compare>::Priority_Queue(
    const Priority_Queue& rhv)
    : container_(rhv.container_), comp_(rhv.comp_)
{
}

template <class T, class Container, class Compare>
Priority_Queue<T, Container, Compare>::Priority_Queue(const Compare& comp)
    : container_(), comp_(comp)
{
}

template <class T, class Container, class Compare>
Priority_Queue<T, Container, Compare>::Priority_Queue(
    const value_type* first, const value_type* last)
    : container_(first, last), comp_()
{
    std::make_heap(container_.begin(), container_.end(), comp_);
}

template <class T, class Container, class Compare>
Priority_Queue<T, Container, Compare>::Priority_Queue(
    const value_type* first,
    const value_type* last,
    const Compare& comp)
    : container_(first, last), comp_(comp)
{
    std::make_heap(container_.begin(), container_.end(), comp_);
}

template <class T, class Container, class Compare>
Priority_Queue<T, Container, Compare>&
Priority_Queue<T, Container, Compare>::operator=(const Priority_Queue& rhv)
{
    if (this != &rhv) {
        container_ = rhv.container_;
        comp_ = rhv.comp_;
    }
    return *this;
}

template <class T, class Container, class Compare>
bool
Priority_Queue<T, Container, Compare>::empty() const
{
    return container_.empty();
}

template <class T, class Container, class Compare>
typename Priority_Queue<T, Container, Compare>::size_type
Priority_Queue<T, Container, Compare>::size() const
{
    return container_.size();
}

template <class T, class Container, class Compare>
const typename Priority_Queue<T, Container, Compare>::value_type&
Priority_Queue<T, Container, Compare>::top() const
{
    return container_.front();
}

template <class T, class Container, class Compare>
void
Priority_Queue<T, Container, Compare>::push(const value_type& value)
{
    container_.push_back(value);
    std::push_heap(container_.begin(), container_.end(), comp_);
}

template <class T, class Container, class Compare>
void
Priority_Queue<T, Container, Compare>::pop()
{
    std::pop_heap(container_.begin(), container_.end(), comp_);
    container_.pop_back();
}

#endif /// __PRIORITY_QUEUE_CPP__
