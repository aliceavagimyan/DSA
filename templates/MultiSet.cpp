#ifndef __MULTI_SET_CPP__
#define __MULTI_SET_CPP__

#include "../headers/MultiSet.hpp"

template <typename Data>
MultiSet<Data>::MultiSet()
    : root_(NULL)
{
    createSentinel();
}


template <typename Data>
template <class InputIterator>
MultiSet<Data>::MultiSet(InputIterator first, InputIterator last)
    : root_(NULL)
{
    createSentinel();
    insert(first, last);
    attachSentinel();
}


template <typename Data>
MultiSet<Data>::MultiSet(const MultiSet<Data>& rhv)
    : root_(NULL)
{
    createSentinel();
    root_ = copyHelper(rhv.root_, rhv.sentinel_);
    attachSentinel(); 
}

template <typename Data>
MultiSet<Data>&
MultiSet<Data>::operator=(const MultiSet<Data>& rhv)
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


template <typename Data>
MultiSet<Data>::~MultiSet()
{
   
    clear(root_);
    delete sentinel_;
    root_ = NULL;
    sentinel_ = NULL;
}

template <typename Data>
void 
MultiSet<Data>::attachSentinel()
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

template <typename Data>
void
MultiSet<Data>::createSentinel()
{
    sentinel_ = new Node(Data(), NULL, NULL, NULL, 0);
}

template <typename Data>
typename MultiSet<Data>::Node*
MultiSet<Data>::copyHelper(const Node* rhv, const Node* rhvSentinel)
{

    if (NULL == rhv || rhv == rhvSentinel) return NULL;

    Node* node = new Node(rhv->data);
    node->left  = copyHelper(rhv->left, rhvSentinel);
    node->right = copyHelper(rhv->right, rhvSentinel);

    if (node->left != NULL)  node->left->parent  = node;
    if (node->right != NULL) node->right->parent = node;

    return node;
}


template <typename Data>
typename MultiSet<Data>::size_type
MultiSet<Data>::countNodes(Node* node) const
{
    if (NULL == node || node == sentinel_) return 0;
    return 1 + countNodes(node->left) + countNodes(node->right);
}

template <typename Data>
typename MultiSet<Data>::size_type
MultiSet<Data>::size() const
{
    return countNodes(root_);
}

template <typename Data>
typename MultiSet<Data>::iterator
MultiSet<Data>::insert(const value_type& value)
{
    const std::pair<typename MultiSet<Data>::iterator, bool> result = insertHelper(iterator(root_), value);
    return result.first;
}

template <typename Data>
std::pair<typename MultiSet<Data>::iterator, bool>
MultiSet<Data>::insertHelper(iterator it, const value_type& value)
{
    if (empty()) {
        root_ = new Node(value);
        attachSentinel();
        return std::make_pair(begin(), true);
    }
    goUp(it, value);
    const bool inserted = goDownAndInsert(it, value);
   
    if (inserted) {
        Node* p = it.ptr_;  
        reBalance(p);
        attachSentinel();
    }  
    return std::make_pair(it, inserted);
}

template <typename Data>
void
MultiSet<Data>::reBalance(Node* p)
{
    while (p != NULL) {
        p = balance(p);
        p = p->parent;
    }
}

template <typename Data>
bool
MultiSet<Data>::goDownAndInsert(iterator& it, const value_type& value)
{
    if (it.ptr_ != NULL && value < *it) {
        if (NULL == it.ptr_->left) {
            it.createLeft(value);
            it.moveLeft();
            return true;
        }
        return goDownAndInsert(it.moveLeft(), value);
    } 
    if (it.ptr_ != NULL && value >= *it) {
        if (NULL == it.ptr_->right || it.ptr_->right == sentinel_) {
            it.createRight(value);
            it.moveRight();
            return true;
        }
        return goDownAndInsert(it.moveRight(), value);
    }
    return false;
}

template <typename Data>
void
MultiSet<Data>::goUp(iterator& it, const value_type& x)
{
    if (NULL == it.ptr_->parent) return;
    const const_iterator temp = (x < *it) 
                              ? it.firstLeftParent()
                              : it.firstRightParent();

    const bool isRightPlace = (x < *it) 
                            ? (*temp < x) 
                            : (*temp >= x);  
    it.ptr_ = temp.ptr_;
    if (isRightPlace) { 
        return;
    }
    goUp(it, x);

}

template <typename Data>
template <class InputIterator>
void
MultiSet<Data>::insert(InputIterator first, InputIterator last)
{
    for (; first != last; ++first) {
        insert(*first); 
    }
}

template <typename Data>
typename MultiSet<Data>::iterator
MultiSet<Data>::insert(iterator pos, const value_type& value)
{
    return insertHelper(pos, value).first;
}

template <typename Data>
void
MultiSet<Data>::erase(iterator position)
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
        Node* placeNode = MultiSet<Data>::const_iterator::minNode(eraseNode->right);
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

template <typename Data>
void 
MultiSet<Data>::erase(iterator first, iterator last)
{
  
    MultiSet<Data>::iterator next = first;
    while (first != last) {
        ++next;
        erase(first); 
        first = next;
    }
}


template <typename Data>
typename MultiSet<Data>::Node* 
MultiSet<Data>::rotateRight(Node* a)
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

template <typename Data>
void
MultiSet<Data>::rotateHelper(Node* a, Node* b, Node* T2)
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


template <typename Data>
typename MultiSet<Data>::Node*
MultiSet<Data>::rotateLeft(Node* a)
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

template <typename Data>
int
MultiSet<Data>::height(Node* node) const
{
    return node != NULL && node != sentinel_ ? node->height : 0;
}

template <typename Data>
void 
MultiSet<Data>::updateHeight(Node* node) const
{
    if (node != NULL) {
        const int heightLeft = height(node->left);
        const int heightRight= height(node->right);
        node->height = (heightLeft > heightRight ? heightLeft : heightRight) + 1;
    }
}

template <typename Data>
typename MultiSet<Data>::Node*
MultiSet<Data>::balance(Node* p)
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

template <typename Data>
int
MultiSet<Data>::getBalance(Node* node) const 
{
    return node != NULL ? height(node->left) - height(node->right) : 0;
}

template <typename Data>
typename MultiSet<Data>::size_type
MultiSet<Data>::erase(const key_type& key) 
{
    std::pair<iterator, iterator> range = equal_range(key);
    size_type count = 0;

    for (iterator it = range.first; it != range.second; ) {
        erase(it++);
        ++count;
    }

    return count;
}


template <typename Data>
bool
MultiSet<Data>::operator==(const MultiSet<Data>& rhv) const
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

template <typename Data>
bool
MultiSet<Data>::operator!=(const MultiSet<Data>& rhv) const
{
    return !(*this == rhv);
}

template <typename Data>
bool
MultiSet<Data>::operator<(const MultiSet<Data>& rhv) const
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

template <typename Data>
bool
MultiSet<Data>::operator>=(const MultiSet<Data>& rhv) const
{ 
    return !(*this < rhv);
}

template <typename Data>
bool
MultiSet<Data>::operator>(const MultiSet<Data>& rhv) const
{ 
    return (rhv < *this);
}

template <typename Data>
bool
MultiSet<Data>::operator<=(const MultiSet<Data>& rhv) const
{ 
    return !(*this > rhv);
}

template <typename Data>
typename MultiSet<Data>::iterator
MultiSet<Data>::find(const key_type& key) const
{
    Node* current = root_;
    while (current != sentinel_) {
        if (key < current->data) { 
            current = current->left;
        } else if (key > current->data) {
            current = current->right;
        } else {
            return iterator(current);
        }
    }
    return end();
}

template <typename Data>
typename MultiSet<Data>::iterator
MultiSet<Data>::lower_bound(const key_type& key) const
{
    Node* current = root_;
    Node* result = sentinel_;
    while (current != NULL && current != sentinel_) {
        if (current->data >= key) {
            result = current;
            current = current->left;
        } else {
            current = current->right;
        }
    }

    return iterator(result);
}

template <typename Data>
typename MultiSet<Data>::iterator
MultiSet<Data>::upper_bound(const key_type& key) const
{
    Node* current = root_;
    Node* result = sentinel_;
    while (current != NULL && current != sentinel_) {
        if (key < current->data) {
            result = current;
            current = current->left;
        } else {
            current = current->right;
        }
    }

    return iterator(result);
}

template <typename Data>
std::pair<typename MultiSet<Data>::iterator,
          typename MultiSet<Data>::iterator>
MultiSet<Data>::equal_range(const key_type& key) const
{
    return std::make_pair(lower_bound(key), upper_bound(key));
}

template <typename Data>
typename MultiSet<Data>::size_type
MultiSet<Data>::count(const key_type& key) const
{
    std::pair<iterator, iterator> range = equal_range(key);
    size_type count = 0;
    for (iterator it = range.first; it != range.second; ++it) {
        ++count;
    }
    return count;
}

template <typename Data>
void
MultiSet<Data>::printInOrder(Node* node, std::ostream& out) const 
{
    if (NULL == node || node == sentinel_) {
        return;
    }

    printInOrder(node->left, out);
    out << node->data << " ";
    printInOrder(node->right, out);
}

template <typename Data>
void
MultiSet<Data>::printInOrder(std::ostream& out) const 
{
    printInOrder(root_, out);
    out << std::endl;
}


template <typename Data>
void
MultiSet<Data>::printPreOrder(Node* node, std::ostream& out) const
{
    if (NULL == node || node == sentinel_) {
        return;
    }
    out << node->data << " ";
    printPreOrder(node->left, out);
    printPreOrder(node->right, out);
}

template <typename Data>
void
MultiSet<Data>::printPreOrder(std::ostream& out) const 
{
    printPreOrder(root_, out);
    out << std::endl;
}


template <typename Data>
void
MultiSet<Data>::printPostOrder(Node* node, std::ostream& out) const
{
    if (NULL == node || node == sentinel_) {
        return;
    }

    printPostOrder(node->left, out);
    printPostOrder(node->right, out);
    out << node->data << " ";
}

template <typename Data>
void
MultiSet<Data>::printPostOrder(std::ostream& out) const 
{
    printPostOrder(root_, out);
    out << std::endl;
}


template <typename Data>
void 
MultiSet<Data>::printLevelOrder(std::ostream& out) const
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
        out << current->data << " ";

        if (current->left) {
            q.push(current->left);
        }
        if (current->right && current->right != sentinel_) {
            q.push(current->right);
        }
    }
    out << std::endl;
}

template <typename Data>
void 
MultiSet<Data>::printInOrderIterative(std::ostream& out) const 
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
            out << current->data << " ";
        }

        current = current->right;
    }
    out << std::endl;
}

template <typename Data>
void 
MultiSet<Data>::printPreOrderIterative(std::ostream& out) const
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

        out << current->data << " ";

        if (current->right && current->right != sentinel_) {
            s.push(current->right);
        }
        if (current->left && current->right) {
            s.push(current->left);
        }
    }
    out << std::endl;
}

template <typename Data>
void
MultiSet<Data>::printPostOrderIterative(std::ostream& out) const 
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
        out << s2.top()->data << " ";
        s2.pop();
    }
    out << std::endl;
}

template <typename Data>
bool
MultiSet<Data>::empty() const
{
    return NULL == root_ || root_ == sentinel_;
}

template <typename Data>
void 
MultiSet<Data>::clear(Node* p)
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

template <typename Data>
void
MultiSet<Data>::const_iterator::createLeft(const value_type& value) 
{
    ptr_->left = new Node(value, ptr_);
}

template <typename Data>
void
MultiSet<Data>::const_iterator::createRight(const value_type& value)
{
    ptr_->right = new Node(value, ptr_);
}

template <typename Data>
typename MultiSet<Data>::reverse_iterator
MultiSet<Data>::rend() const
{
    return reverse_iterator(begin());
}


template <typename Data>
typename MultiSet<Data>::reverse_iterator
MultiSet<Data>::rbegin() const
{
    if (root_ == NULL) {
        return rend();
    }
    iterator it(const_iterator::maxNode(root_));
    return reverse_iterator(it);
}

template <typename Data>
typename MultiSet<Data>::iterator
MultiSet<Data>::begin() const
{
    if (root_ == NULL) {
        return end();
    }
    return iterator(const_iterator::minNode(root_));
}

template <typename Data>
typename MultiSet<Data>::iterator
MultiSet<Data>::end() const
{
    return iterator(sentinel_);
}


template <typename Data>
void
MultiSet<Data>::transplant(Node* x, Node* y) 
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

template <typename Data>
typename MultiSet<Data>::iterator
MultiSet<Data>::rootIt()
{
    return iterator(root_);
}


//////////////////////////===== CONST_ITERATOR =====/////////////////////

template <typename Data>
MultiSet<Data>::const_iterator::const_iterator()
    : ptr_(NULL)
{}

template <typename Data>
MultiSet<Data>::const_iterator::const_iterator(const const_iterator& rhv)
    : ptr_(rhv.ptr_)
{}

template <typename Data>
MultiSet<Data>::const_iterator::const_iterator(Node* p)
    : ptr_(p)
{}

template <typename Data>
MultiSet<Data>::const_iterator::~const_iterator()
{
    ptr_ = NULL;
}

template <typename Data>
typename MultiSet<Data>::const_reference
MultiSet<Data>::const_iterator::operator*() const
{
    return ptr_->data;
}

template <typename Data>
typename MultiSet<Data>::const_pointer
MultiSet<Data>::const_iterator::operator->() const
{
    return &(ptr_->data);
}

template <typename Data>
typename MultiSet<Data>::const_iterator&
MultiSet<Data>::const_iterator::operator=(const const_iterator& rhv)
{
    if (this == &rhv) return *this;
    ptr_ = rhv.ptr_;
}


template <typename Data>
typename MultiSet<Data>::const_iterator&
MultiSet<Data>::const_iterator::operator++()
{
    if (!ptr_) return *this;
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

template <typename Data>
typename MultiSet<Data>::Node*
MultiSet<Data>::const_iterator::minNode(Node* p)
{
    while (p->left != NULL) {
        p = p->left;
    }
    return p;
}

template <typename Data>
typename MultiSet<Data>::const_iterator
MultiSet<Data>::const_iterator::operator++(int)
{
    const_iterator temp(*this); 
    ++(*this);                
    return temp;
}

template <typename Data>
typename MultiSet<Data>::Node*
MultiSet<Data>::const_iterator::maxNode(Node* p)
{
    while (p && p->right)
        p = p->right;
    return p;
}

template <typename Data>
typename MultiSet<Data>::const_iterator&
MultiSet<Data>::const_iterator::operator--()
{
    if (!ptr_) return *this;

    if (ptr_->left) {
        ptr_ = maxNode(ptr_->left);
        return *this;
    }

    Node* p = ptr_->parent;
    while (p && ptr_ == p->left) {
        ptr_ = p;
        p = p->parent;
    }
    ptr_ = p;
    return *this;
}

template <typename Data>
typename MultiSet<Data>::const_iterator
MultiSet<Data>::const_iterator::operator--(int)
{
    const_iterator temp(*this);
    --(*this);
    return temp;
}


template <typename Data>
bool
MultiSet<Data>::const_iterator::operator==(const const_iterator& rhv) const
{
    return ptr_ == rhv.ptr_;
}

template <typename Data>
bool
MultiSet<Data>::const_iterator::operator!=(const const_iterator& rhv) const
{
    return !(ptr_ == rhv.ptr_);
}

template <typename Data>
typename MultiSet<Data>::const_iterator&
MultiSet<Data>::const_iterator::moveLeft()
{
    ptr_ = ptr_->left;
    return *this;
}

template <typename Data>
typename MultiSet<Data>::const_iterator&
MultiSet<Data>::const_iterator::moveRight()
{
    ptr_ = ptr_->right;
    return *this;
}

template <typename Data>
typename MultiSet<Data>::const_iterator&
MultiSet<Data>::const_iterator::moveParent()
{
    ptr_ = ptr_->parent;
    return *this;
}


/////////////////////===== ITERATOR ===== ////////////////////////////
template <typename Data>
MultiSet<Data>::iterator::iterator() :
    const_iterator()
{}

template <typename Data>
MultiSet<Data>::iterator::iterator(const iterator& rhv)
    : const_iterator(rhv)
{}

template <typename Data>
MultiSet<Data>::iterator::iterator(Node* ptr)
    : const_iterator(ptr)
{}

template <typename Data>
MultiSet<Data>::iterator::~iterator()
{}

template <typename Data>
typename MultiSet<Data>::iterator&
MultiSet<Data>::iterator::operator=(const iterator& rhv)
{
    if (this == &rhv) return *this;
    this->ptr_ = rhv.ptr_;
    return *this;
}

template <typename Data>
typename MultiSet<Data>::reference
MultiSet<Data>::iterator::operator*()
{
    return this->ptr_->data; 
}


template <typename Data>
typename MultiSet<Data>::pointer
MultiSet<Data>::iterator::operator->() 
{
    return &this->ptr_->data;
}

template <typename Data>
bool 
MultiSet<Data>::iterator::operator==(const iterator& rhv) const
{
    return this->ptr_ == rhv.ptr_;
}

template <typename Data>
bool MultiSet<Data>::iterator::operator!=(const iterator& rhv) const 
{
    return !(this->ptr_ == rhv.ptr_);
}

template <typename Data>
typename MultiSet<Data>::iterator&
MultiSet<Data>::iterator::operator++()
{
    ++static_cast<const_iterator&>(*this);
    return *this;
}

template <typename Data>
typename MultiSet<Data>::iterator
MultiSet<Data>::iterator::operator++(int)
{
    iterator temp(*this);
    ++(*this);
    return temp;
}

template <typename Data>
typename MultiSet<Data>::iterator&
MultiSet<Data>::iterator::operator--()
{
    --static_cast<const_iterator&>(*this);
    return *this;
}

template <typename Data>
typename MultiSet<Data>::iterator
MultiSet<Data>::iterator::operator--(int)
{
    iterator temp(*this);
    --(*this);
    return temp;
}

template <typename Data>
typename MultiSet<Data>::iterator&
MultiSet<Data>::iterator::moveLeft()
{
    this->ptr_ = this->ptr_->left;
    return *this;
}

template <typename Data>
typename MultiSet<Data>::iterator&
MultiSet<Data>::iterator::moveRight()
{
    this->ptr_ = this->ptr_->right;
    return *this;
}

template <typename Data>
typename MultiSet<Data>::iterator&
MultiSet<Data>::iterator::moveParent()
{
    this->ptr_ = this->ptr_->parent;
    return *this;
}

template <typename Data>
typename MultiSet<Data>::iterator
MultiSet<Data>::iterator::firstLeftParent() const
{
    Node* current = this->ptr_;
    while (current && current->parent && current->parent->left == current) {
        current = current->parent;
    }
    return iterator(current ? current->parent : NULL);
}

template <typename Data>
typename MultiSet<Data>::iterator
MultiSet<Data>::iterator::firstRightParent() const
{
    Node* current = this->ptr_;
    while (current && current->parent && current->parent->right == current) {
        current = current->parent;
    }
    return iterator(current ? current->parent : NULL);
}


////////////////////===== CONST_REVERSE_ITERATOR =====////////////////////////

template <typename Data>
MultiSet<Data>::const_reverse_iterator::const_reverse_iterator()
    : current_()
{}

template <typename Data>
MultiSet<Data>::const_reverse_iterator::const_reverse_iterator(const const_reverse_iterator& rhv)
    : current_(rhv.current_)
{}

template <typename Data>
MultiSet<Data>::const_reverse_iterator::const_reverse_iterator(const const_iterator& it)
    : current_(it)
{}

template <typename Data>
MultiSet<Data>::const_reverse_iterator::~const_reverse_iterator()
{}

template <typename Data>
typename MultiSet<Data>::const_reference
MultiSet<Data>::const_reverse_iterator::operator*() const
{
  return *(this->current_);
}

template <typename Data>
typename MultiSet<Data>::const_pointer
MultiSet<Data>::const_reverse_iterator::operator->() const 
{
    return &(**this);
}

template <typename Data>
typename MultiSet<Data>::const_reverse_iterator& 
MultiSet<Data>::const_reverse_iterator::operator=(const const_reverse_iterator& rhv)
{
    if (this == &rhv) return *this;
    current_ = rhv.current_;
    return *this;
}

template <typename Data>
typename MultiSet<Data>::const_reverse_iterator& 
MultiSet<Data>::const_reverse_iterator::operator++() 
{ 
    --current_;
    return *this;
}

template <typename Data>
typename MultiSet<Data>::const_reverse_iterator 
MultiSet<Data>::const_reverse_iterator::operator++(int) 
{ 
    const_reverse_iterator temp(*this);
    --current_;
    return temp; 
}

template <typename Data>
typename MultiSet<Data>::const_reverse_iterator& 
MultiSet<Data>::const_reverse_iterator::operator--()
{ 
    ++current_;
    return *this;
}

template <typename Data>
typename MultiSet<Data>::const_reverse_iterator
MultiSet<Data>::const_reverse_iterator::operator--(int)
{ 
    const_reverse_iterator temp(*this);
    ++current_;
    return temp;
}

template <typename Data>
bool
MultiSet<Data>::const_reverse_iterator::operator==(const const_reverse_iterator& rhv) const
{
    return current_ == rhv.current_;
}

template <typename Data>
bool
MultiSet<Data>::const_reverse_iterator::operator!=(const const_reverse_iterator& rhv) const
{
    return current_ != rhv.current_;
}

// ================= reverse_iterator =================
template <typename Data>
MultiSet<Data>::reverse_iterator::reverse_iterator()
    : const_reverse_iterator()
{}

template <typename Data>
MultiSet<Data>::reverse_iterator::reverse_iterator(const reverse_iterator& rhv)
    : const_reverse_iterator(rhv.current_)
{}

template <typename Data>
MultiSet<Data>::reverse_iterator::reverse_iterator(const iterator& it)
    : const_reverse_iterator(it)
{}

template <typename Data>
MultiSet<Data>::reverse_iterator::~reverse_iterator()
{}

template <typename Data>
typename MultiSet<Data>::reverse_iterator&
MultiSet<Data>::reverse_iterator::operator=(const reverse_iterator& rhv)
{
    this->current_ = rhv.current_;
    return *this;
}

template <typename Data>
typename MultiSet<Data>::reference
MultiSet<Data>::reverse_iterator::operator*()
{
 return *(static_cast<iterator&>(this->current_));
}

template <typename Data>
typename MultiSet<Data>::pointer
MultiSet<Data>::reverse_iterator::operator->()
{
    return &(**this);
}

template <typename Data>
typename MultiSet<Data>::reverse_iterator&
MultiSet<Data>::reverse_iterator::operator++()
{
    --this->current_;
    return *this;
}

template <typename Data>
typename MultiSet<Data>::reverse_iterator
MultiSet<Data>::reverse_iterator::operator++(int)
{
    reverse_iterator temp = *this;
    --this->current_;
    return temp;
}

template <typename Data>
typename MultiSet<Data>::reverse_iterator&
MultiSet<Data>::reverse_iterator::operator--()
{
    ++this->current_;
    return *this;
}

template <typename Data>
typename MultiSet<Data>::reverse_iterator
MultiSet<Data>::reverse_iterator::operator--(int)
{
    reverse_iterator temp = *this;
    ++this->current_;
    return temp;
}

#endif ///__MULTI_SET_CPP__
