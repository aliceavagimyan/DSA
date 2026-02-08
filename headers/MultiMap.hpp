#ifndef __MULTI_MAP_HPP__
#define __MULTI_MAP_HPP__

#include <cstddef>
#include <utility>
#include <iostream>
#include <queue>
#include <stack>

template <typename Key, typename Data>
class MultiMap
{
public:
    typedef Data mapped_type;
    typedef Key key_type;
    typedef std::pair<const Key, Data> value_type;
    typedef value_type& reference;
    typedef const value_type& const_reference;
    typedef value_type* pointer;
    typedef const value_type* const_pointer;
    typedef std::ptrdiff_t difference_type;
    typedef std::size_t size_type;  


    struct Node {
        Node(const value_type& data1,
                Node* parent1 = NULL,
                Node* left1   = NULL,
                Node* right1  = NULL,
                int height1   = 1)
            : data(data1) , parent(parent1), left(left1), right(right1), height(height1) {}

        value_type data;
        Node* parent;
        Node* left;
        Node* right;
        int height;
    };
    
    class const_iterator {
        friend class MultiMap<Key, Data>;

    private:
        static Node* minNode(Node* p);
        static Node* maxNode(Node* p);

    public:
        const_iterator();
        const_iterator(const const_iterator& rhv);
        ~const_iterator();

        const_reference operator*() const;
        const_pointer operator->()  const;
        
        const_iterator& operator=(const const_iterator& rhv);
        const_iterator& operator++();
        const_iterator operator++(int);
        const_iterator& operator--();
        const_iterator  operator--(int);

        bool operator==(const const_iterator&) const;
        bool operator!=(const const_iterator&) const; 

    private:
        explicit const_iterator(Node* p);
        void createLeft(const value_type& value);
        void createRight(const value_type& value);
        const_iterator& moveLeft();
        const_iterator& moveRight();
        const_iterator& moveParent();

    private:
        Node* ptr_;
    };

    class iterator : public const_iterator {
        friend class MultiMap<Key, Data>;
    public:
        iterator();
        iterator(const iterator& rhv);
        ~iterator();
        
        iterator& operator=(const iterator& rhv);

        reference operator*();
        pointer operator->();

        bool operator==(const iterator& rhv) const;
        bool operator!=(const iterator& rhv) const;

        iterator& operator++(); 
        iterator  operator++(int);
        iterator& operator--();
        iterator  operator--(int);

    private:
        explicit iterator(Node* p);
        iterator firstLeftParent()  const;
        iterator firstRightParent() const;
        iterator& moveLeft();
        iterator& moveRight();
        iterator& moveParent();

    };

    class const_reverse_iterator {
        friend class MultiMap<Key, Data>;
    public:
        const_reverse_iterator();
        const_reverse_iterator(const const_reverse_iterator& rhv);
        ~const_reverse_iterator();

        const_reference operator*() const;
        const_pointer operator->()  const;
        
        const_reverse_iterator& operator=(const const_reverse_iterator& rhv);
        const_reverse_iterator& operator++();
        const_reverse_iterator operator++(int);
        const_reverse_iterator& operator--();
        const_reverse_iterator  operator--(int);


        bool operator==(const const_reverse_iterator& rhv) const;
        bool operator!=(const const_reverse_iterator& rhv) const;

    private:
        explicit const_reverse_iterator(const const_iterator& it);
        const_iterator current_;
    };

    class reverse_iterator : public const_reverse_iterator {
        friend class MultiMap<Key, Data>;
    public:   
        reverse_iterator();
        reverse_iterator(const reverse_iterator& rhv);
        ~reverse_iterator();

        reference operator*();
        pointer operator->();

        reverse_iterator& operator=(const reverse_iterator& rhv);
        reverse_iterator& operator++();
        reverse_iterator operator++(int);
        reverse_iterator& operator--();
        reverse_iterator  operator--(int);

    private:
        explicit reverse_iterator(const iterator& it);
    };

public:
    MultiMap();
    template <class InputIterator>
    MultiMap(InputIterator first, InputIterator last);
    MultiMap(const MultiMap<Key, Data>& rhv);
    MultiMap& operator=(const MultiMap<Key, Data>& rhv);
    ~MultiMap();

    iterator insert(const value_type& value);
    template <typename InputIterator>
    void insert(InputIterator first, InputIterator last);
    iterator insert(iterator pos, const value_type& value);

    bool operator==(const MultiMap<Key, Data>& rhv) const;
    bool operator!=(const MultiMap<Key, Data>& rhv) const;
    bool operator<(const MultiMap<Key, Data>& rhv)  const;
    bool operator>(const MultiMap<Key, Data>& rhv)  const;
    bool operator<=(const MultiMap<Key, Data>& rhv) const;
    bool operator>=(const MultiMap<Key, Data>& rhv) const;

    void erase(iterator position);
    void erase(iterator first, iterator last);
    size_type erase(const key_type& key) ;

    size_type size() const;
    bool empty()     const;
    iterator begin() const;
    iterator end()   const;
    reverse_iterator rbegin() const;
    reverse_iterator rend()   const;
    
    iterator rootIt();
    
    iterator find(const key_type& key) const;
    iterator lower_bound(const key_type& key) const;
    iterator upper_bound(const key_type& key) const;
    size_type count(const key_type& key) const;
    std::pair<iterator, iterator> equal_range(const key_type& key) const;


    void printInOrder(std::ostream& out) const;
    void printPreOrder(std::ostream& out) const;
    void printPostOrder(std::ostream& out) const;
    void printLevelOrder(std::ostream& out) const;
   
    void printInOrderIterative(std::ostream& out) const;
    void printPostOrderIterative(std::ostream& out) const;
    void printPreOrderIterative(std::ostream& out) const;

private:
    void printInOrder(Node* node, std::ostream& out) const;
    void printPreOrder(Node* node, std::ostream& out) const;
    void printPostOrder(Node* node, std::ostream& out) const;
    void rotateHelper(Node* a, Node* b, Node* T2);

    Node* copyHelper(const Node* rhv, const Node* rhvSentinel);
    void createSentinel();
    void attachSentinel();

    void clear(Node* p);
    size_type countNodes(Node* node) const;
    int height(Node* node) const;
    int getBalance(Node* node) const;
    void updateHeight(Node* node) const;
    void reBalance(Node* p);

    Node* rotateLeft(Node* a);
    Node* rotateRight(Node* a);
    Node* balance(Node* p);
    bool goDownAndInsert(iterator& it, const value_type& value);
    void goUp(iterator& it, const value_type& x);
    std::pair<typename MultiMap<Key, Data>::iterator, bool> insertHelper(iterator it, const value_type& value);
    void transplant(Node* x, Node* y);

private:
    Node* root_;
    Node* sentinel_;

};

#include "../templates/MultiMap.cpp"

#endif /// __MULTI_MAP_HPP__
