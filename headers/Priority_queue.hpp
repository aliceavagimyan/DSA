#ifndef __PRIORITY_QUEUE_HPP__
#define __PRIORITY_QUEUE_HPP__

#include <vector>
#include <functional>

template <class T, class Container = std::vector<T>, 
          class Compare = std::less<typename Container::value_type> >
class Priority_Queue
{
public:
    typedef typename Container::value_type value_type;
    typedef typename Container::size_type  size_type;   
    typedef typename Container::reference  reference;
    typedef Container                      container_type;
    typedef Compare                        value_compare;

public:
    Priority_Queue();
    Priority_Queue(const Priority_Queue<T, Container, Compare>& rhv);
    Priority_Queue(const Compare& rhv);
    Priority_Queue(const value_type* first, const value_type* last);
    Priority_Queue(const value_type* first, const value_type* last, const Compare& comp);
    ~Priority_Queue() {}

    Priority_Queue& operator=(const Priority_Queue<T, Container, Compare>& rhv);
    bool empty() const;
    size_type size() const;
    const value_type& top() const;
    void push(const value_type& value);
    void pop();


private:
    Container container_;
    Compare   comp_;

};

#include "../templates/Priority_Queue.cpp"

#endif /// __PRIORITY_QUEUE_HPP__
