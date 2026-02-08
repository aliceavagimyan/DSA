#ifndef __VECTOR_HPP__
#define __VECTOR_HPP__

#include <cstddef>

const double PHI_COEFFICIENT = 1.6;

template <typename T>
class Vector
{
public:
    typedef T&             reference;
    typedef const T&       const_reference;
    typedef T              value_type;
    typedef size_t         size_type;
    typedef std::ptrdiff_t difference_type;
    typedef T* pointer;
    typedef const T* const_pointer;

public:
    static void* operator new(const size_type size);
    static void operator delete(void* ptr);
    static void* operator new[](const size_type size);
    static void operator delete[](void* ptr);

    class const_iterator {
        friend class Vector<T>;
    public:
        const_iterator(); 
        const_iterator(const const_iterator& rhv);
        ~const_iterator();

        bool            operator==(const const_iterator& rhv)  const;
        bool            operator!=(const const_iterator& rhv)  const;
        bool            operator<(const const_iterator& rhv)   const;
        bool            operator>(const const_iterator& rhv)   const;
        bool            operator<=(const const_iterator& rhv)  const;
        bool            operator>=(const const_iterator& rhv)  const;

        const_reference operator*()                            const;
        pointer         operator->()                           const;
        const_reference operator[](const size_type index)      const;
        const_iterator& operator++();
        const_iterator  operator++(int);
        const_iterator  operator+(const size_type size)        const;
        const_iterator& operator+=(const size_type size);
        const_iterator& operator--();
        const_iterator  operator--(int);
        const_iterator  operator-(const size_type size)        const;
        const_iterator& operator-=(const size_type size);

        pointer getPtr() const;
        
    private:
        explicit const_iterator(pointer ptr);

    private:
        T* ptr_;
    };

public:
    class iterator: public const_iterator {
        friend class Vector<T>;
    public:
        iterator();
        iterator(const iterator& rhv);
        ~iterator();
        iterator(const const_iterator& it) : const_iterator(it) {}
        iterator& operator=(const iterator& rhv);
        reference operator*()                            const;
        reference operator[](const size_type index)      const;
        difference_type operator-(const iterator& rhv)   const;
        iterator operator-(const size_type size)         const;

    private:
        explicit iterator(pointer ptr); 
    };

class const_reverse_iterator {
        friend class Vector<T>;
    public:
        const_reverse_iterator(); 
        const_reverse_iterator(const const_reverse_iterator& rhv);
        ~const_reverse_iterator();

        bool            operator==(const const_reverse_iterator& rhv)     const;
        bool            operator!=(const const_reverse_iterator& rhv)     const;
        bool            operator<(const const_reverse_iterator& rhv)      const;
        bool            operator>(const const_reverse_iterator& rhv)      const;
        bool            operator<=(const const_reverse_iterator& rhv)     const;
        bool            operator>=(const const_reverse_iterator& rhv)     const;

        const_reference         operator*()                       const;
        pointer                 operator->()                      const;
        const_reference         operator[](const size_type index) const;
        const_reverse_iterator& operator++();
        const_reverse_iterator  operator++(int);
        const_reverse_iterator  operator+(const size_type size)   const;
        const_reverse_iterator& operator+=(const size_type size);
        const_reverse_iterator& operator--();
        const_reverse_iterator  operator--(int);
        const_reverse_iterator  operator-(const size_type size)   const;
        const_reverse_iterator& operator-=(const size_type size);

        pointer getPtr() const;
        
    private:
        explicit const_reverse_iterator(pointer ptr);

    private:
        T* ptr_;
    };

public:
    class reverse_iterator: public const_reverse_iterator {
        friend class Vector<T>;
    public:
        reverse_iterator();
        reverse_iterator(const reverse_iterator& rhv);
        ~reverse_iterator();
        reverse_iterator& operator=(const reverse_iterator& rhv);
        reference operator*()                            const;
        reference operator[](const size_type index)      const;
        difference_type operator-(const reverse_iterator& rhv)   const;
        reverse_iterator operator-(const size_type size)         const;

    private:
        explicit reverse_iterator(pointer ptr); 
    };

public:
    Vector(const size_type size = 0, const_reference value = T());
    Vector(const int size, const_reference value);

    template <typename InputIterator>
    Vector(InputIterator first, InputIterator last);
    Vector(const Vector& rhv);
    Vector<T>& operator=(const Vector& rhv);
    ~Vector();

    bool empty()         const;
    size_type size()     const;
    size_type capacity() const;
    void push_back(const_reference value);
    void pop_back();
    void clear();
    void resize(const size_type newSize, const_reference value);
    void reserve(const size_type newCapacity);

    bool operator==(const Vector& rhv) const;
    bool operator!=(const Vector& rhv) const;
    bool operator<(const Vector& rhv)  const;
    bool operator>(const Vector& rhv)  const;
    bool operator<=(const Vector& rhv) const;
    bool operator>=(const Vector& rhv) const;
    
    iterator insert(iterator position, const_reference value);
    void insert(iterator position, const size_type count, const_reference value);
    void insert(iterator position, const int count, const_reference value);
    template <typename InputIterator>
    void insert(iterator position, InputIterator first, InputIterator last);

    iterator erase(iterator position);
    iterator erase(iterator first, iterator last);

    const_iterator end()      const;
    const_iterator begin()    const;
    iterator       begin();
    iterator       end();
    const_reverse_iterator rbegin() const;
    const_reverse_iterator rend()   const;
    reverse_iterator rbegin();
    reverse_iterator rend();


    reference operator[](const size_type index);
    const_reference operator[](const size_type index) const;

private:
    void shiftToEnd(iterator position, const size_type value);
    void shiftToLeft(iterator position, const size_type count);
    void callElementsDestructor(iterator pos);

private:
    T* begin_;
    T* end_;
    T* bufferEnd_;
};

#include "../templates/Vector.cpp"

#endif /// __VECTOR_HPP__

