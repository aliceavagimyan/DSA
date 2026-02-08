#ifndef __STACK_CPP__
#define __STACK_CPP__

template <typename T, typename Sequence>
Stack<T, Sequence>::Stack()
    : container_()
{  
}

template <typename T, typename Sequence>
Stack<T, Sequence>::Stack(const Stack<T, Sequence>& rhv)
    : container_(rhv.container_)
{
}

template <typename T, typename Sequence>
Stack<T, Sequence>&
Stack<T, Sequence>::operator=(const Stack<T, Sequence>& rhv)
{
    if (this == &rhv) return *this;
    clear();
    container_ = rhv.container_;
    return *this;
}


template <typename T, typename Sequence>
bool
Stack<T, Sequence>::empty() const
{
    return container_.empty();
}

template <typename T, typename Sequence>
typename Stack<T, Sequence>::size_type
Stack<T, Sequence>::size() const
{
    return container_.size();
}

template <typename T, typename Sequence>
typename Stack<T, Sequence>::value_type&
Stack<T, Sequence>::top()
{
    return container_[container_.size() - 1];
}

template <typename T, typename Sequence>
typename Stack<T, Sequence>::const_reference
Stack<T, Sequence>::top() const
{
    return container_[container_.size() - 1];
}

template <typename T, typename Sequence>
void
Stack<T, Sequence>::pop()
{
    container_.pop_back();
}


template <typename T, typename Sequence>
void
Stack<T, Sequence>::push(const_reference value)
{
    container_.push_back(value);
}

template <typename T, typename Sequence>
bool
Stack<T, Sequence>::operator==(const Stack<T, Sequence>& rhv) const
{
    return container_ == rhv.container_;
}

template <typename T, typename Sequence>
bool
Stack<T, Sequence>::operator!=(const Stack<T, Sequence>& rhv) const
{
    return !(container_ == rhv.container_);
}

template <typename T, typename Sequence>
bool
Stack<T, Sequence>::operator<(const Stack<T, Sequence>& rhv) const
{
    return container_ < rhv.container_;
}


template <typename T, typename Sequence>
bool
Stack<T, Sequence>::operator>=(const Stack<T, Sequence>& rhv) const
{
    return !(container_ < rhv.container_);
}

template <typename T, typename Sequence>
bool
Stack<T, Sequence>::operator>(const Stack<T, Sequence>& rhv) const
{
    return rhv.container_ < container_;
}



template <typename T, typename Sequence>
bool
Stack<T, Sequence>::operator<=(const Stack<T, Sequence>& rhv) const
{
    return !(container_ > rhv.container_);
}

template <typename T, typename Sequence>
void
Stack<T, Sequence>::clear()
{
    return container_.clear();
}


#endif ///__STACK_CPP__
