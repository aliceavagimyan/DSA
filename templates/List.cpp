#ifndef __LIST_CPP__
#define __LIST_CPP__

#include "../headers/List.hpp"
#include <algorithm>

template <typename T>
List<T>::List(size_type count, const_reference value)
    : begin_(NULL)
    , end_(NULL)
{
    createSentinel();
    resize(count, value);
}

template <typename T>
List<T>::List(const int count, const_reference value)
    : begin_(NULL)
    , end_(NULL)
{
    createSentinel();
    resize(count, value);
}


template <typename T>
List<T>::~List()
{
    clear();
    delete end_;
}


template <typename T>
List<T>::List(const List<T>& rhv)
{
    createSentinel();
    for (const_iterator it = rhv.begin(); it != rhv.end(); ++it) {
        push_back(*it);
    }
}

template <typename T>
List<T>&
List<T>::operator=(const List<T>& rhv)
{
    if (this == &rhv) return *this;
    
    size_type this_size = size();
    size_type rhs_size  = rhv.size();

    iterator it1 = begin();
    const_iterator it2 = rhv.begin();
    
    const size_type min = (this_size < rhs_size ? this_size : rhs_size);
    for (size_type i = 0; i < min ; ++i, ++it1, ++it2) {
        *it1 = *it2;
    }

    for (size_type i = this_size; i < rhs_size; ++i, ++it2) {
        push_back(*it2);
    }
 
    for (size_type i = rhs_size; i < this_size; ++i) {
        iterator tmp = it1++;
        erase(tmp);
    }   
    return *this;
}

template <typename T>
bool
List<T>::operator==(const List<T>& other) const
{
    if (this->size() != other.size()) 
        return false;

    Node* a = this->begin_;
    Node* b = other.begin_;

    while (a != end_ && b != other.end_) {
        if (a->value != b->value) return false;

        a = a->next;
        b = b->next;
    }
    return true;
}

template <typename T>
bool
List<T>::operator!=(const List<T>& other) const
{
    return !(*this == other);
}

template <typename T>
bool 
List<T>::operator<(const List<T>& other) const
{
    Node* a = begin_;
    Node* b = other.begin_;

    while (a != end_ && b != other.end_)
    {
        if (a->value < b->value)
            return true;

        if (b->value < a->value)
            return false;

        a = a->next;
        b = b->next;
    }
    return (a == end_ && b != other.end_);
}

template <typename T>
bool 
List<T>::operator>=(const List<T>& other) const
{
    return !(*this < other);
}

template <typename T>
bool 
List<T>::operator>(const List<T>& other) const
{
    return other < *this;
}

template <typename T>
bool 
List<T>::operator<=(const List<T>& other) const
{
    return !(*this > other);
}


template <typename T>
void
List<T>::clear()
{
    while(!empty()) {
        pop_back();
    }
}

template <typename T>
template <typename InputIterator>
List<T>::List(InputIterator first, InputIterator last)
{
    createSentinel();
    for ( ; first != last; ++first) {
        push_back(*first);
    }
}

template <typename T>
void
List<T>::resize(const size_type count, const_reference value) 
{
    const size_type previousSize = size();
    for (size_type i = previousSize; i < count; ++i) {
        push_back(value);
    }
    for (size_type i = previousSize; i > count; --i) {
        pop_back();
    }
}

template <typename T>
void
List<T>::push_back(const_reference value)
{
    Node* newNode = new Node(value, end_->prev, end_);   

    if (empty()) begin_ = newNode;
    
    end_->prev->next = newNode;
    end_->prev = newNode;
}

template <typename T>
void
List<T>::createSentinel()
{
    end_ = new Node();
    end_->next = end_;
    end_->prev = end_;
    begin_ = end_;
}

template <typename T>
bool
List<T>::empty() const
{
    return begin_ == end_;
}

template <typename T>
typename List<T>::iterator
List<T>::insert(iterator position, const_reference value)
{
    Node* newNode = new Node(value, position.ptr_->prev, position.ptr_);

    position.ptr_->prev->next = newNode;
    position.ptr_->prev = newNode;

    if (position.ptr_ == begin_) begin_ = newNode;
    return iterator(newNode);
}

template <typename T>
void
List<T>::insert(iterator position, const size_type count, const_reference value)
{
    for (size_type i = 0; i < count; ++i) {
        position = insert(position, value);
    }
}

template <typename T>
void
List<T>::insert(iterator position, const int count, const_reference value)
{
    for (int i = 0; i < count; ++i) {
       position = insert(position, value);
    }
}

template <typename T>
template <typename InputIterator>
void
List<T>::insert(iterator position, InputIterator first, InputIterator last)
{
    for ( ; first != last; ++first) {
        insert(position, *first);
    }
}

template <typename T>
typename List<T>::iterator
List<T>::erase(iterator position)
{
    Node* node = position.ptr_; 

    if (end_ == node) {
        return iterator(end_);
    }
    
    Node* prevNode = node->prev;
    Node* nextNode = node->next;

    if (node == begin_) {
        begin_ = nextNode;
    }

    prevNode->next = nextNode;
    nextNode->prev = prevNode;

    delete node;

    return iterator(nextNode);
}

template <typename T>
typename List<T>::iterator
List<T>::erase(iterator first, iterator last)
{
    iterator it = first;
    while (it != last) {
        it = erase(it); 
    }
    return last;
}

template <typename T>
void
List<T>::push_front(const_reference value)
{
    Node* newNode = new Node(value, end_, begin_);

    if (empty()) end_->next = newNode;
    
    begin_->prev = newNode; 
    begin_ = newNode;

}

template <typename T>
void
List<T>::pop_back()
{
    Node* ptr = end_->prev;
    end_->prev = ptr->prev;
    end_->prev->next = end_;

    if (begin_ == ptr) begin_ = end_;

    delete ptr;
}

template <typename T>
void
List<T>::splice(iterator position, List<T>& other)
{
    if (other.empty()) return;

    Node* pos = position.getPtr();     
    
    if (pos == begin_) {
        std::swap(begin_, other.begin_);
        std::swap(end_, other.end_);
        pos = end_; 
    }

    pos->prev->next = other.begin_;
    other.begin_->prev = pos->prev;
     

    other.end_->prev->next = pos;
    pos->prev = other.end_->prev;

    other.begin_ = other.end_;
    other.begin_->next = other.begin_;
    other.begin_->prev = other.begin_;
}

template <typename T>
void
List<T>::splice(iterator position, List<T>& other, iterator first, iterator last) 
{ 
    if (first == last || other.empty()) return;

    Node* pos = position.getPtr();
    Node* f = first.getPtr();
    Node* l = last.getPtr();
    Node* realLast = l->prev;

    if (f == other.begin_) {
        other.begin_ = l;
    }

    l->prev = f->prev;
    f->prev->next = l;

    if (pos == begin_) {
        begin_ = f;
    }

    Node* posPrev = pos->prev;

    posPrev->next = f;
    f->prev = posPrev;

    realLast->next = pos;
    pos->prev = realLast;
}


template <typename T>
void
List<T>::splice(iterator position, List<T>& other, iterator i)
{
    if (other.empty()) return;

    Node* pos = position.getPtr(); 
    Node* it  = i.getPtr();

    if (it == other.end_) return;

    Node* posPrev = pos->prev;
      
    Node* itPrev = it->prev;
    Node* itNext = it->next;

    itPrev->next = itNext;
    itNext->prev = itPrev;

    if (it == other.begin_) {
        other.begin_ = itNext;
    }

    if (pos == begin_) {
        begin_ = it;
    }

    posPrev->next = it;
    it->prev = posPrev;

    it->next = pos;
    pos->prev = it;
}


template <typename T>
typename List<T>::size_type
List<T>::size() const
{
    size_type count = 0;
    for (Node* ptr = begin_; ptr != end_; ptr = ptr->next) {
        ++count;
    }
    return count;
}

template <typename T>
typename List<T>::const_iterator
List<T>::begin() const
{
    return const_iterator(begin_);
}

template <typename T>
typename List<T>::const_iterator
List<T>::end() const
{
    return const_iterator(end_);
}

template <typename T>
typename List<T>::const_reverse_iterator
List<T>::rbegin() const
{
    return const_reverse_iterator(end_->prev);
}

template <typename T>
typename List<T>::const_reverse_iterator
List<T>::rend() const
{
    return const_reverse_iterator(begin_->prev);
}


template <typename T>
typename List<T>::iterator
List<T>::begin()
{
    return iterator(begin_);
}

template <typename T>
typename List<T>::iterator
List<T>::end()
{
    return iterator(end_);
}

template <typename T>
typename List<T>::reverse_iterator
List<T>::rbegin()
{
    return reverse_iterator(end_->prev);
}

template <typename T>
typename List<T>::reverse_iterator
List<T>::rend()
{
    return reverse_iterator(begin_->prev);
}


/////////////////////////=====CONST_ITERATOR=====////////////////////////

template <typename T>
List<T>::const_iterator::const_iterator()
    : ptr_(NULL)
{}


template <typename T>
List<T>::const_iterator::const_iterator(const const_iterator& rhv)
    : ptr_(rhv.ptr_)
{}

template <typename T>
List<T>::const_iterator::const_iterator(Node* node)
    : ptr_(node)
{}

template <typename T>
List<T>::const_iterator::~const_iterator()
{
    ptr_ = NULL;
}

template <typename T>
typename List<T>::const_iterator&
List<T>::const_iterator::operator=(const const_iterator& rhv)
{
    if (this == &rhv) return *this;
    ptr_ = rhv.ptr_;
    return *this;
}

template <typename T>
typename List<T>::const_reference
List<T>::const_iterator::operator*() const
{
    return ptr_->value;
}

template <typename T>
typename List<T>::Node*
List<T>::const_iterator::operator->() const
{
    return ptr_;
}

template <typename T>
typename List<T>::const_iterator&
List<T>::const_iterator::operator++()
{
    ptr_ = ptr_->next;
    return *this;
}

template <typename T>
typename List<T>::const_iterator
List<T>::const_iterator::operator++(int)
{
    const_iterator temp(*this);
    ++(*this);
    return temp;
}

template <typename T>
typename List<T>::const_iterator&
List<T>::const_iterator::operator--()
{
    ptr_ = ptr_->prev;
    return *this;
}

template <typename T>
typename List<T>::const_iterator
List<T>::const_iterator::operator--(int)
{
    const_iterator temp(*this);
    --(*this);
    return temp;
}   

template <typename T>
bool
List<T>::const_iterator::operator==(const const_iterator& rhv) const
{
    return ptr_ == rhv.ptr_;
}

template <typename T>
bool
List<T>::const_iterator::operator!=(const const_iterator& rhv) const
{
    return !(*this == rhv);
}


template <typename T>
typename List<T>::Node*
List<T>::const_iterator::getPtr() const
{
    return ptr_;
}


/////////////////////////=====ITERATOR=====////////////////////////

template <typename T>
List<T>::iterator::iterator()
    : const_iterator()
{}


template <typename T>
List<T>::iterator::iterator(const iterator& rhv)
    : const_iterator(rhv)
{}

template <typename T>
List<T>::iterator::iterator(Node* node)
    : const_iterator(node)
{}

template <typename T>
List<T>::iterator::~iterator()
{}

template <typename T>
typename List<T>::reference
List<T>::iterator::operator*() const
{
    return this->getPtr()->value;
}

template <typename T>
typename List<T>::Node*
List<T>::iterator::operator->() const
{
    return this->getPtr();
}

template <typename T>
typename List<T>::iterator
List<T>::iterator::operator++(int)
{
    iterator temp(*this);
    ++(*this);
    return temp;
}

template <typename T>
typename List<T>::iterator
List<T>::iterator::operator--(int)
{
    iterator temp(*this);
    --(*this);
    return temp;
}

template <typename T>
typename List<T>::iterator&
List<T>::iterator::operator++()
{
    this->ptr_= this->ptr_->next; 
    return *this;
}

template <typename T>
typename List<T>::iterator&
List<T>::iterator::operator--()
{
    this->ptr_ = this->ptr_->prev;
    return *this;
}
template <typename T>
bool
List<T>::iterator::operator==(const iterator& rhv) const
{
    return this->getPtr() == rhv.getPtr(); 
}

template <typename T>
bool
List<T>::iterator::operator!=(const iterator& rhv) const
{
    return !(*this == rhv);
}

/////////////////////////=====CONST_REVERSE_ITERATOR=====////////////////////////

template <typename T>
List<T>::const_reverse_iterator::const_reverse_iterator()
    : ptr_(NULL)
{}


template <typename T>
List<T>::const_reverse_iterator::const_reverse_iterator(const const_reverse_iterator& rhv)
    : ptr_(rhv.ptr_)
{}

template <typename T>
List<T>::const_reverse_iterator::const_reverse_iterator(Node* node)
    : ptr_(node)
{}

template <typename T>
List<T>::const_reverse_iterator::~const_reverse_iterator()
{
    ptr_ = NULL;
}

template <typename T>
typename List<T>::const_reverse_iterator&
List<T>::const_reverse_iterator::operator=(const const_reverse_iterator& rhv)
{
    if (this == &rhv) return *this;
    ptr_ = rhv.ptr_;
    return *this;
}

template <typename T>
typename List<T>::const_reference
List<T>::const_reverse_iterator::operator*() const
{
    return ptr_->value;
}

template <typename T>
typename List<T>::Node*
List<T>::const_reverse_iterator::operator->() const
{
    return ptr_;
}

template <typename T>
typename List<T>::const_reverse_iterator&
List<T>::const_reverse_iterator::operator++()
{
    ptr_ = ptr_->prev;
    return *this;
}

template <typename T>
typename List<T>::const_reverse_iterator
List<T>::const_reverse_iterator::operator++(int)
{
    const_reverse_iterator temp(*this);
    ++(*this);
    return temp;
}

template <typename T>
typename List<T>::const_reverse_iterator&
List<T>::const_reverse_iterator::operator--()
{
    ptr_ = ptr_->next;
    return *this;
}

template <typename T>
typename List<T>::const_reverse_iterator
List<T>::const_reverse_iterator::operator--(int)
{
    const_reverse_iterator temp(*this);
    --(*this);
    return temp;
}   

template <typename T>
bool
List<T>::const_reverse_iterator::operator==(const const_reverse_iterator& rhv) const
{
    return ptr_ == rhv.ptr_;
}

template <typename T>
bool
List<T>::const_reverse_iterator::operator!=(const const_reverse_iterator& rhv) const
{
    return !(*this == rhv);
}


template <typename T>
typename List<T>::Node*
List<T>::const_reverse_iterator::getPtr() const
{
    return ptr_;
}

/////////////////////////=====REVERSE_ITERATOR=====////////////////////////

template <typename T>
List<T>::reverse_iterator::reverse_iterator()
    : const_reverse_iterator()
{}


template <typename T>
List<T>::reverse_iterator::reverse_iterator(const reverse_iterator& rhv)
    : const_reverse_iterator(rhv)
{}

template <typename T>
List<T>::reverse_iterator::reverse_iterator(Node* node)
    : const_reverse_iterator(node)
{}

template <typename T>
List<T>::reverse_iterator::~reverse_iterator()
{}

template <typename T>
typename List<T>::reference
List<T>::reverse_iterator::operator*() const
{
    return this->getPtr()->value;
}

template <typename T>
typename List<T>::Node*
List<T>::reverse_iterator::operator->() const
{
    return this->getPtr();
}

template <typename T>
typename List<T>::reverse_iterator
List<T>::reverse_iterator::operator++(int)
{
    reverse_iterator temp(*this);
    ++(*this);
    return temp;
}

template <typename T>
typename List<T>::reverse_iterator
List<T>::reverse_iterator::operator--(int)
{
    reverse_iterator temp(*this);
    --(*this);
    return temp;
}

template <typename T>
typename List<T>::reverse_iterator&
List<T>::reverse_iterator::operator++()
{
    this->ptr_= this->ptr_->prev; 
    return *this;
}

template <typename T>
typename List<T>::reverse_iterator&
List<T>::reverse_iterator::operator--()
{
    this->ptr_ = this->ptr_->next;
    return *this;
}
template <typename T>
bool
List<T>::reverse_iterator::operator==(const reverse_iterator& rhv) const
{
    return this->getPtr() == rhv.getPtr(); 
}

template <typename T>
bool
List<T>::reverse_iterator::operator!=(const reverse_iterator& rhv) const
{
    return !(*this == rhv);
}
#endif ///__LIST_CPP__
