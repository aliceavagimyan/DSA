#ifndef __VECTOR_CPP__
#define __VECTOR_CPP__

#include "../headers/Vector.hpp"

#include <cmath>
#include <cassert>
#include <iterator>
#include <cstdlib>
#include <iostream>


template <typename T>
Vector<T>::Vector(const size_type size, const_reference value)
    : begin_(NULL)
    , end_(NULL)
    , bufferEnd_(NULL)
{
    resize(size, value);
}


template <typename T>
Vector<T>::Vector(const int size, const_reference value)
    : begin_(NULL)
    , end_(NULL)
    , bufferEnd_(NULL)
{
    resize(size, value);
}

template <typename T>
Vector<T>::Vector(const Vector& rhv)
    : begin_(NULL)
    , end_(NULL)
    , bufferEnd_(NULL)
{
    reserve(rhv.capacity());
    const size_type size1 = rhv.size();
    for (size_type i = 0; i < size1; ++i) {
        begin_[i] = rhv.begin_[i];
    }
    end_ = begin_ + size1;
}

template <typename T>
template <typename InputIterator>
Vector<T>::Vector(InputIterator first, InputIterator last)
    : begin_(NULL)
    , end_(NULL)
    , bufferEnd_(NULL)

{
    insert(begin(), first, last);
}

template <typename T>
Vector<T>&
Vector<T>::operator=(const Vector& rhv)
{
    if (this == &rhv) return *this;
    reserve(rhv.capacity());
    const size_type size1 = rhv.size();
    for (size_type i = 0; i < size1; ++i) {
        begin_[i] = rhv.begin_[i];
    }
    end_ = begin_ + size1;
    return *this;
}

template <typename T>
Vector<T>::~Vector()
{
    clear();   
}


template <typename T>
void
Vector<T>::clear()
{
    if (begin_ != NULL) {
        Vector<T>::operator delete(begin_);
        begin_     = NULL;
        end_       = NULL;
        bufferEnd_ = NULL;
    }
}


template <typename T>
typename Vector<T>::size_type
Vector<T>::capacity() const
{
    return bufferEnd_ - begin_;
}

template <typename T>
typename Vector<T>::size_type
Vector<T>::size() const
{
    return end_ - begin_;
}


template <typename T>
void
Vector<T>::reserve(const size_type newCapacity)
{
    if (newCapacity <= capacity()) return;
    const size_type previousSize = size();
    void* newBlock = std::realloc(reinterpret_cast<void*>(begin_), newCapacity * sizeof(T));
    T* newBlock1 = reinterpret_cast<T*>(newBlock);

    begin_ = newBlock1;
    end_ = begin_ + previousSize;
    bufferEnd_ = begin_ + newCapacity;
    return;
}


template <typename T>
bool
Vector<T>::empty() const
{
    return end_ == begin_;
}

template <typename T>
void
Vector<T>::resize(const size_type newSize, const_reference value)
{
    const size_type previousSize = size();
    reserve(newSize); 
    for (size_type i = previousSize; i < newSize; ++i) {
        new (begin_ + i) T(value);
        begin_[i].~T(); 
    }
        
    for (size_type i = newSize; i < previousSize; ++i) {
        begin_[i].~T();
    }
    end_ = begin_ + newSize;
}

template <typename T>
void
Vector<T>::push_back(const_reference value)
{
    if (end_ == bufferEnd_) {
        const size_type newCapacity = (empty() ? 1 : 
                static_cast<size_type>(std::ceil(capacity() * PHI_COEFFICIENT)));
        reserve(newCapacity);

    }
    new(end_) T(value);
    ++end_;
}

template <typename T>
typename Vector<T>::iterator
Vector<T>::erase(iterator position)
{
    assert(position >= begin() && position <= end());
    shiftToLeft(position, 1);
    --end_;
    end_->~T();
    return position;
}

template <typename T>
typename Vector<T>::iterator
Vector<T>::erase(iterator first, iterator last)
{
    const difference_type n = last - first;
    shiftToLeft(first, n);
    callElementsDestructor(iterator(end_ - n));
    end_ -= n;
    return first;
}

template <typename T>
void
Vector<T>::callElementsDestructor(iterator pos)
{
    for (iterator i = pos; i != end(); ++i) {
        i->~T();
    }
}
template <typename T>
void
Vector<T>::shiftToLeft(iterator position, const size_type count)
{
    for (iterator i = position; i != end() - count; ++i) {
        *i = *(i + count);
    }
}


template <typename T>
void
Vector<T>::pop_back()
{
    assert(!empty());
    --end_;
    end_->~T();
}

template <typename T>
typename Vector<T>::reference
Vector<T>::operator[](const size_type index)
{
    return *(begin_ + index);
}

template <typename T>
typename Vector<T>::const_reference
Vector<T>::operator[](const size_type index) const
{
    return *(begin_ + index);
}


template <typename T>
typename Vector<T>::const_iterator 
Vector<T>::begin() const
{
    return const_iterator(begin_);
}

template <typename T>
typename Vector<T>::const_iterator 
Vector<T>::end() const
{
    return  const_iterator(end_);
}

template <typename T>
typename Vector<T>::iterator
Vector<T>::begin()
{
    return iterator(begin_);
}

template <typename T>
typename Vector<T>::iterator
Vector<T>::end()
{
    return iterator(end_);
}

template <typename T>
typename Vector<T>::const_reverse_iterator 
Vector<T>::rbegin() const
{
    return const_reverse_iterator(end_);
}

template <typename T>
typename Vector<T>::const_reverse_iterator 
Vector<T>::rend() const
{
    return  const_reverse_iterator(begin_);
}

template <typename T>
typename Vector<T>::reverse_iterator
Vector<T>::rbegin()
{
    return reverse_iterator(end_);
}

template <typename T>
typename Vector<T>::reverse_iterator
Vector<T>::rend()
{
    return reverse_iterator(begin_);
}


template <typename T>
bool
Vector<T>::operator==(const Vector& rhv) const
{
    typename Vector<T>::const_iterator it1 = begin();
    typename Vector<T>::const_iterator it2 = rhv.begin();

    while (it1 != end() && it2 != rhv.end()) {
        if (*it1 != *it2) return false;
        ++it1;
        ++it2;
    }
    return (it1 == end() && it2 == rhv.end());

    /*if (this == &rhv) return true;
    if (size() != rhv.size()) return false;
    for (size_type i = 0; i < size(); ++i) {
        if (begin_[i] != rhv.begin_[i]) return false;
    }*/
}

template <typename T>
typename Vector<T>::iterator
Vector<T>::insert(iterator position, const_reference value)
{
    assert(position >= begin() && position <= end());
    const difference_type index = position - begin();
    reserve(size() + 1);

    position = begin() + index;
    shiftToEnd(position, 1);
    *position = value;
    ++end_;
    return position;
}

template <typename T>
void
Vector<T>::insert(iterator position, const size_type count, const_reference value)
{
    assert(position >= begin() && position <= end());
    if (0 == count) return;

    const difference_type index = position - begin();
    reserve(size() + count);          

    position = begin() + index;       
    shiftToEnd(position, count);    

    for (size_type i = 0; i < count; ++i) {
        position[i] = value;
    }

    end_ += count; 
}

template <typename T>
void
Vector<T>::insert(iterator position, const int count, const_reference value)
{
    
    assert(position >= begin() && position <= end());
    if (count <= 0) return;

    const difference_type index = position - begin();
    reserve(size() + count);
    position = begin() + index;

    shiftToEnd(position, count);

    for (int i = 0; i < count; ++i) {
        position[i] = value;
    }

    end_ += count;
}


template <typename T>
template <typename InputIterator>
void
Vector<T>::insert(iterator position, InputIterator first, InputIterator last)
{
    const size_type count = std::distance(first, last);

    const difference_type index = position - begin();
    reserve(size() + count);
    position = begin() + index;

    shiftToEnd(position, count);

    size_type i = 0;
    for (InputIterator it = first; it != last; ++it, ++i) {
        position[i] = *it;
    }

    end_ += count;
}

template <typename T>
void
Vector<T>::shiftToEnd(iterator position, const size_type count)
{
  
    if (count == 0) return;

    const size_type n = size(); 
    iterator last = begin() + (n - 1);      
    iterator dest = begin() + (n - 1 + count);

    while (last >= position) {
        *dest = *last;
        --last;
        --dest;
    }
}

template <typename T>
bool
Vector<T>::operator!=(const Vector& rhv) const
{
    return !(*this == rhv);
}

template <typename T>
bool
Vector<T>::operator<(const Vector& rhv) const
{
    typename Vector<T>::const_iterator it1 = begin();
    typename Vector<T>::const_iterator it2 = rhv.begin();

    while (it1 != end() && it2 != rhv.end()) {
        if (*it1 < *it2) return true;
        if (*it1 > *it2) return false;
        ++it1;
        ++it2;
    }
    return size() < rhv.size();
}

template <typename T>
bool
Vector<T>::operator>=(const Vector& rhv) const
{
    return !(*this < rhv);
}

template <typename T>
bool
Vector<T>::operator>(const Vector& rhv) const
{
    return rhv < *this;
}

template <typename T>
bool
Vector<T>::operator<=(const Vector& rhv) const
{
    return !(*this > rhv);
}

template <typename T>
void*
Vector<T>::operator new(const size_type size)
{
    return std::malloc(size);
}


template <typename T>
void*
Vector<T>::operator new[](const size_type size) 
{
    return std::malloc(size);
}

template <typename T>
void 
Vector<T>::operator delete(void* ptr) 
{
    std::free(ptr);
}

template <typename T>
void 
Vector<T>::operator delete[](void* ptr) 
{
    std::free(ptr);
}

///====================CONST_ITERATOR======================================

template <typename T>
Vector<T>::const_iterator::const_iterator(pointer ptr)
    : ptr_(ptr)
{}

template <typename T>
Vector<T>::const_iterator::const_iterator() : ptr_(NULL)
{}

template <typename T>
Vector<T>::const_iterator::~const_iterator()
{
    ptr_ = NULL;
}

template <typename T>
Vector<T>::const_iterator::const_iterator(const const_iterator& rhv)
    : ptr_(rhv.ptr_)
{}

template <typename T>
typename Vector<T>::const_reference
Vector<T>::const_iterator::operator*() const
{
    return *ptr_;
}

template <typename T>
typename Vector<T>::pointer
Vector<T>::const_iterator::operator->() const
{
    return ptr_;
}

template <typename T>
typename Vector<T>::const_reference
Vector<T>::const_iterator::operator[](const size_type index) const
{
    return ptr_[index];
}

template <typename T>
bool
Vector<T>::const_iterator::operator==(const const_iterator& rhv) const
{
    return ptr_ == rhv.ptr_;
}

template <typename T>
bool
Vector<T>::const_iterator::operator<(const const_iterator& rhv) const
{
    return ptr_ < rhv.ptr_;
}

template <typename T>
bool
Vector<T>::const_iterator::operator>=(const const_iterator& rhv) const
{
    return !(ptr_ < rhv.ptr_);
}

template <typename T>
bool
Vector<T>::const_iterator::operator>(const const_iterator& rhv) const
{
    return rhv.ptr_ < ptr_;
}

template <typename T>
bool
Vector<T>::const_iterator::operator<=(const const_iterator& rhv) const
{
    return !(ptr_ > rhv.ptr_);
}



template <typename T>
bool
Vector<T>::const_iterator::operator!=(const const_iterator& rhv) const
{
    return !(ptr_ == rhv.ptr_);
}


template <typename T>
typename Vector<T>::pointer
Vector<T>::const_iterator::getPtr() const
{
    return ptr_;
}

template <typename T>
typename Vector<T>::const_iterator&
Vector<T>::const_iterator::operator++()
{
    ++ptr_;
    return *this;
}

template <typename T>
typename Vector<T>::const_iterator
Vector<T>::const_iterator::operator++(int)
{
    const_iterator temp = *this;
    ++ptr_;
    return temp; 
}

template <typename T>
typename Vector<T>::const_iterator
Vector<T>::const_iterator::operator+(const size_type size) const
{
    return const_iterator(this->getPtr() + size);
}

template <typename T>
typename Vector<T>::const_iterator&
Vector<T>::const_iterator::operator+=(const size_type size)
{
    ptr_ += size;
    return *this;
}

template <typename T>
typename Vector<T>::const_iterator&
Vector<T>::const_iterator::operator--()
{
    --ptr_;
    return *this;
}

template <typename T>
typename Vector<T>::const_iterator
Vector<T>::const_iterator::operator--(int)
{
    const_iterator temp = *this;
    --ptr_;
    return temp; 
}

template <typename T>
typename Vector<T>::const_iterator
Vector<T>::const_iterator::operator-(const size_type size) const
{
    return const_iterator(this->getPtr() - size);
}

template <typename T>
typename Vector<T>::const_iterator&
Vector<T>::const_iterator::operator-=(const size_type size)
{
    ptr_ -= size;
    return *this;
}


///====================RANDOM_ACCESS_ITERATOR======================================

template <typename T>
Vector<T>::iterator::iterator()
    : const_iterator()
{}

template <typename T>
Vector<T>::iterator::iterator(pointer ptr) : const_iterator(ptr)
{}

template <typename T>
Vector<T>::iterator::~iterator()
{}

template <typename T>
Vector<T>::iterator::iterator(const iterator& rhv)
    : const_iterator(rhv)
{}

template <typename T>
typename Vector<T>::reference
Vector<T>::iterator::operator*() const
{
    return *(this->getPtr());
}

template <typename T>
typename Vector<T>::iterator&
Vector<T>::iterator::operator=(const iterator& rhv)
{
    if (this == &rhv) return *this;
    this->ptr_ = rhv.ptr_;
    return *this;
}


template <typename T>
typename Vector<T>::reference
Vector<T>::iterator::operator[](const size_type index) const
{
    return this->ptr_[index];
}

template <typename T>
typename Vector<T>::difference_type
Vector<T>::iterator::operator-(const iterator& rhv) const
{
    return this->ptr_ - rhv.ptr_;
}


template <typename T>
typename Vector<T>::iterator
Vector<T>::iterator::operator-(const size_type size) const
{
    return iterator(this->getPtr() - size);
}

///====================CONST_REVERSE_ITERATOR======================================

template <typename T>
Vector<T>::const_reverse_iterator::const_reverse_iterator(pointer ptr)
    : ptr_(ptr)
{}

template <typename T>
Vector<T>::const_reverse_iterator::const_reverse_iterator() : ptr_(NULL)
{}

template <typename T>
Vector<T>::const_reverse_iterator::~const_reverse_iterator()
{
    ptr_ = NULL;
}

template <typename T>
Vector<T>::const_reverse_iterator::const_reverse_iterator(const const_reverse_iterator& rhv)
    : ptr_(rhv.ptr_)
{}

template <typename T>
typename Vector<T>::const_reference
Vector<T>::const_reverse_iterator::operator*() const
{
    return *(ptr_ - 1);
}

template <typename T>
typename Vector<T>::pointer
Vector<T>::const_reverse_iterator::operator->() const
{
    return ptr_ - 1;
}

template <typename T>
typename Vector<T>::const_reference
Vector<T>::const_reverse_iterator::operator[](const size_type index) const
{
    return *(ptr_ - 1 - index);
}

template <typename T>
bool
Vector<T>::const_reverse_iterator::operator==(const const_reverse_iterator& rhv) const
{
    return ptr_ == rhv.ptr_;
}

template <typename T>
bool
Vector<T>::const_reverse_iterator::operator<(const const_reverse_iterator& rhv) const
{
    return ptr_ < rhv.ptr_;
}

template <typename T>
bool
Vector<T>::const_reverse_iterator::operator>=(const const_reverse_iterator& rhv) const
{
    return !(ptr_ < rhv.ptr_);
}

template <typename T>
bool
Vector<T>::const_reverse_iterator::operator>(const const_reverse_iterator& rhv) const
{
    return rhv.ptr_ < ptr_;
}

template <typename T>
bool
Vector<T>::const_reverse_iterator::operator<=(const const_reverse_iterator& rhv) const
{
    return !(ptr_ > rhv.ptr_);
}



template <typename T>
bool
Vector<T>::const_reverse_iterator::operator!=(const const_reverse_iterator& rhv) const
{
    return !(ptr_ == rhv.ptr_);
}


template <typename T>
typename Vector<T>::pointer
Vector<T>::const_reverse_iterator::getPtr() const
{
    return ptr_;
}

template <typename T>
typename Vector<T>::const_reverse_iterator&
Vector<T>::const_reverse_iterator::operator++()
{
    --ptr_;
    return *this;
}

template <typename T>
typename Vector<T>::const_reverse_iterator
Vector<T>::const_reverse_iterator::operator++(int)
{
    const_iterator temp = *this;
    --ptr_;
    return temp; 
}

template <typename T>
typename Vector<T>::const_reverse_iterator
Vector<T>::const_reverse_iterator::operator+(const size_type size) const
{
    return const_iterator(this->getPtr() - size);
}

template <typename T>
typename Vector<T>::const_reverse_iterator&
Vector<T>::const_reverse_iterator::operator+=(const size_type size)
{
    ptr_ -= size;
    return *this;
}

template <typename T>
typename Vector<T>::const_reverse_iterator&
Vector<T>::const_reverse_iterator::operator--()
{
    ++ptr_;
    return *this;
}

template <typename T>
typename Vector<T>::const_reverse_iterator
Vector<T>::const_reverse_iterator::operator--(int)
{
    const_iterator temp = *this;
    ++ptr_;
    return temp; 
}

template <typename T>
typename Vector<T>::const_reverse_iterator
Vector<T>::const_reverse_iterator::operator-(const size_type size) const
{
    return const_iterator(this->getPtr() + size);
}

template <typename T>
typename Vector<T>::const_reverse_iterator&
Vector<T>::const_reverse_iterator::operator-=(const size_type size)
{
    ptr_ += size;
    return *this;
}


///====================RANDOM_REVERSE_ACCESS_ITERATOR======================================

template <typename T>
Vector<T>::reverse_iterator::reverse_iterator()
    : const_reverse_iterator()
{}

template <typename T>
Vector<T>::reverse_iterator::reverse_iterator(pointer ptr) : const_reverse_iterator(ptr)
{}

template <typename T>
Vector<T>::reverse_iterator::~reverse_iterator()
{}

template <typename T>
Vector<T>::reverse_iterator::reverse_iterator(const reverse_iterator& rhv)
    : const_reverse_iterator(rhv)
{}

template <typename T>
typename Vector<T>::reference
Vector<T>::reverse_iterator::operator*() const
{
    return *(this->getPtr() - 1);
}

template <typename T>
typename Vector<T>::reverse_iterator&
Vector<T>::reverse_iterator::operator=(const reverse_iterator& rhv)
{
    if (this == &rhv) return *this;
    this->ptr_ = rhv.ptr_;
    return *this;
}


template <typename T>
typename Vector<T>::reference
Vector<T>::reverse_iterator::operator[](const size_type index) const
{
    return this->ptr_[index];
}

template <typename T>
typename Vector<T>::difference_type
Vector<T>::reverse_iterator::operator-(const reverse_iterator& rhv) const
{
    return this->ptr_ + rhv.ptr_;
}


template <typename T>
typename Vector<T>::reverse_iterator
Vector<T>::reverse_iterator::operator-(const size_type size) const
{
    return iterator(this->getPtr() + size);
}

#endif /// __VECTOR_CPP__

