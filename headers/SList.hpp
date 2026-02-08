#ifndef __SLIST_HPP__
#define __SLIST_HPP__

#include <cstdlib>


template <typename T>
class SList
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
        Node(const_reference value1 = T(), Node* next1 = NULL)
            : value(value1), next(next1) {}
        value_type value;
        Node* next;
    };

public:
    class const_iterator {
        friend class SList<T>;
    public:
        const_iterator();
        const_iterator(const const_iterator& rhv);
        ~const_iterator();

        const_iterator& operator=(const const_iterator& rhv);
        const_reference operator*() const;
        Node* operator->() const;
        const_iterator& operator++();
        const_iterator  operator++(int);
 
        bool operator==(const const_iterator& rhv) const;
        bool operator!=(const const_iterator& rhv) const;

    protected:
        Node* getPtr() const;
        explicit const_iterator(Node* node);

    private:
        Node* ptr_;
    };

public:
    class iterator : public const_iterator {
        friend class SList<T>;
        public:
            iterator();
            iterator(const iterator& rhv);
            ~iterator();

            iterator operator++(int);
            iterator& operator++();
            reference operator*() const;
            Node* operator->() const;
            
            bool operator==(const iterator& rhv) const;
            bool operator!=(const iterator& rhv) const;

        private:
            explicit iterator(Node* node);
    };

public:
    SList(const size_type count = 0, const_reference value = T());
    SList(const int count, const_reference value);
    template <typename InputIterator>
    SList(InputIterator first, InputIterator last);
    SList(const SList<T>& rhv);
    ~SList();
 
    void resize(const size_type count, const_reference value = T());
    void push_front(const_reference value);
    void pop_front();
    
    SList<T>& operator=(const SList<T>& rhv);
    bool operator==(const SList<T>& rhv) const;
    bool operator!=(const SList<T>& rhv) const;
    bool operator<(const SList<T>& rhv) const;
    bool operator>(const SList<T>& rhv) const;
    bool operator<=(const SList<T>& rhv) const;
    bool operator>=(const SList<T>& rhv) const;


    iterator insert_after(iterator position, const_reference value = T());
    void insert_after(iterator position, const size_type count, const_reference value);
    void insert_after(iterator position, const int count, const_reference value);
    template <typename InputIterator>
    void insert_after(iterator position, InputIterator first, InputIterator last);

    iterator insert(iterator pos, const_reference value);
    void insert(iterator pos, const size_type count, const_reference value);
    void insert(iterator pos, const int count, const_reference value);
    template <typename InputIterator>
    void insert(iterator pos, InputIterator first, InputIterator last);

    iterator erase_after(iterator position);
    iterator erase_after(iterator before_first, iterator last);
    iterator erase(iterator pos);
    iterator erase(iterator first, iterator last);

    void splice_after(iterator pos, iterator prev);
    void splice_after(iterator pos, iterator before_first, iterator before_last);
    void splice(iterator position, SList& L);
    void splice(iterator position, SList& L, iterator i);
    void splice(iterator position, SList& L, iterator f, iterator l);


    void clear();
    bool empty() const;
    iterator begin();
    iterator end();
    const_iterator begin() const;
    const_iterator end()   const;
    size_type size() const;

private:
    void createSentinel();
    bool inRange(iterator first, iterator last, iterator i) const;
    template <typename InputIterator>
    void copyHelper(InputIterator first, InputIterator last);

private:
    Node* begin_;
    Node* end_;

};

#include "../templates/SList.cpp"

#endif /// __SLIST_HPP__
