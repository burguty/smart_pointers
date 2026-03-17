#pragma once

#include <cstddef>  // for std::nullptr_t
#include <utility>  // for std::exchange / std::swap

#include <iostream>

class SimpleCounter {
public:
    SimpleCounter() : count_(0) {
    }
    SimpleCounter(const SimpleCounter&) {
    }
    SimpleCounter(SimpleCounter&&) {
    }
    SimpleCounter& operator=(const SimpleCounter&) {
        return *this;
    }
    SimpleCounter& operator=(SimpleCounter&&) {
        return *this;
    }
    ~SimpleCounter() {
    }

    size_t IncRef() {
        return ++count_;
    }
    size_t DecRef() {
        return --count_;
    }
    size_t RefCount() const {
        return count_;
    }

private:
    size_t count_;
};

struct DefaultDelete {
    template <typename T>
    static void Destroy(T* object) {
        delete object;
    }
};

template <typename Derived, typename Counter, typename Deleter>
class RefCounted {
public:
    RefCounted() : counter_() {
    }
    RefCounted(const RefCounted&) {
    }
    RefCounted(RefCounted&&) {
    }
    RefCounted& operator=(const RefCounted&) {
        return *this;
    }
    RefCounted& operator=(RefCounted&&) {
        return *this;
    }
    ~RefCounted() {
    }

    // Increase reference counter.
    void IncRef() {
        counter_.IncRef();
    }

    // Decrease reference counter.
    // Destroy object using Deleter when the last instance dies.
    void DecRef() {
        counter_.DecRef();
        if (counter_.RefCount() == 0) {
            Deleter::Destroy(static_cast<const Derived*>(this));
        }
    }

    // Get current counter value (the number of strong references).
    size_t RefCount() const {
        return counter_.RefCount();
    }

private:
    Counter counter_;
};

template <typename Derived, typename D = DefaultDelete>
using SimpleRefCounted = RefCounted<Derived, SimpleCounter, D>;

template <typename T>
class IntrusivePtr {
    template <typename Y>
    friend class IntrusivePtr;

    template <typename Y, typename... Args>
    friend IntrusivePtr<Y> MakeIntrusive(Args&&... args);

    T* ptr_;

public:
    // Constructors
    IntrusivePtr() : ptr_(nullptr) {
    }

    IntrusivePtr(std::nullptr_t) : ptr_(nullptr) {
    }

    template <typename Y>
    IntrusivePtr(Y* ptr) {
        ptr_ = ptr;
        if (ptr_) {
            ptr_->IncRef();
        }
    }

    template <typename Y>
    IntrusivePtr(const IntrusivePtr<Y>& other) {
        ptr_ = other.ptr_;
        if (ptr_) {
            ptr_->IncRef();
        }
    }

    template <typename Y>
    IntrusivePtr(IntrusivePtr<Y>&& other) {
        ptr_ = other.ptr_;
        other.ptr_ = nullptr;
    }

    IntrusivePtr(const IntrusivePtr& other) {
        ptr_ = other.ptr_;
        if (ptr_) {
            ptr_->IncRef();
        }
    }

    IntrusivePtr(IntrusivePtr&& other) {
        ptr_ = other.ptr_;
        other.ptr_ = nullptr;
    }

    // `operator=`-s
    template <typename Y>
    IntrusivePtr& operator=(const IntrusivePtr<Y>& other) {
        if (ptr_ != other.ptr_) {
            Reset();
            ptr_ = other.ptr_;
            ptr_->IncRef();
        }
        return *this;
    }
    template <typename Y>
    IntrusivePtr& operator=(IntrusivePtr<Y>&& other) {
        if (ptr_ != other.ptr_) {
            Reset();
            ptr_ = other.ptr_;
            other.ptr_ = nullptr;
        }
        return *this;
    }
    IntrusivePtr& operator=(const IntrusivePtr& other) {
        if (ptr_ != other.ptr_) {
            Reset();
            ptr_ = other.ptr_;
            ptr_->IncRef();
        }
        return *this;
    }
    IntrusivePtr& operator=(IntrusivePtr&& other) {
        if (ptr_ != other.ptr_) {
            Reset();
            ptr_ = other.ptr_;
            other.ptr_ = nullptr;
        }
        return *this;
    }

    // Destructor
    ~IntrusivePtr() {
        if (ptr_) {
            ptr_->DecRef();
        }
    }

    // Modifiers
    void Reset() {
        if (ptr_) {
            ptr_->DecRef();
        }
        ptr_ = nullptr;
    }

    template <typename Y>
    void Reset(Y* ptr) {
        Reset();
        ptr_ = ptr;
        if (ptr_) {
            ptr_->IncRef();
        }
    }

    void Reset(T* ptr) {
        Reset();
        ptr_ = ptr;
        if (ptr) {
            ptr_->IncRef();
        }
    }

    void Swap(IntrusivePtr& other) {
        IntrusivePtr tmp = std::move(*this);
        *this = std::move(other);
        other = std::move(tmp);
    }

    // Observers
    T* Get() const {
        return ptr_;
    }
    T& operator*() const {
        return *ptr_;
    }
    T* operator->() const {
        return ptr_;
    }
    size_t UseCount() const {
        return (ptr_) ? ptr_->RefCount() : 0;
    }
    explicit operator bool() const {
        return ptr_ != nullptr;
    }
};

template <typename T, typename... Args>
IntrusivePtr<T> MakeIntrusive(Args&&... args) {
    IntrusivePtr<T> output;
    output.ptr_ = new T(std::forward<Args>(args)...);
    output.ptr_->IncRef();
    return output;
}
