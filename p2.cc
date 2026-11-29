#ifndef DYNARRAY_HPP
#define DYNARRAY_HPP 1

#include <cstddef>
#include <stdexcept>
#include <algorithm>
#include <utility>

class Dynarray {
  // TODO: Implement this class as required by the handout (HW5 Problem 2).
  // See the handout for the full list of requirements:
  //   - five constructors (default, (n), (n, x), (begin, end), copy, move)
  //   - copy/move assignment operators, destructor
  //   - size(), empty(), at(n) (with bounds checking)
private:
    int* data_;
    std::size_t size_;

public:
    Dynarray() : data_(nullptr), size_(0){}

    explicit Dynarray(std::size_t n) : data_(new int[n]()), size_(n){}

    Dynarray(std::size_t n, int x) : data_(new int[n]), size_(n){
        std::fill(data_, data_ + n, x);
    }

    Dynarray(const int* begin, const int* end) : size_(end - begin){
        data_ = new int[size_];
        std::copy(begin, end, data_);
    }

    Dynarray(const Dynarray& other) : data_(new int[other.size_]), size_(other.size_){
        std::copy(other.data_, other.data_ + size_, data_);
    }

    Dynarray(Dynarray&& other) noexcept : data_(other.data_), size_(other.size_){
        other.data_ = nullptr;
        other.size_ = 0;
    }

    ~Dynarray(){
        delete[] data_;
    }

    Dynarray& operator=(const Dynarray& other){
        if (this != &other){
            int* new_data = new int[other.size_];
            std::copy(other.data_, other.data_ + other.size_, new_data);
            delete[] data_;
            data_ = new_data;
            size_ = other.size_;
        }
        return *this;
    }

    Dynarray& operator=(Dynarray&& other) noexcept{
        if (this != &other){
            delete[] data_;
            data_ = other.data_;
            size_ = other.size_;
            other.data_ = nullptr;
            other.size_ = 0;
        }
        return *this;
    }

    std::size_t size() const{
        return size_;
    }

    bool empty() const{
        return size_ == 0;
    }

    int& at(std::size_t n){
        if (n >= size_){
            throw std::out_of_range("Dynarray index out of range!");
        }
        return data_[n];
    }

    const int& at(std::size_t n) const{
        if (n >= size_){
            throw std::out_of_range("Dynarray index out of range!");
        }
        return data_[n];
    }
};

#endif // DYNARRAY_HPP
