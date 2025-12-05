#include <algorithm>

#include "stack.hpp"

template<class T, class Alloc>
Stack<T, Alloc>::Stack() = default;

template<class T, class Alloc>
Stack<T, Alloc>::Stack(size_t size, const Alloc& a) : alloc(a) { resize(size); }

template<class T, class Alloc>
Stack<T, Alloc>::Stack(size_t size, const T& value, const Alloc& a) : alloc(a) {
    reserve(size);
    std::uninitialized_fill_n(v, size, value);
    sz = size;
}

template<class T, class Alloc>
Stack<T, Alloc>::Stack(const std::initializer_list<T>& lst, const Alloc& a) : alloc(a) {
    reserve(lst.size());
    std::copy(lst.begin(), lst.end(), v);
    sz = lst.size();
}

template<class T, class Alloc>
Stack<T, Alloc>::Stack(const Stack& other) : alloc(traits::select_on_container_copy_construction(other.alloc)) {
    reserve(other.sz);
    std::copy(other.v, other.v + other.sz, v);
    sz = other.sz;
}

template<class T, class Alloc>
Stack<T, Alloc>::Stack(Stack&& other) noexcept
: sz(other.sz), cap(other.cap), v(other.v), alloc(std::move(other.alloc)) {
    other.sz = 0;
    other.cap = 0;
    other.v = nullptr;
}

template<class T, class Alloc>
Stack<T, Alloc>::~Stack() {
    clear();
    if (v) traits::deallocate(alloc, v, cap);
}

template<class T, class Alloc>
void Stack<T, Alloc>::resize(size_t new_size) {
    if (new_size > cap) reserve(new_size > cap * 2 ? new_size : cap * 2);
    for (size_t i = sz; i < new_size; ++i) { traits::construct(alloc, v + i); }
    for (size_t i = new_size; i < sz; ++i) { traits::destroy(alloc, v + i); }
    sz = new_size;
}

template<class T, class Alloc>
void Stack<T, Alloc>::reserve(size_t new_cap) {
    if (new_cap <= cap) return;
    T* new_v = traits::allocate(alloc, new_cap);
    if (v) {
        std::move(v, v + sz, new_v);
        for (size_t i = 0; i < sz; ++i) { traits::destroy(alloc, v + i); }
        traits::deallocate(alloc, v, cap);
    }
    v = new_v;
    cap = new_cap;
}

template<class T, class Alloc>
void Stack<T, Alloc>::push(const T& value) {
    if (sz >= cap) reserve(cap > 0 ? cap * 2 : 1);
    traits::construct(alloc, v + sz, value);
    ++sz;
}

template<class T, class Alloc>
void Stack<T, Alloc>::pop() {
    if (sz > 0) traits::destroy(alloc, v + --sz);
}

template<class T, class Alloc>
void Stack<T, Alloc>::clear() {
    for (size_t i = 0; i < sz; ++i) { traits::destroy(alloc, v + i); }
    sz = 0;
}

template<class T, class Alloc>
size_t Stack<T, Alloc>::size() const { return sz; }

template<class T, class Alloc>
size_t Stack<T, Alloc>::capacity() const { return cap; }

template<class T, class Alloc>
const T& Stack<T, Alloc>::front() const { return v[sz - 1]; }

template<class T, class Alloc>
T& Stack<T, Alloc>::front() { return v[sz - 1]; }

template<class T, class Alloc>
Stack<T, Alloc>& Stack<T, Alloc>::operator=(const Stack& other) {
    if (this != &other) {
        clear();
        if (cap < other.sz) {
            if (v) traits::deallocate(alloc, v, cap);
            cap = other.sz;
            v = traits::allocate(alloc, cap);
        }
        std::uninitialized_copy(other.v, other.v + other.sz, v);
        sz = other.sz;
    }
    return *this;
}

template<class T, class Alloc>
Stack<T, Alloc>& Stack<T, Alloc>::operator=(Stack&& other) noexcept {
    if (this != &other) {
        clear();
        if (v) traits::deallocate(alloc, v, cap);
        sz = other.sz;
        cap = other.cap;
        v = other.v;
        alloc.~Alloc();
        new (&alloc) Alloc(other.alloc);
        other.sz = 0;
        other.cap = 0;
        other.v = nullptr;
    }
    return *this;
}