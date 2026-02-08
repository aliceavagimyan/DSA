#ifndef __MAP_CPP__
#define __MAP_CPP__

#include <cassert>
#include "../headers/Map.hpp"

template <typename Key, typename Data>
Map<Key, Data>::Map()
    : root_(NULL)
{
    createSentinel();
}


template <typename Key, typename Data>
template <class InputIterator>
Map<Key, Data>::Map(InputIterator first, InputIterator last)
    : root_(NULL)
{
    createSentinel();
    insert(first, last);
    attachSentinel();
}


template <typename Key, typename Data>
Map<Key, Data>::Map(const Map<Key, Data>& rhv)
    : root_(NULL)
{
    createSentinel();
    root_ = copyHelper(rhv.root_, rhv.sentinel_);
    attachSentinel(); 

}

template <typename Key, typename Data>
Map<Key, Data>&
Map<Key, Data>::operator=(const Map<Key, Data>& rhv)
{
    if (this == &rhv) return *this; 

    clear(root_);
    delete sentinel_;
    root_ = NULL;
    createSentinel();
    root_ = copyHelper(rhv.root_, rhv.sentinel_);
    attachSentinel();   
    return *this;
}


template <typename Key, typename Data>
Map<Key, Data>::~Map()
{
    clear(root_);
    delete sentinel_;
    root_ = NULL;
    sentinel_ = NULL;
}



template <typename Key, typename Data>

void
Map<Key, Data>::attachSentinel()
{
    if (!root_) return;

    if (root_->right == sentinel_) return;
    Node* maxNode = const_iterator::maxNode(root_);

    if (maxNode) {
        maxNode->right = sentinel_;
        sentinel_->parent = maxNode;
        sentinel_->left = NULL;
        sentinel_->right = NULL;
    }
}


template <typename Key, typename Data>
void
Map<Key, Data>::createSentinel()
{
    sentinel_ = new Node (std::pair<Key, Data>(), NULL, NULL, NULL, 0);
}

template <typename Key, typename Data>
typename Map<Key,Data>::Node*
Map<Key, Data>::copyHelper(const Node* rhv, const Node* rhvSentinel)
{
     if (NULL == rhv || rhv == rhvSentinel) return NULL;

    Node* node = new Node(rhv->data);
    node->left  = copyHelper(rhv->left, rhvSentinel);
    node->right = copyHelper(rhv->right, rhvSentinel);

    if (node->left != NULL)  node->left->parent  = node;
    if (node->right != NULL) node->right->parent = node;

    return node;
}

template <typename Key, typename Data>
typename Map<Key, Data>::size_type
Map<Key, Data>::countNodes(Node* node) const
{
   if (NULL == node || node == sentinel_) return 0;
   return 1 + countNodes(node->left) + countNodes(node->right);
}

template <typename Key, typename Data>
typename Map<Key, Data>::size_type
Map<Key, Data>::size() const
{
    return countNodes(root_);
}

template <typename Key, typename Data>
std::pair<typename Map<Key, Data>::iterator, bool>
Map<Key, Data>::insert(const value_type& value)
{
    return insertHelper(iterator(root_), value);
}

template <typename Key, typename Data>
std::pair<typename Map<Key, Data>::iterator, bool>
Map<Key, Data>::insertHelper(iterator it, const value_type& value)
{
    if (empty()) {
        root_ = new Node(value);
        attachSentinel();
        return std::make_pair(begin(), true);
    }
    goUp(it, value);
    const bool inserted = goDownAndInsert(it, value);
   
    if (inserted) {
        reBalance(it.ptr_);
        attachSentinel();
    }  
    return std::make_pair(it, inserted);
}

template <typename Key, typename Data>
void
Map<Key, Data>::reBalance(Node* p)
{
    while (p != NULL) {
        p = balance(p);
        p = p->parent;
    }
}

template <typename Key, typename Data>
bool
Map<Key, Data>::goDownAndInsert(iterator& it, const value_type& value)
{
    if (it.ptr_ != NULL && value.first < it.ptr_->data.first) {
        if (NULL == it.ptr_->left) {
            it.createLeft(value);
            it.moveLeft();
            return true;
        }
        return goDownAndInsert(it.moveLeft(), value);
    } 
    if (it.ptr_ != NULL && value.first > it.ptr_->data.first) {
        if (NULL == it.ptr_->right || it.ptr_->right == sentinel_) {
            it.createRight(value);
            it.moveRight();
            return true;
        }
        return goDownAndInsert(it.moveRight(), value);
    }
    return false;
}

template <typename Key, typename Data>
void
Map<Key, Data>::goUp(iterator& it, const value_type& x)
{
    if (NULL == it.ptr_->parent || x.first == it.ptr_->data.first) return;
    const const_iterator temp = (x < *it) 
                              ? it.firstLeftParent()
                              : it.firstRightParent();

   const bool isRightPlace = (x.first < it.ptr_->data.first)
                        ? (temp.ptr_->data.first < x.first)
                        : (temp.ptr_->data.first > x.first);

    it.ptr_ = temp.ptr_;
    if (isRightPlace) { 
        return;
    }
    goUp(it, x);

}

template <typename Key, typename Data>
template <class InputIterator>
void
Map<Key, Data>::insert(InputIterator first, InputIterator last)
{
    for (; first != last; ++first) {
        insert(*first); 
    }
}

template <typename Key, typename Data>
typename Map<Key, Data>::iterator
Map<Key, Data>::insert(iterator pos, const value_type& value)
{
    return insertHelper(pos, value).first;
}

template <typename Key, typename Data>
void
Map<Key, Data>::erase(iterator position)
{
    Node* eraseNode = position.ptr_;
    if (NULL == eraseNode) return;
    
    if (eraseNode == root_ && NULL == eraseNode->left && NULL == eraseNode->right) {
        delete eraseNode;
        root_ = NULL;
        return; 
    }
 
    Node* nodeToBalance = eraseNode->parent;

    if (NULL == eraseNode->left) {
        transplant(eraseNode, eraseNode->right);
    } else if (NULL == eraseNode->right) {
        transplant(eraseNode, eraseNode->left);
    } else {
        Node* placeNode = Map<Key, Data>::const_iterator::minNode(eraseNode->right);
        if (placeNode->parent != eraseNode) {
            transplant(placeNode, placeNode->right);
            placeNode->right = eraseNode->right;
            if (placeNode->right) placeNode->right->parent = placeNode;
        } else {
            transplant(eraseNode, placeNode);
            placeNode->left = eraseNode->left;
            if (placeNode->left) placeNode->left->parent = placeNode;  
        }
    }

    delete eraseNode;
    reBalance(nodeToBalance);
}

template <typename Key, typename Data>
void 
Map<Key, Data>::erase(iterator first, iterator last)
{
  
    Map<Key, Data>::iterator next = first;
    while (first != last) {
        ++next;
        erase(first); 
        first = next;
    }
}

template <typename Key, typename Data>
Data&
Map<Key, Data>::operator[](const Key& k)
{
    iterator it = find(k);

    if (it != end()) {
        return it->second;
    }         
    std::pair<iterator, bool> result = insert(std::make_pair(k, Data()));
    return result.first->second;  
}


template <typename Key, typename Data>
typename Map<Key, Data>::Node* 
Map<Key, Data>::rotateRight(Node* a)
{
    Node* b = a->left;
    Node* T2 = b->right;

    a->left = T2;
    b->right = a;

    rotateHelper(a, b, T2);
    updateHeight(a);
    updateHeight(b);

    if (a->right == sentinel_) {
        b->right = a;
        a->right = sentinel_;
        sentinel_->parent = a;
    }

    return b;
} 

template <typename Key, typename Data>
void
Map<Key, Data>::rotateHelper(Node* a, Node* b, Node* T2)
{
    if (T2 != NULL) T2->parent = a;

    b->parent = a->parent;

    if (a->parent != NULL) {
        if (a->parent->left == a) {
            a->parent->left = b;
        } else {
            a->parent->right = b;
        }
    } else {
        root_ = b; 
    }

    a->parent = b;
}


template <typename Key, typename Data>
typename Map<Key, Data>::Node*
Map<Key, Data>::rotateLeft(Node* a)
{
    Node* b = a->right;
    Node* T2 = b->left; 
    
    b->left = a;
    a->right = T2;

    rotateHelper(a, b, T2);
    updateHeight(a);
    updateHeight(b);

    if (b->right == sentinel_) {
        sentinel_->parent = b;
    }


    return b;
}

template <typename Key, typename Data>
int
Map<Key, Data>::height(Node* node) const
{
    return node != NULL && node != sentinel_ ? node->height : 0;
}

template <typename Key, typename Data>
void 
Map<Key, Data>::updateHeight(Node* node) const
{
    if (node != NULL && node != sentinel_) {
        const int heightLeft = height(node->left);
        const int heightRight= height(node->right);
        node->height = (heightLeft > heightRight ? heightLeft : heightRight) + 1;
    }
}

template <typename Key, typename Data>
typename Map<Key, Data>::Node*
Map<Key, Data>::balance(Node* p)
{
    updateHeight(p); 

    if (getBalance(p) > 1) { 
        if (getBalance(p->left) < 0) { 
            p->left = rotateLeft(p->left);
        }
        return rotateRight(p);
    }
    
    if (getBalance(p) < -1) { 
        if (getBalance(p->right) > 0) { 
            p->right = rotateRight(p->right);
        }
        return rotateLeft(p);
    }

    if (p->parent == NULL) {
        root_ = p;
    }
    
    return p;
}

template <typename Key, typename Data>
int
Map<Key, Data>::getBalance(Node* node) const 
{
    return node != NULL ? height(node->left) - height(node->right) : 0;
}


template <typename Key, typename Data>
typename Map<Key, Data>::size_type
Map<Key, Data>::erase(const key_type& key) 
{
    iterator it = find(key);
    if (NULL == it.ptr_ || key != it.ptr_->data.first) return 0;
    erase(it);
    return 1;
}

template <typename Key, typename Data>
bool
Map<Key, Data>::operator==(const Map<Key, Data>& rhv) const
{
    if (this == &rhv) return true;
    if (size() != rhv.size()) return false;
    const_iterator it1 = begin();
    const_iterator it2 = rhv.begin();
    for (; it1 != end(); ++it1, ++it2) {
        if(*it1 != *it2) return false;
    }
    return true;
}

template <typename Key, typename Data>
bool
Map<Key, Data>::operator!=(const Map<Key, Data>& rhv) const
{
    return !(*this == rhv);
}

template <typename Key, typename Data>
bool
Map<Key, Data>::operator<(const Map<Key, Data>& rhv) const
{
    if (this == &rhv) return false;
    
    const_iterator it1 = begin();
    const_iterator it2 = rhv.begin();
    for (; it1 != end() && it2 != rhv.end(); ++it1, ++it2) {
        if (*it1 < *it2) return true;
        if (*it1 > *it2) return false;
    }
    return it1 == end() && it2 != rhv.end();
}

template <typename Key, typename Data>
bool
Map<Key, Data>::operator>=(const Map<Key, Data>& rhv) const
{ 
    return !(*this < rhv);
}

template <typename Key, typename Data>
bool
Map<Key, Data>::operator>(const Map<Key, Data>& rhv) const
{ 
    return (rhv < *this);
}

template <typename Key, typename Data>
bool
Map<Key, Data>::operator<=(const Map<Key, Data>& rhv) const
{ 
    return !(*this > rhv);
}

template <typename Key, typename Data>
typename Map<Key, Data>::iterator
Map<Key, Data>::find(const key_type& key) const
{
    Node* current = root_;
    while (current != sentinel_ && current != NULL) {
        if (key < current->data.first) { 
            current = current->left;
        } else if (key > current->data.first) {
            current = current->right;
        } else {
            return iterator(current);
        }
    }
    return end();
}

template <typename Key, typename Data>
typename Map<Key, Data>::iterator
Map<Key, Data>::lower_bound(const key_type& key) const
{
    Node* current = root_;
    Node* result = sentinel_;
    while (current != NULL && current != sentinel_) {
        if (current->data.first >= key) {
            result = current;
            current = current->left;
        } else {
            current = current->right;
        }
    }

    return iterator(result);
}

template <typename Key, typename Data>
typename Map<Key, Data>::iterator
Map<Key, Data>::upper_bound(const key_type& key) const
{
    Node* current = root_;
    Node* result = sentinel_;
    while (current != NULL && current != sentinel_) {
        if (key < current->data.first) {
            result = current;
            current = current->left;
        } else {
            current = current->right;
        }
    }

    return iterator(result);
}

template <typename Key, typename Data>
std::pair<typename Map<Key, Data>::iterator,
          typename Map<Key, Data>::iterator>
Map<Key, Data>::equal_range(const key_type& key) const
{
    return std::make_pair(lower_bound(key), upper_bound(key));
}

template <typename Key, typename Data>
typename Map<Key, Data>::size_type
Map<Key, Data>::count(const key_type& key) const
{
    return find(key) != end() ? 1 : 0;
}

template <typename Key, typename Data>
void
Map<Key, Data>::printInOrder(Node* node, std::ostream& out) const 
{
     if (NULL == node || node == sentinel_) {   
         return;
    }

    printInOrder(node->left, out);
    out << node->data.first << " ";
    printInOrder(node->right, out);
}

template <typename Key, typename Data>
void
Map<Key, Data>::printInOrder(std::ostream& out) const 
{
    printInOrder(root_, out);
    out << std::endl;
}


template <typename Key, typename Data>
void
Map<Key, Data>::printPreOrder(Node* node, std::ostream& out) const
{
    if (NULL == node || node == sentinel_) {  
         return;
    }
    out << node->data.first << " ";
    printPreOrder(node->left, out);
    printPreOrder(node->right, out);
}

template <typename Key, typename Data>
void
Map<Key, Data>::printPreOrder(std::ostream& out) const 
{
    printPreOrder(root_, out);
    out << std::endl;
}


template <typename Key, typename Data>
void
Map<Key, Data>::printPostOrder(Node* node, std::ostream& out) const
{
    if (NULL == node || node == sentinel_) {       
         return;
    }

    printPostOrder(node->left, out);
    printPostOrder(node->right, out);
    out << node->data.first << " ";
}

template <typename Key, typename Data>
void
Map<Key, Data>::printPostOrder(std::ostream& out) const 
{
    printPostOrder(root_, out);
    out << std::endl;
}


template <typename Key, typename Data>
void 
Map<Key, Data>::printLevelOrder(std::ostream& out) const
{
    if (NULL == root_) {
        return;
    }

    std::queue<Node*> q;
    q.push(root_);

    while (!q.empty()) {
        Node* current = q.front();
        q.pop();

        if (current == sentinel_) continue;

        out << current->data.first << " ";

        if (current->left) {
            q.push(current->left);
        }
        if (current->right) {
            q.push(current->right);
        }
    }
    out << std::endl;
}

template <typename Key, typename Data>
void 
Map<Key, Data>::printInOrderIterative(std::ostream& out) const 
{
    if (NULL == root_) {
        return;
    }

    std::stack<Node*> s;
    Node* current = root_;

    while (current != NULL || !s.empty()) {
        while (current != NULL) {
            s.push(current);
            current = current->left;
        }
        current = s.top();
        s.pop();

        if (current != sentinel_) {
            out << current->data.first << " ";
        }
        current = current->right;
    }
    out << std::endl;
}

template <typename Key, typename Data>
void 
Map<Key, Data>::printPreOrderIterative(std::ostream& out) const
{
    if (NULL == root_) {
        return;
    }

    std::stack<Node*> s;
    s.push(root_);

    while (!s.empty()) {
        Node* current = s.top();
        s.pop();

        if (current == sentinel_) continue;

        out << current->data.first << " ";

        if (current->right && current->right != sentinel_) {
            s.push(current->right);
        }
        if (current->left) {
            s.push(current->left);
        }
    }
    out << std::endl;
}

template <typename Key, typename Data>
void
Map<Key, Data>::printPostOrderIterative(std::ostream& out) const 
{
    if (NULL == root_) {
        return;
    }

    std::stack<Node*> s1, s2;
    s1.push(root_);

    while (!s1.empty()) {
        Node* current = s1.top();
        s1.pop();

        if (current == sentinel_) continue;

        s2.push(current);

        if (current->left) {
            s1.push(current->left);
        }
        
        if (current->right && current->right != sentinel_) {
            s1.push(current->right);
        }
    }

    while (!s2.empty()) {
        out << s2.top()->data.first << " ";
        s2.pop();
    }
    out << std::endl;
}

template <typename Key, typename Data>
bool
Map<Key, Data>::empty() const
{
    return NULL == root_ || root_ == sentinel_;
}

template <typename Key, typename Data>
void 
Map<Key, Data>::clear(Node* p)
{
    
    if (NULL == p || p == sentinel_) {
        return;
    }
    if (sentinel_->parent)
        sentinel_->parent->right = NULL;
    sentinel_->parent = NULL;

    clear(p->left);
    clear(p->right);

    delete p;
}

template <typename Key, typename Data>
void
Map<Key, Data>::const_iterator::createLeft(const value_type& value) 
{
    ptr_->left = new Node(value, ptr_);
}

template <typename Key, typename Data>
void
Map<Key, Data>::const_iterator::createRight(const value_type& value)
{
    ptr_->right = new Node(value, ptr_);
}

template <typename Key, typename Data>
typename Map<Key, Data>::reverse_iterator
Map<Key, Data>::rend() const
{
    return reverse_iterator(begin());
}

template <typename Key, typename Data>
typename Map<Key, Data>::reverse_iterator
Map<Key, Data>::rbegin() const
{
    return reverse_iterator(end());
}

template <typename Key, typename Data>
typename Map<Key, Data>::iterator
Map<Key, Data>::begin() const
{
    if (root_ == NULL) {
        return end();
    }
    return iterator(const_iterator::minNode(root_));
}

template <typename Key, typename Data>
typename Map<Key, Data>::iterator
Map<Key, Data>::end() const
{
    return iterator(sentinel_);
}


template <typename Key, typename Data>
void
Map<Key, Data>::transplant(Node* x, Node* y) 
{
    if (NULL == x->parent) {
        root_ = y;
        y->parent = NULL;
    } else if (x->parent->left == x) {
        x->parent->left = y;
    } else {
        x->parent->right = y;
    }

    if (y != NULL)  {
        y->parent = x->parent;
    }
}

template <typename Key, typename Data>
typename Map<Key, Data>::iterator
Map<Key, Data>::rootIt()
{
    return iterator(root_);
}

//////////////////////=====CONST_ITERATOR=====////////////////////////
template <typename Key, typename Data>
Map<Key, Data>::const_iterator::const_iterator()
    : ptr_(NULL)
{}

template <typename Key, typename Data>
Map<Key, Data>::const_iterator::const_iterator(const const_iterator& rhv)
    : ptr_(rhv.ptr_)
{}

template <typename Key, typename Data>
Map<Key, Data>::const_iterator::const_iterator(Node* p)
    : ptr_(p)
{}

template <typename Key, typename Data>
Map<Key, Data>::const_iterator::~const_iterator()
{
    ptr_ = NULL;
}

template <typename Key, typename Data>
typename Map<Key, Data>::const_reference
Map<Key, Data>::const_iterator::operator*() const
{
    assert(ptr_ != NULL);
    return ptr_->data;
}

template <typename Key, typename Data>
typename Map<Key, Data>::const_pointer
Map<Key, Data>::const_iterator::operator->() const
{
    assert(ptr_ != NULL);
    return &(ptr_->data);
}

template <typename Key, typename Data>
typename Map<Key, Data>::const_iterator&
Map<Key, Data>::const_iterator::operator=(const const_iterator& rhv)
{
    if (this == &rhv) return *this;
    ptr_ = rhv.ptr_;
    return *this;
}


template <typename Key, typename Data>
typename Map<Key, Data>::const_iterator&
Map<Key, Data>::const_iterator::operator++()
{
    if (NULL == ptr_) return *this;
    if (ptr_->right) {
        ptr_ = minNode(ptr_->right);
        return *this;
    } 
    Node* p = ptr_->parent;
    while (p != NULL && ptr_ == p->right) {
        ptr_ = p;
        p = p->parent;
    }
    ptr_ = p;
    return *this;
}

template <typename Key, typename Data>
typename Map<Key, Data>::Node*
Map<Key, Data>::const_iterator::minNode(Node* p)
{
    while (p != NULL && p->left != NULL) {
        p = p->left;
    }
    return p;
}

template <typename Key, typename Data>
typename Map<Key, Data>::const_iterator
Map<Key, Data>::const_iterator::operator++(int)
{
    const_iterator temp(*this); 
    ++(*this);                
    return temp;
}

template <typename Key, typename Data>
typename Map<Key, Data>::Node*
Map<Key, Data>::const_iterator::maxNode(Node* p)
{
    while (p != NULL && p->right)
        p = p->right;
    return p;
}

template <typename Key, typename Data>
typename Map<Key, Data>::const_iterator&
Map<Key, Data>::const_iterator::operator--()
{
    if (NULL == ptr_) return *this;

    if (ptr_->left != NULL) {
        ptr_ = maxNode(ptr_->left);
        return *this;
    }

    Node* p = ptr_->parent;
    while (p != NULL && ptr_ == p->left) {
        ptr_ = p;
        p = p->parent;
    }
    ptr_ = p;
    return *this;
}

template <typename Key, typename Data>
typename Map<Key, Data>::const_iterator
Map<Key, Data>::const_iterator::operator--(int)
{
    const_iterator temp(*this);
    --(*this);
    return temp;
}


template <typename Key, typename Data>
bool
Map<Key, Data>::const_iterator::operator==(const const_iterator& rhv) const
{
    return ptr_ == rhv.ptr_;
}

template <typename Key, typename Data>
bool
Map<Key, Data>::const_iterator::operator!=(const const_iterator& rhv) const
{
    return !(ptr_ == rhv.ptr_);
}

template <typename Key, typename Data>
typename Map<Key, Data>::const_iterator&
Map<Key, Data>::const_iterator::moveLeft()
{
    ptr_ = ptr_->left;
    return *this;
}

template <typename Key, typename Data>
typename Map<Key, Data>::const_iterator&
Map<Key, Data>::const_iterator::moveRight()
{
    ptr_ = ptr_->right;
    return *this;
}

template <typename Key, typename Data>
typename Map<Key, Data>::const_iterator&
Map<Key, Data>::const_iterator::moveParent()
{
    ptr_ = ptr_->parent;
    return *this;
}
////////////////////===== ITERATOR =====////////////////////////
template <typename Key, typename Data>
Map<Key, Data>::iterator::iterator() :
    const_iterator()
{}

template <typename Key, typename Data>
Map<Key, Data>::iterator::iterator(const iterator& rhv)
    : const_iterator(rhv)
{}

template <typename Key, typename Data>
Map<Key, Data>::iterator::iterator(Node* ptr)
    : const_iterator(ptr)
{}

template <typename Key, typename Data>
Map<Key, Data>::iterator::~iterator()
{}

template <typename Key, typename Data>
typename Map<Key, Data>::iterator&
Map<Key, Data>::iterator::operator=(const iterator& rhv)
{
    if (this == &rhv) return *this;
    this->ptr_ = rhv.ptr_;
    return *this;
}

template <typename Key, typename Data>
typename Map<Key, Data>::reference
Map<Key, Data>::iterator::operator*()
{
    return this->ptr_->data; 
}


template <typename Key, typename Data>
typename Map<Key, Data>::pointer
Map<Key, Data>::iterator::operator->() 
{
    return &this->ptr_->data;
}

template <typename Key, typename Data>
bool 
Map<Key, Data>::iterator::operator==(const iterator& rhv) const
{
    return this->ptr_ == rhv.ptr_;
}

template <typename Key, typename Data>
bool Map<Key, Data>::iterator::operator!=(const iterator& rhv) const 
{
    return !(this->ptr_ == rhv.ptr_);
}

template <typename Key, typename Data>
typename Map<Key, Data>::iterator&
Map<Key, Data>::iterator::operator++()
{
    ++static_cast<const_iterator&>(*this);
    return *this;
}

template <typename Key, typename Data>
typename Map<Key, Data>::iterator
Map<Key, Data>::iterator::operator++(int)
{
    iterator temp(*this);
    ++(*this);
    return temp;
}

template <typename Key, typename Data>
typename Map<Key, Data>::iterator&
Map<Key, Data>::iterator::operator--()
{
    --static_cast<const_iterator&>(*this);
    return *this;
}

template <typename Key, typename Data>
typename Map<Key, Data>::iterator
Map<Key, Data>::iterator::operator--(int)
{
    iterator temp(*this);
    --(*this);
    return temp;
}

template <typename Key, typename Data>
typename Map<Key, Data>::iterator&
Map<Key, Data>::iterator::moveLeft()
{
    this->ptr_ = this->ptr_->left;
    return *this;
}

template <typename Key, typename Data>
typename Map<Key, Data>::iterator&
Map<Key, Data>::iterator::moveRight()
{
    this->ptr_ = this->ptr_->right;
    return *this;
}

template <typename Key, typename Data>
typename Map<Key, Data>::iterator&
Map<Key, Data>::iterator::moveParent()
{
    this->ptr_ = this->ptr_->parent;
    return *this;
}

template <typename Key, typename Data>
typename Map<Key, Data>::iterator
Map<Key, Data>::iterator::firstLeftParent() const
{
    Node* current = this->ptr_;
    while (current && current->parent && current->parent->left == current) {
        current = current->parent;
    }
    return iterator(current ? current->parent : NULL);
}

template <typename Key, typename Data>
typename Map<Key, Data>::iterator
Map<Key, Data>::iterator::firstRightParent() const
{
    Node* current = this->ptr_;
    while (current && current->parent && current->parent->right == current) {
        current = current->parent;
    }
    return iterator(current ? current->parent : NULL);
}


////////////////////===== CONST_REVERSE_ITERATOR =====////////////////////////

template <typename Key, typename Data>
Map<Key, Data>::const_reverse_iterator::const_reverse_iterator()
    : current_()
{}

template <typename Key, typename Data>
Map<Key, Data>::const_reverse_iterator::const_reverse_iterator(const const_reverse_iterator& rhv)
    : current_(rhv.current_)
{}

template <typename Key, typename Data>
Map<Key, Data>::const_reverse_iterator::const_reverse_iterator(const const_iterator& it)
    : current_(it)
{}

template <typename Key, typename Data>
Map<Key, Data>::const_reverse_iterator::~const_reverse_iterator()
{}

template <typename Key, typename Data>
typename Map<Key, Data>::const_reference
Map<Key, Data>::const_reverse_iterator::operator*() const
{
  return *(this->current_);
}

template <typename Key, typename Data>
typename Map<Key, Data>::const_pointer
Map<Key, Data>::const_reverse_iterator::operator->() const 
{
    return &(**this);
}

template <typename Key, typename Data>
typename Map<Key, Data>::const_reverse_iterator& 
Map<Key, Data>::const_reverse_iterator::operator=(const const_reverse_iterator& rhv)
{
    if (this == &rhv) return *this;
    current_ = rhv.current_;
    return *this;
}

template <typename Key, typename Data>
typename Map<Key, Data>::const_reverse_iterator& 
Map<Key, Data>::const_reverse_iterator::operator++() 
{ 
    --current_;
    return *this;
}

template <typename Key, typename Data>
typename Map<Key, Data>::const_reverse_iterator 
Map<Key, Data>::const_reverse_iterator::operator++(int) 
{ 
    const_reverse_iterator temp(*this);
    --current_;
    return temp; 
}

template <typename Key, typename Data>
typename Map<Key, Data>::const_reverse_iterator& 
Map<Key, Data>::const_reverse_iterator::operator--()
{ 
    ++current_;
    return *this;
}

template <typename Key, typename Data>
typename Map<Key, Data>::const_reverse_iterator
Map<Key, Data>::const_reverse_iterator::operator--(int)
{ 
    const_reverse_iterator temp(*this);
    ++current_;
    return temp;
}

template <typename Key, typename Data>
bool
Map<Key, Data>::const_reverse_iterator::operator==(const const_reverse_iterator& rhv) const
{
    return current_ == rhv.current_;
}

template <typename Key, typename Data>
bool
Map<Key, Data>::const_reverse_iterator::operator!=(const const_reverse_iterator& rhv) const
{
    return current_ != rhv.current_;
}

// ================= reverse_iterator =================
template <typename Key, typename Data>
Map<Key, Data>::reverse_iterator::reverse_iterator()
    : const_reverse_iterator()
{}

template <typename Key, typename Data>
Map<Key, Data>::reverse_iterator::reverse_iterator(const reverse_iterator& rhv)
    : const_reverse_iterator(rhv.current_)
{}

template <typename Key, typename Data>
Map<Key, Data>::reverse_iterator::reverse_iterator(const iterator& it)
    : const_reverse_iterator(it)
{}

template <typename Key, typename Data>
Map<Key, Data>::reverse_iterator::~reverse_iterator()
{}

template <typename Key, typename Data>
typename Map<Key, Data>::reverse_iterator&
Map<Key, Data>::reverse_iterator::operator=(const reverse_iterator& rhv)
{
    this->current_ = rhv.current_;
    return *this;
}

template <typename Key, typename Data>
typename Map<Key, Data>::reference
Map<Key, Data>::reverse_iterator::operator*()
{
 return *(static_cast<iterator&>(this->current_));
}

template <typename Key, typename Data>
typename Map<Key, Data>::pointer
Map<Key, Data>::reverse_iterator::operator->()
{
    return &(**this);
}

template <typename Key, typename Data>
typename Map<Key, Data>::reverse_iterator&
Map<Key, Data>::reverse_iterator::operator++()
{
    --this->current_;
    return *this;
}

template <typename Key, typename Data>
typename Map<Key, Data>::reverse_iterator
Map<Key, Data>::reverse_iterator::operator++(int)
{
    reverse_iterator temp = *this;
    --this->current_;
    return temp;
}

template <typename Key, typename Data>
typename Map<Key, Data>::reverse_iterator&
Map<Key, Data>::reverse_iterator::operator--()
{
    ++this->current_;
    return *this;
}

template <typename Key, typename Data>
typename Map<Key, Data>::reverse_iterator
Map<Key, Data>::reverse_iterator::operator--(int)
{
    reverse_iterator temp = *this;
    ++this->current_;
    return temp;
}


#endif /// __MAP_CPP__
