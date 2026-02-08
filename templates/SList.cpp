#ifndef __SLIST_CPP__
#define __SLIST_CPP__

#include "../headers/SList.hpp"
#include <cassert>

template <typename T>
SList<T>::SList(const size_type count, const_reference value)
    : begin_(NULL)
    , end_(NULL)
{
    createSentinel();
    resize(count, value);
}

template <typename T>
SList<T>::SList(const int  count, const_reference value)
    : begin_(NULL)
    , end_(NULL)
{
    createSentinel();
    resize(count, value);
}

template <typename T>
template <typename InputIterator>
SList<T>::SList(InputIterator first, InputIterator last)
{
    createSentinel();
    copyHelper(first, last);
}

template <typename T>
SList<T>::SList(const SList<T>& rhv)
{
    createSentinel();
    copyHelper(rhv.begin(), rhv.end());
}

template <typename T>
SList<T>::~SList()
{
    clear();
    delete end_;
    begin_ = end_ = NULL;
}

template <typename T>
SList<T>&
SList<T>::operator=(const SList<T>& rhv)
{
    if (this == &rhv) return *this;
    createSentinel();
    clear();
    copyHelper(rhv.begin(), rhv.end());
    return *this;
}

template <typename T>
template <typename InputIterator>
void
SList<T>::copyHelper(InputIterator first, InputIterator last) 
{
    Node* tail = end_;
    while (first != last) {
        Node* newNode = new Node(*first, end_);
        if (begin_ == end_) {
            begin_ = newNode;
        } else {
            tail->next = newNode;
        }
        tail = newNode;
        ++first;
    }
}


template <typename T>
bool
SList<T>::operator==(const SList<T>& rhv) const
{
    typename SList<T>::const_iterator it1 = begin();
    typename SList<T>::const_iterator it2 = rhv.begin();

    while (it1 != end() && it2 != rhv.end()) {
        if (*it1 != *it2) return false; 
        ++it1;
        ++it2;
    }

    return it1 == end() && it2 == rhv.end();
}

template <typename T>
bool SList<T>::operator<(const SList<T>& rhv) const
{
    
    typename SList<T>::const_iterator it1 = begin();
    typename SList<T>::const_iterator it2 = rhv.begin();
  
    while (it1 != end() && it2 != rhv.end()) {
        if (*it1 < *it2) return true;
        if (*it1 > *it2) return false; 
        ++it1;
        ++it2;
    } 
    return (it1 == end() && it2 != rhv.end());
}


template <typename T>
bool
SList<T>::operator>=(const SList<T>& rhv) const
{
    return !(*this < rhv);
}


template <typename T>
bool
SList<T>::operator>(const SList<T>& rhv) const
{
    return (rhv < *this);
}

template <typename T>
bool
SList<T>::operator<=(const SList<T>& rhv) const
{
    return !(rhv < *this);
}

template <typename T>
bool
SList<T>::operator!=(const SList<T>& rhv) const
{
    return !(*this == rhv);
}



template <typename T>
void
SList<T>::createSentinel()
{
    end_ = new Node();
    end_->next = end_;
    begin_ = end_;
}

template <typename T>
bool
SList<T>::empty() const
{
    return begin_ == end_;
}

template <typename T>
void
SList<T>::clear()
{
    while(!empty()) {
        pop_front();
    }
}


template <typename T>
void
SList<T>::push_front(const_reference value)
{
    Node* newNode = new Node(value, begin_);
    begin_ = newNode;
    end_->next = begin_;

}

template <typename T>
void
SList<T>::pop_front()
{
    assert(!empty());
    Node* ptr = begin_;
    begin_ = begin_->next;
    delete ptr;
    end_->next = begin_;
}

template <typename T>
typename SList<T>::iterator
SList<T>::insert_after(iterator position, const_reference value)
{ 
    Node* current = position.getPtr();
    Node* newNode = new Node(value, current->next);
    
    current->next = newNode;

    if (current == end_) end_ = newNode;
    return iterator(newNode);
}

template <typename T>
void
SList<T>::insert_after(iterator position, const size_type count, const_reference value)
{
    for (size_type i = 0; i < count; ++i) {
        position = insert_after(position, value);
    }
}

template <typename T>
void
SList<T>::insert_after(iterator position, const int count, const_reference value)
{
    for (int i = 0; i < count; ++i) {
        position = insert_after(position, value);
    }
}

template <typename T>
template <typename InputIterator>
void
SList<T>::insert_after(iterator position, InputIterator first, InputIterator last)
{
    for ( ; first != last; ++first) {
        insert_after(position, *first);
    }
}

template <typename T>
typename SList<T>::iterator
SList<T>::erase_after(iterator position)
{
    if (position.ptr_ == NULL || position.ptr_->next == NULL) {
        return end();
    }

    Node* toDelete = position.ptr_->next;
    position.ptr_->next = toDelete->next;
   
    delete toDelete;
    return iterator(position.ptr_->next);
}

template <typename T>
typename SList<T>::iterator
SList<T>::erase_after(iterator before_first, iterator last)
{
    
    if (before_first == last) {
        return last;
    }

    if (before_first.ptr_->next == last.ptr_) {
        Node* temp = last.ptr_->next;
        delete before_first.ptr_->next;
        before_first.ptr_->next = temp;
        return iterator(before_first.ptr_->next);
    }

    while (before_first.ptr_->next != last.ptr_) {
        erase_after(before_first);
    }

    return last;
}  

template <typename T>
typename SList<T>::iterator
SList<T>::erase(iterator pos)
{
    if (pos.getPtr() == begin_) {
        pop_front();
        return begin();
    }

    Node* prev = begin_;
    while (prev != end_ && prev->next != pos.getPtr()) {
        prev = prev->next;
    }

    if (prev == end_) return iterator(end_);

    Node* nodeToDelete = prev->next;
    prev->next = nodeToDelete->next;
    delete nodeToDelete;

    return iterator(prev->next);
}


template <typename T>
typename SList<T>::iterator
SList<T>::erase(iterator first, iterator last)
{
    while (first != last) {
        first = erase(first); 
    }
    return last;
}

template <typename T>
typename SList<T>::iterator
SList<T>::insert(iterator pos, const_reference value)
{
    if (empty() || pos.getPtr() == begin_) {
        push_front(value);
        return begin();
    }

    Node* prev = begin_;
    while (prev != end_ && prev->next != pos.getPtr()) {
        prev = prev->next;
    }

    if (prev == end_) return end(); 

    return insert_after(iterator(prev), value);
}

template <typename T>
void
SList<T>::insert(iterator pos, const size_type count, const_reference value)
{
    for (size_type i = 0; i < count; ++i) {
        pos = insert(pos, value);
        ++pos;
    }
}

template <typename T>
void
SList<T>::insert(iterator pos, const int count, const_reference value)
{
    for (int i = 0; i < count; ++i) {
        pos = insert(pos, value);
        ++pos;
    }
}


template <typename T>
template <class InputIterator>
void
SList<T>::insert(iterator pos, InputIterator first, InputIterator last)
{
    for (InputIterator it = first; it != last; ++it) {
        pos = insert(pos, *it);
        ++pos;
    }
}


template <typename T>
void
SList<T>::resize(const size_type count, const_reference value)
{
    const size_type size1 = size();

    if (size1 < count) {
        const bool isEmpty = empty();
        if (isEmpty) {
            push_front(value);
        }
        const size_type newCount = count - (isEmpty ? 1 : 0);

        Node* current = begin_;
        while (current->next != end_) current = current->next;

        for (size_type i = size1; i < newCount; ++i) {
            insert_after(iterator(current), value);
            current = current->next;
        }
        return;
    }
    if (size1 > count) {
        if (0 == count) {
            while (!empty()) pop_front();
            return;
        }

        iterator it = begin();
        for (size_type i = 1; i < count; ++i) ++it;  
        while (it.getPtr()->next != end_) {
            erase_after(it);
        }
    }
}

template <typename T>
void
SList<T>::splice_after(iterator pos, iterator prev)
{
    assert(inRange(begin(), end(), pos));
    Node* prevNode = prev.getPtr();
    Node* nodeToMove = prevNode->next;


    if (!nodeToMove || nodeToMove == end_) return; 

    prevNode->next = nodeToMove->next;
    
    Node* posNode = pos.getPtr();
    nodeToMove->next = posNode->next;
    posNode->next = nodeToMove;
}

template <typename T>
void
SList<T>::splice_after(iterator pos, iterator before_first, iterator before_last)
{
    assert(inRange(begin(), end(), pos));
    if (before_first == before_last)
        return;

    Node* firstPrev = before_first.getPtr();
    Node* lastPrev = before_last.getPtr();

    if (!firstPrev || !lastPrev) return; 
    Node* first = firstPrev->next;
    Node* last = lastPrev->next;

    if (!first || first == end_ || !last || last == end_) return;

    Node* afterLast = last->next; 

    firstPrev->next = afterLast;

    Node* posNode = pos.getPtr();
    last->next = posNode->next;
    posNode->next = first;
}

template <typename T>
void 
SList<T>::splice(iterator position, SList& L)
{
    assert(inRange(begin(), end(), position));
    if (this == &L || L.empty())
        return;

    Node* first = L.begin_;
    Node* last = first;
    while (last->next != L.end_)
        last = last->next;

    L.begin_ = L.end_;

    if (position.getPtr() == begin_) {
        last->next = begin_;
        begin_ = first;
        return;
    }

    Node* prev = begin_;
    while (prev->next != position.getPtr()) {
        prev = prev->next;
    }

    last->next = prev->next;
    prev->next = first;
}

template <typename T>
void
SList<T>::splice(iterator position, SList& L, iterator i)
{
    assert(inRange(begin(), end(), position));
    if (this == &L)
        return;

    Node* node = i.getPtr();
    if (node == L.end_)
        return;

    Node* prev = NULL;
    if (L.begin_ == node) {
        L.begin_ = node->next;
        return;
    }
    prev = L.begin_;
    while (prev->next != node) {
        prev = prev->next;
    }
    prev->next = node->next;

    if (position.getPtr() == begin_) {
        node->next = begin_;
        begin_ = node;
        return;
    }
    Node* p = begin_;
    while (p->next != position.getPtr()) {
        p = p->next;
    }
    node->next = p->next;
    p->next = node;
}

template <typename T>
void
SList<T>::splice(iterator position, SList& L, iterator f, iterator l)
{
    assert(inRange(begin(), end(), position));
    assert(inRange(L.begin(), L.end(), f));
    assert(inRange(L.begin(), L.end(), l));

    if (this == &L || f == l)
        return;

    Node* first = f.getPtr();
    Node* last  = first;
    while (last->next != l.getPtr())
        last = last->next;

    Node* prev = NULL;
    if (L.begin_ == first) {
        L.begin_ = l.getPtr();
        return;
    } 

    prev = L.begin_;
    while (prev->next != first) {
        prev = prev->next;
    }
    prev->next = l.getPtr();


    if (position.getPtr() == begin_) {
        last->next = begin_;
        begin_ = first;
        return;
    }

    Node* p = begin_;
    while (p->next != position.getPtr()) {
        p = p->next;
    }

    last->next = p->next;
    p->next = first;
}

template <typename T>
typename SList<T>::size_type
SList<T>::size() const
{
    size_type count = 0;
    for (Node* ptr = begin_; ptr != end_; ptr = ptr->next) {
        ++count;    
    }
    return count;
}


template <typename T>
typename SList<T>::const_iterator
SList<T>::begin() const
{
    return const_iterator(begin_);
}

template <typename T>
typename SList<T>::const_iterator
SList<T>::end() const
{
    return const_iterator(end_);
}


template <typename T>
typename SList<T>::iterator
SList<T>::begin()
{
    return iterator(begin_);
}

template <typename T>
typename SList<T>::iterator
SList<T>::end()
{
    return iterator(end_);
}

template <typename T>
bool
SList<T>::inRange(iterator first, iterator last, iterator i) const
{
    for (typename SList<T>::iterator p = first; p != last; ++p) {
        if (p == i) return true;
    }
    return false;
}


///                           =====CONST_ITERATOR=====
template <typename T>
SList<T>::const_iterator::const_iterator()
    : ptr_(NULL)
{
}

template <typename T>
SList<T>::const_iterator::const_iterator(const const_iterator& rhv)
    : ptr_(NULL)
{
    ptr_ = rhv.ptr_;
}

template <typename T>
SList<T>::const_iterator::const_iterator(Node* node)
    : ptr_(node)
{}

template <typename T>
SList<T>::const_iterator::~const_iterator()
{
    ptr_ = NULL;
}

template <typename T>
typename SList<T>::const_iterator&
SList<T>::const_iterator::operator=(const const_iterator& rhv)
{
    if (this == &rhv) return *this;
    ptr_ = rhv.ptr_;
    return *this;
}

template <typename T>
typename SList<T>::const_reference
SList<T>::const_iterator::operator*() const
{
    return ptr_->value;
}

template <typename T>
typename SList<T>::Node*
SList<T>::const_iterator::operator->() const
{
    return ptr_;
}

template <typename T>
typename SList<T>::const_iterator&
SList<T>::const_iterator::operator++()
{
    ptr_ = ptr_->next;
    return *this;
}

template <typename T>
typename SList<T>::const_iterator
SList<T>::const_iterator::operator++(int)
{
    const_iterator temp(*this);
    ++(*this);
    return temp;
}

template <typename T>
bool
SList<T>::const_iterator::operator==(const const_iterator& rhv) const
{
    return ptr_ == rhv.ptr_;
}

template <typename T>
bool
SList<T>::const_iterator::operator!=(const const_iterator& rhv) const
{
    return !(*this == rhv);
}


template <typename T>
typename SList<T>::Node*
SList<T>::const_iterator::getPtr() const
{
    return ptr_;
}


///                           =====CONST_ITERATOR=====
template <typename T>
SList<T>::iterator::iterator()
    : const_iterator()
{}


template <typename T>
SList<T>::iterator::iterator(const iterator& rhv)
    : const_iterator(rhv)
{}

template <typename T>
SList<T>::iterator::iterator(Node* node)
    : const_iterator(node)
{}

template <typename T>
SList<T>::iterator::~iterator()
{}

template <typename T>
typename SList<T>::reference
SList<T>::iterator::operator*() const
{
    return this->getPtr()->value;
}

template <typename T>
typename SList<T>::Node*
SList<T>::iterator::operator->() const
{
    return this->getPtr();
}

template <typename T>
typename SList<T>::iterator
SList<T>::iterator::operator++(int)
{
    iterator temp(*this);
    ++(*this);
    return temp;
}

template <typename T>
typename SList<T>::iterator&
SList<T>::iterator::operator++()
{
    this->ptr_= this->ptr_->next; 
    return *this;
}

template <typename T>
bool
SList<T>::iterator::operator==(const iterator& rhv) const
{
    return this->getPtr() == rhv.getPtr(); 
}

template <typename T>
bool
SList<T>::iterator::operator!=(const iterator& rhv) const
{
    return !(*this == rhv);
}



#endif /// __SLIST_CPP__

