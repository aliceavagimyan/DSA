#ifndef __QUEUE_CPP__
#define __QUEUE_CPP__

#include "../headers/Queue.hpp"

template <typename T, typename Sequence>
Queue<T, Sequence>::Queue()
    : container_()
{  
}

template <typename T, typename Sequence>
Queue<T, Sequence>::Queue(const Queue<T, Sequence>& rhv)
    : container_(rhv.container_)
{
}

template <typename T, typename Sequence>
Queue<T, Sequence>&
Queue<T, Sequence>::operator=(const Queue<T, Sequence>& rhv)
{
    if (this == &rhv) return *this;
    clear();
    container_ = rhv.container_;
    return *this;
}


template <typename T, typename Sequence>
bool
Queue<T, Sequence>::empty() const
{
    return container_.empty();
}

template <typename T, typename Sequence>
typename Queue<T, Sequence>::size_type
Queue<T, Sequence>::size() const
{
    return container_.size();
}

template <typename T, typename Sequence>
typename Queue<T, Sequence>::value_type&
Queue<T, Sequence>::front()
{
    return container_.front();
}

template <typename T, typename Sequence>
typename Queue<T, Sequence>::const_reference
Queue<T, Sequence>::front() const
{
    return container_.front();
}

template <typename T, typename Sequence>
typename Queue<T, Sequence>::value_type&
Queue<T, Sequence>::back()
{
    return container_.back();
}

template <typename T, typename Sequence>
typename Queue<T, Sequence>::const_reference
Queue<T, Sequence>::back() const
{
    return container_.back();
}
template <typename T, typename Sequence>
void
Queue<T, Sequence>::pop()
{
    container_.pop_front();
}


template <typename T, typename Sequence>
void
Queue<T, Sequence>::push(const_reference value)
{
    container_.push_back(value);
}

template <typename T, typename Sequence>
bool
Queue<T, Sequence>::operator==(const Queue<T, Sequence>& rhv) const
{
    return container_ == rhv.container_;
}

template <typename T, typename Sequence>
bool
Queue<T, Sequence>::operator!=(const Queue<T, Sequence>& rhv) const
{
    return !(container_ == rhv.container_);
}

template <typename T, typename Sequence>
bool
Queue<T, Sequence>::operator<(const Queue<T, Sequence>& rhv) const
{
    return container_ < rhv.container_;
}


template <typename T, typename Sequence>
bool
Queue<T, Sequence>::operator>=(const Queue<T, Sequence>& rhv) const
{
    return !(container_ < rhv.container_);
}

template <typename T, typename Sequence>
bool
Queue<T, Sequence>::operator>(const Queue<T, Sequence>& rhv) const
{
    return rhv.container_ < container_;
}



template <typename T, typename Sequence>
bool
Queue<T, Sequence>::operator<=(const Queue<T, Sequence>& rhv) const
{
    return !(container_ > rhv.container_);
}

template <typename T, typename Sequence>
void
Queue<T, Sequence>::clear()
{
    return container_.clear();
}


#endif ///__QUEUE_CPP__
