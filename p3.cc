#ifndef DYNARRAY_HPP
#define DYNARRAY_HPP 1

#include <cstddef>
#include <stdexcept>
#include <algorithm>
#include <utility>
#include <iostream>

// Problem 3 (Dynamic Array 2.0) builds on your Problem 2 Dynarray.
// Start from your finished p2.cc, then add everything required by the
// handout:
//   - public type alias members (size_type, value_type, pointer, reference,
//     const_pointer, const_reference)
//   - subscript operator a[i] (like at(i), but no bounds checking)
//   - the six relational operators (lexicographical comparison,
//     no loops/recursions allowed)
//   - operator<< printing "[e1, e2, ...]"
class Dynarray {
  // TODO: your Problem 2 implementation + the new members above.
public:
    using size_type = std::size_t;
    using value_type = int;
    using pointer = int*;
    using reference = int&;
    using const_pointer = const int*;
    using const_reference = const int&;

private:
    pointer data_;
    size_type size_;

public:
    
    Dynarray() : data_(nullptr), size_(0) {}

    explicit Dynarray(size_type n) : data_(new value_type[n]()), size_(n) {}

    Dynarray(size_type n, value_type x) : data_(new value_type[n]), size_(n) {
        std::fill(data_, data_ + n, x);
    }

    Dynarray(const_pointer begin, const_pointer end) : size_(end - begin) {
        data_ = new value_type[size_];
        std::copy(begin, end, data_);
    }

    Dynarray(const Dynarray& other) : data_(new value_type[other.size_]), size_(other.size_) {
        std::copy(other.data_, other.data_ + size_, data_);
    }

    Dynarray(Dynarray&& other) noexcept : data_(other.data_), size_(other.size_) {
        other.data_ = nullptr;
        other.size_ = 0;
    }

    ~Dynarray() {
        delete[] data_;
    }

    Dynarray& operator=(const Dynarray& other) {
        if (this != &other) {
            pointer new_data = new value_type[other.size_];
            std::copy(other.data_, other.data_ + other.size_, new_data);
            delete[] data_;
            data_ = new_data;
            size_ = other.size_;
        }
        return *this;
    }

    Dynarray& operator=(Dynarray&& other) noexcept {
        if (this != &other) {
            delete[] data_;
            data_ = other.data_;
            size_ = other.size_;
            other.data_ = nullptr;
            other.size_ = 0;
        }
        return *this;
    }

    size_type size() const {
        return size_;
    }

    bool empty() const {
        return size_ == 0;
    }

    reference at(size_type n) {
        if (n >= size_) {
            throw std::out_of_range("Dynarray index out of range!");
        }
        return data_[n];
    }

    const_reference at(size_type n) const {
        if (n >= size_) {
            throw std::out_of_range("Dynarray index out of range!");
        }
        return data_[n];
    }
    
    reference operator[](size_type n) {
        return data_[n];
    }

    const_reference operator[](size_type n) const {
        return data_[n];
    }

    const_pointer begin() const { return data_; }
    const_pointer end() const { return data_ + size_; }
};

inline bool operator==(const Dynarray& lhs, const Dynarray& rhs) {
    return lhs.size() == rhs.size() && std::equal(lhs.begin(), lhs.end(), rhs.begin());
}

inline bool operator<(const Dynarray& lhs, const Dynarray& rhs) {
    // std::lexicographical_compare 执行字典序比较
    return std::lexicographical_compare(lhs.begin(), lhs.end(), rhs.begin(), rhs.end());
}

inline bool operator!=(const Dynarray& lhs, const Dynarray& rhs) {
    return !(lhs == rhs);
}

inline bool operator>(const Dynarray& lhs, const Dynarray& rhs) {
    return rhs < lhs;
}

inline bool operator<=(const Dynarray& lhs, const Dynarray& rhs) {
    return !(rhs < lhs);
}

inline bool operator>=(const Dynarray& lhs, const Dynarray& rhs) {
    return !(lhs < rhs);
}

inline std::ostream& operator<<(std::ostream& os, const Dynarray& arr) {
    os << "[";
    for (std::size_t i = 0; i < arr.size(); ++i) {
        if (i > 0) {
            os << ", ";
        }
        os << arr[i];
    }
    os << "]";
    return os;
}

#endif // DYNARRAY_HPP
