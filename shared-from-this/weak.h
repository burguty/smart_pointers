#pragma once

#include "sw_fwd.h"  // Forward declaration

// https://en.cppreference.com/w/cpp/memory/weak_ptr
template <typename T>
class WeakPtr {
public:
    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Constructors

    WeakPtr() : ptr_(nullptr), cb_(nullptr) {
    }

    template <typename Y>
    WeakPtr(const WeakPtr<Y>& other) {
        ptr_ = other.ptr_;
        cb_ = other.cb_;
        if (cb_) {
            cb_->IncWeak();
        }
    }
    WeakPtr(const WeakPtr& other) {
        ptr_ = other.ptr_;
        cb_ = other.cb_;
        if (cb_) {
            cb_->IncWeak();
        }
    }

    template <typename Y>
    WeakPtr(WeakPtr<Y>&& other) {
        ptr_ = other.ptr_;
        cb_ = std::move(other.cb_);
        other.cb_ = nullptr;
        other.ptr_ = nullptr;
    }
    WeakPtr(WeakPtr&& other) {
        ptr_ = other.ptr_;
        cb_ = std::move(other.cb_);
        other.cb_ = nullptr;
        other.ptr_ = nullptr;
    }

    // Demote `SharedPtr`
    // #2 from https://en.cppreference.com/w/cpp/memory/weak_ptr/weak_ptr
    WeakPtr(const SharedPtr<T>& other) {
        ptr_ = other.ptr_;
        cb_ = other.cb_;
        if (cb_) {
            cb_->IncWeak();
        }
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // `operator=`-s

    template <typename Y>
    WeakPtr& operator=(const WeakPtr<Y>& other) {
        if (cb_) {
            cb_->DecWeak();
            if (cb_->IsReadyToDie()) {
                delete cb_;
            }
        }
        ptr_ = other.ptr_;
        cb_ = other.cb_;
        if (cb_) {
            cb_->IncWeak();
        }
        return *this;
    }
    WeakPtr& operator=(const WeakPtr& other) {
        if (cb_) {
            cb_->DecWeak();
            if (cb_->IsReadyToDie()) {
                delete cb_;
            }
        }
        ptr_ = other.ptr_;
        cb_ = other.cb_;
        if (cb_) {
            cb_->IncWeak();
        }
        return *this;
    }

    template <typename Y>
    WeakPtr& operator=(WeakPtr<Y>&& other) {
        if (cb_) {
            cb_->DecWeak();
            if (cb_->IsReadyToDie()) {
                delete cb_;
            }
        }
        ptr_ = other.ptr_;
        cb_ = other.cb_;
        other.cb_ = nullptr;
        return *this;
    }
    WeakPtr& operator=(WeakPtr&& other) {
        if (cb_) {
            cb_->DecWeak();
            if (cb_->IsReadyToDie()) {
                delete cb_;
            }
        }
        ptr_ = other.ptr_;
        cb_ = other.cb_;
        other.cb_ = nullptr;
        return *this;
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Destructor

    ~WeakPtr() {
        if (cb_) {
            cb_->DecWeak();
            if (cb_->IsReadyToDie()) {
                delete cb_;
            }
        }
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Modifiers

    void Reset() {
        if (cb_) {
            cb_->DecWeak();
            if (cb_->IsReadyToDie()) {
                delete cb_;
            }
        }
        cb_ = nullptr;
    }
    void Swap(WeakPtr& other) {
        auto tmp = std::move(*this);
        *this = std::move(other);
        other = std::move(tmp);
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Observers

    size_t UseCount() const {
        return (cb_ == nullptr) ? 0 : cb_->count;
    }
    bool Expired() const {
        return cb_ == nullptr || cb_->count == 0;
    }
    SharedPtr<T> Lock() const {
        if (cb_ == nullptr || cb_->count == 0) {
            return SharedPtr<T>();
        }
        SharedPtr<T> output;
        output.cb_ = cb_;
        output.ptr_ = ptr_;
        if (cb_) {
            cb_->Inc();
        }
        return output;
    }

private:
    template <typename Y>
    friend class WeakPtr;

    template <typename Y>
    friend class SharedPtr;

    template <typename Y>
    friend class EnableSharedFromThis;

    T* ptr_;
    ControlBlock* cb_;
};
