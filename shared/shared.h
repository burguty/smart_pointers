#pragma once

#include "sw_fwd.h"  // Forward declaration

#include <cstddef>  // std::nullptr_t
#include <iostream>
#include <type_traits>

struct ControlBlock {
    size_t count = 0;

    ControlBlock() : count(0) {
    }

    virtual ~ControlBlock() = default;

    size_t GetCount() {
        return count;
    }

    void Inc() {
        ++count;
    }
    void Dec() {
        --count;
    }

    bool IsEmpty() const {
        return count == 0;
    }
};

template <typename U>
struct ControlBlockObject : public ControlBlock {
    U obj;

    ControlBlockObject() : obj() {
        ControlBlock::Inc();
    }

    template <typename... Args>
    ControlBlockObject(Args&&... args) : obj(std::forward<Args>(args)...) {
        ControlBlock::Inc();
    }
    ~ControlBlockObject() {
    }
};

template <typename U>
struct ControlBlockPointer : public ControlBlock {
    U* ptr;

    ControlBlockPointer(U* ptr = nullptr) : ptr(ptr) {
        ControlBlock::Inc();
    }

    ~ControlBlockPointer() {
        delete ptr;
    }
};

// https://en.cppreference.com/w/cpp/memory/shared_ptr
template <typename T>
class SharedPtr {
public:
    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Constructors

    SharedPtr() : ptr_(nullptr), cb_(nullptr) {
    }
    SharedPtr(std::nullptr_t) : ptr_(nullptr), cb_(nullptr) {
    }

    template <typename Y>
    SharedPtr(Y* ptr) : ptr_(ptr), cb_(new ControlBlockPointer<Y>(ptr)) {
    }

    template <typename Y>
    SharedPtr(const SharedPtr<Y>& other) {
        ptr_ = other.ptr_;
        cb_ = other.cb_;
        if (cb_) {
            cb_->Inc();
        }
    }

    SharedPtr(const SharedPtr& other) {
        ptr_ = other.ptr_;
        cb_ = other.cb_;
        if (cb_) {
            cb_->Inc();
        }
    }

    template <typename Y>
    SharedPtr(SharedPtr<Y>&& other) {
        ptr_ = other.ptr_;
        cb_ = other.cb_;
        other.ptr_ = nullptr;
        other.cb_ = nullptr;
    }

    SharedPtr(SharedPtr&& other) {
        ptr_ = other.ptr_;
        cb_ = other.cb_;
        other.ptr_ = nullptr;
        other.cb_ = nullptr;
    }

    // Aliasing constructor
    // #8 from https://en.cppreference.com/w/cpp/memory/shared_ptr/shared_ptr
    template <typename Y>
    SharedPtr(const SharedPtr<Y>& other, T* ptr) noexcept {
        ptr_ = ptr;
        cb_ = other.cb_;
        if (cb_) {
            cb_->Inc();
        }
    }

    // // Promote `WeakPtr`
    // // #11 from https://en.cppreference.com/w/cpp/memory/shared_ptr/shared_ptr
    // explicit SharedPtr(const WeakPtr<T>& other);

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // `operator=`-s

    template <typename Y>
    auto operator=(const SharedPtr<Y>& other) {
        if (cb_) {
            cb_->Dec();
            if (cb_->IsEmpty()) {
                delete cb_;
            }
        }
        ptr_ = other.ptr_;
        cb_ = other.cb_;
        if (cb_) {
            cb_->Inc();
        }
        return *this;
    }
    template <typename Y>
    auto operator=(SharedPtr<Y>&& other) {
        if (cb_) {
            cb_->Dec();
            if (cb_->IsEmpty()) {
                delete cb_;
            }
        }
        ptr_ = other.ptr_;
        cb_ = other.cb_;
        other.ptr_ = nullptr;
        other.cb_ = nullptr;
        return *this;
    }
    auto operator=(const SharedPtr& other) {
        if (cb_) {
            cb_->Dec();
            if (cb_->IsEmpty()) {
                delete cb_;
            }
        }
        ptr_ = other.ptr_;
        cb_ = other.cb_;
        if (cb_) {
            cb_->Inc();
        }
        return *this;
    }
    auto operator=(SharedPtr&& other) {
        if (cb_) {
            cb_->Dec();
            if (cb_->IsEmpty()) {
                delete cb_;
            }
        }
        ptr_ = other.ptr_;
        cb_ = other.cb_;
        other.ptr_ = nullptr;
        other.cb_ = nullptr;
        return *this;
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Destructor

    ~SharedPtr() {
        if (cb_) {
            cb_->Dec();
            if (cb_->IsEmpty()) {
                delete cb_;
            }
        }
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Modifiers

    void Reset() {
        ptr_ = nullptr;
        if (cb_) {
            cb_->Dec();
            if (cb_->IsEmpty()) {
                delete cb_;
            }
        }
        cb_ = nullptr;
    }

    template <typename Y>
    void Reset(Y* ptr) {
        if (cb_) {
            cb_->Dec();
            if (cb_->IsEmpty()) {
                delete cb_;
            }
        }
        ptr_ = ptr;
        cb_ = new ControlBlockPointer<Y>(ptr);
    }

    void Swap(SharedPtr& other) {
        SharedPtr tmp = std::move(*this);
        *this = std::move(other);
        other = std::move(tmp);
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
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
        return (cb_) ? cb_->GetCount() : 0;
    }
    explicit operator bool() const {
        return ptr_ != nullptr;
    }

private:
    template <typename Y>
    friend class SharedPtr;

    template <typename U, typename... Args>
    friend SharedPtr<U> MakeShared(Args&&... args);

    T* ptr_;
    ControlBlock* cb_;
};

template <typename T, typename U>
inline bool operator==(const SharedPtr<T>& left, const SharedPtr<U>& right) {
    return *left == *right;
}

// Allocate memory only once
template <typename T, typename... Args>
SharedPtr<T> MakeShared(Args&&... args) {
    SharedPtr<T> ptr;
    ControlBlockObject<T>* new_area = new ControlBlockObject<T>(std::forward<Args>(args)...);
    ptr.cb_ = new_area;
    ptr.ptr_ = &new_area->obj;
    return ptr;
}

// Look for usage examples in tests
template <typename T>
class EnableSharedFromThis {
public:
    SharedPtr<T> SharedFromThis();
    SharedPtr<const T> SharedFromThis() const;

    WeakPtr<T> WeakFromThis() noexcept;
    WeakPtr<const T> WeakFromThis() const noexcept;
};
