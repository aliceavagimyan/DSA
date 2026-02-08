#ifndef __LIST_HPP__
#define __LIST_HPP__

#include <cstddef>

template <typename T>
class List
{

public:
    typedef T&             reference;
    typedef const T&       const_reference;
    typedef T              value_type;
    typedef size_t         size_type;
    typedef std::ptrdiff_t difference_type;
    typedef T* pointer;
    typedef const T* const_pointer;

private:
    struct Node {
        Node(const_reference value1 = T(), Node* prev1 = NULL, Node* next1 = NULL)
            : value(value1), prev(prev1), next(next1) {}
        value_type value;
        Node* prev;
        Node* next;
    };

public:
    class const_iterator {  
        friend class List<T>;
        public:
            const_iterator();
            const_iterator(const const_iterator& rhv);
            ~const_iterator();

            const_iterator& operator=(const const_iterator& rhv);
            const_reference operator*() const;
            Node* operator->() const;
            const_iterator& operator++();
            const_iterator  operator++(int);
            const_iterator& operator--();
            const_iterator  operator--(int);

            bool operator==(const const_iterator& rhv) const;
            bool operator!=(const const_iterator& rhv) const;

        protected:
            Node* getPtr() const;

        private:
            explicit const_iterator(Node* node);

        private:
            Node* ptr_;
    };

public:
    class iterator : public const_iterator {
        friend class List<T>;
        public:
            iterator();
            iterator(const iterator& rhv);
            ~iterator();

            iterator operator++(int);
            iterator& operator++();
            iterator& operator--();
            iterator operator--(int);
            reference operator*() const;
            Node* operator->() const;
            
            bool operator==(const iterator& rhv) const;
            bool operator!=(const iterator& rhv) const;


        private:
            explicit iterator(Node* node);
    };

public:
    class const_reverse_iterator{
        friend class List<T>;
        public:
            const_reverse_iterator();
            const_reverse_iterator(const const_reverse_iterator& rhv);
            ~const_reverse_iterator();

            const_reverse_iterator& operator=(const const_reverse_iterator& rhv);
            const_reference operator*() const;
            Node* operator->() const;
            const_reverse_iterator& operator++();
            const_reverse_iterator  operator++(int);
            const_reverse_iterator& operator--();
            const_reverse_iterator  operator--(int);

            bool operator==(const const_reverse_iterator& rhv) const;
            bool operator!=(const const_reverse_iterator& rhv) const;

        protected:
            Node* getPtr() const;

        private:
            explicit const_reverse_iterator(Node* node);

        private:
            Node* ptr_;
    };

public:
    class reverse_iterator : public const_reverse_iterator {
        friend class List<T>;
        public:
            reverse_iterator();
            reverse_iterator(const reverse_iterator& rhv);
            ~reverse_iterator();

            reverse_iterator operator++(int);
            reverse_iterator& operator++();
            reverse_iterator& operator--();
            reverse_iterator operator--(int);
            reference operator*() const;
            Node* operator->() const;
            
            bool operator==(const reverse_iterator& rhv) const;
            bool operator!=(const reverse_iterator& rhv) const;

        private:
            explicit reverse_iterator(Node* node);
    };

public:
    List(size_type count = 0, const_reference value = T());
    List(const int count, const_reference value);
    template <typename InputIterator>
    List(InputIterator first, InputIterator last);
    List(const List<T>& rhv);
    ~List();

    void push_back(const_reference value);
    void push_front(const_reference value);
    void pop_back();
    bool empty() const;

    iterator insert(iterator position, const_reference value);
    void insert(iterator position, const size_type count, const_reference value);
    void insert(iterator position, const int count, const_reference value);
    template <typename InputIterator>
    void insert(iterator position, InputIterator first, InputIterator last);

    iterator erase(iterator position);
    iterator erase(iterator first, iterator last);

    void splice(iterator position, List<T>& other);
    void splice(iterator position, List<T>& other, iterator i);
    void splice(iterator position, List<T>& other, iterator first, iterator last);

    size_type size() const;
    void clear();
    void resize(const size_type count, const_reference value = T());
    
    List<T>& operator=(const List<T>& rhv);
    bool operator==(const List<T>& rhv) const;
    bool operator!=(const List<T>& rhv) const;
    bool operator<(const List<T>& rhv)  const;
    bool operator>(const List<T>& rhv)  const;
    bool operator<=(const List<T>& rhv) const;
    bool operator>=(const List<T>& rhv) const;
    
    const_iterator begin() const;
    const_iterator end()   const;
    const_reverse_iterator rbegin() const;
    const_reverse_iterator rend()   const;
    iterator begin();
    iterator end(); 
    reverse_iterator rbegin();
    reverse_iterator rend();


private:
    void createSentinel();
private:
    Node* begin_;
    Node* end_;
};


#include "../templates/List.cpp"

#endif ///__LIST_HPP__
