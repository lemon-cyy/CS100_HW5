#ifndef SMART_POINTERS_HPP
#define SMART_POINTERS_HPP 1

#include <cstddef>
#include <utility>

// Problem 4 (Smart Pointers): implement UniquePtr<T> and SharedPtr<T>.
// See the handout for the full requirements:
//
// UniquePtr<T>: exclusive ownership.
//   - default ctor (owns nothing), ctor from T*, destructor deletes
//   - copy ctor/assignment = delete; move ctor/assignment noexcept,
//     self-assignment safe, source becomes "null"
//   - *p, *cp (const), p->, explicit operator bool, get()
//   - reset(T* = nullptr), release()
//
// SharedPtr<T>: shared ownership via reference counting.
//   - default ctor (owns nothing), ctor from T* (count starts at 1)
//   - copy ctor/assignment increment the counter; copy-assignment must be
//     self-assignment safe (increment before decrement!)
//   - move ctor/assignment steal the pointer (noexcept), source becomes empty
//   - destructor decrements; destroys the object exactly once at zero
//   - *p, p->, explicit operator bool, get(), use_count()
//
// Do NOT include <memory>.

template <typename T>
class UniquePtr {
  // TODO: implement (see the handout).
private:
    T* ptr_;

public:
    UniquePtr() noexcept : ptr_(nullptr){}

    explicit UniquePtr(T* ptr) noexcept : ptr_(ptr){}

    UniquePtr(const UniquePtr&) = delete;
    UniquePtr& operator=(const UniquePtr&) = delete;

    UniquePtr(UniquePtr&& other) noexcept : ptr_(other.ptr_){
        other.ptr_ = nullptr;
    }

    UniquePtr& operator=(UniquePtr&& other) noexcept{
        if (this != &other) {
            delete ptr_;
            ptr_ = other.ptr_;
            other.ptr_ = nullptr;
        }
        return *this;
    }

    ~UniquePtr(){
        delete ptr_;
    }

    T& operator*() const{ return *ptr_; }
    T* operator->() const{ return ptr_; }
    explicit operator bool() const{ return ptr_ != nullptr; }
    T* get() const{ return ptr_; }

    void reset(T* new_ptr = nullptr) noexcept{
        if (ptr_ != new_ptr){
            delete ptr_;
            ptr_ = new_ptr;
        }
    }

    T* release() noexcept{
        T* old_ptr = ptr_;
        ptr_ = nullptr;
        return old_ptr;
    }
};

template <typename T>
class SharedPtr {
  // TODO: implement (see the handout).
  // Hint: a control block holding { T *ptr; std::size_t count; } works well.
private:
    struct ControlBlock{
        T* ptr;
        std::size_t count;
        ControlBlock(T* p) : ptr(p), count(1){}
    };

    ControlBlock* cb_;

    void decrement_and_destroy(){
        if (cb_){
            cb_->count--;
            if (cb_->count == 0){
                delete cb_->ptr;
                delete cb_;
            }
        }
    }

public:
    SharedPtr() noexcept : cb_(nullptr){}

    explicit SharedPtr(T* ptr) : cb_(ptr ? new ControlBlock(ptr) : nullptr){}

    SharedPtr(const SharedPtr& other) noexcept : cb_(other.cb_){
        if (cb_) {
            cb_->count++;
        }
    }

    SharedPtr(SharedPtr&& other) noexcept : cb_(other.cb_){
        other.cb_ = nullptr;
    }

    SharedPtr& operator=(const SharedPtr& other) noexcept{
        if (other.cb_){
            other.cb_->count++;
        }
        decrement_and_destroy();
        cb_ = other.cb_;
        return *this;
    }

    SharedPtr& operator=(SharedPtr&& other) noexcept{
        if (this != &other){
            decrement_and_destroy();
            cb_ = other.cb_;
            other.cb_ = nullptr;
        }
        return *this;
    }

    ~SharedPtr(){
        decrement_and_destroy();
    }

    T& operator*() const{ return *(cb_->ptr); }
    T* operator->() const{ return cb_->ptr; }
    explicit operator bool() const{ return cb_ != nullptr; }
    T* get() const{ return cb_ ? cb_->ptr : nullptr; }

    std::size_t use_count() const{
        return cb_ ? cb_->count : 0;
    }
};

#endif // SMART_POINTERS_HPP
