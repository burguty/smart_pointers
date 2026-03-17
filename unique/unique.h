#pragma once

#include "compressed_pair.h"

#include <cstddef>  // std::nullptr_t

template <typename T>
struct Slug {
    Slug() = default;

    template <typename U>
    Slug(U&&) {
    }

    template <typename U>
    Slug& operator=(U&&) {
        return *this;
    }

    ~Slug() = default;

    void operator()(T* ptr) {
        delete ptr;
    }
};

template <typename T>
struct Slug<T[]> {
    Slug() = default;

    template <typename U>
    Slug(U&&) {
    }

    template <typename U>
    Slug& operator=(U&&) {
        return *this;
    }

    ~Slug() = default;

    void operator()(T* ptr) {
        delete[] ptr;
    }
};

// Primary template
template <typename T, typename Deleter = Slug<T>>
class UniquePtr {
public:
    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Constructors

    explicit UniquePtr(T* ptr = nullptr) : ptr_(ptr, std::move(Deleter())) {
    }

    template <typename UD>
    UniquePtr(T* ptr, UD&& deleter) : ptr_(ptr, std::move(deleter)) {
    }

    UniquePtr(const UniquePtr&) = delete;

    template <typename UT, typename UD>
    UniquePtr(UniquePtr<UT, UD>&& other) noexcept
        : ptr_(other.Get(), std::move(other.GetDeleter())) {
        other.Release();
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // `operator=`-s

    UniquePtr& operator=(const UniquePtr& other) = delete;

    UniquePtr& operator=(UniquePtr&& other) noexcept {
        T* raw_ptr = other.Release();
        Reset(raw_ptr);
        ptr_.GetSecond() = std::move(other.GetDeleter());
        return *this;
    }

    UniquePtr& operator=(std::nullptr_t) {
        Reset();
        return *this;
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Destructor

    ~UniquePtr() {
        Reset();
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Modifiers

    T* Release() {
        T* raw_ptr = ptr_.GetFirst();
        ptr_.GetFirst() = nullptr;
        return raw_ptr;
    }

    void Reset(T* ptr = nullptr) {
        T* raw_ptr = ptr_.GetFirst();
        ptr_.GetFirst() = ptr;
        if (raw_ptr != nullptr) {
            ptr_.GetSecond()(raw_ptr);
        }
    }

    void Swap(UniquePtr& other) {
        UniquePtr tmp = std::move(*this);
        *this = std::move(other);
        other = std::move(tmp);
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Observers

    T* Get() const {
        return ptr_.GetFirst();
    }

    Deleter& GetDeleter() {
        return ptr_.GetSecond();
    }

    const Deleter& GetDeleter() const {
        return ptr_.GetSecond();
    }

    explicit operator bool() const {
        return ptr_.GetFirst() != nullptr;
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Single-object dereference operators

    auto operator*() const {
        if constexpr (!std::is_void_v<T>) {
            return *ptr_.GetFirst();
        } else {
            return;
        }
    }

    auto operator->() const {
        if constexpr (!std::is_void_v<T>) {
            return ptr_.GetFirst();
        } else {
            return;
        }
    }

private:
    CompressedPair<T*, Deleter> ptr_;
};

// Specialization for arrays
template <typename T, typename Deleter>
class UniquePtr<T[], Deleter> {
public:
    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Constructors

    explicit UniquePtr(T* ptr = nullptr) : ptr_(ptr, std::move(Deleter())) {
    }

    template <typename UD>
    UniquePtr(T* ptr, UD&& deleter) : ptr_(ptr, std::move(deleter)) {
    }

    UniquePtr(const UniquePtr&) = delete;

    template <typename UT, typename UD>
    UniquePtr(UniquePtr<UT, UD>&& other) noexcept
        : ptr_(other.Get(), std::move(other.GetDeleter())) {
        other.Release();
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // `operator=`-s

    UniquePtr& operator=(const UniquePtr& other) = delete;

    UniquePtr& operator=(UniquePtr&& other) noexcept {
        T* raw_ptr = other.Release();
        Reset(raw_ptr);
        ptr_.GetSecond() = std::move(other.GetDeleter());
        return *this;
    }

    UniquePtr& operator=(std::nullptr_t) {
        Reset();
        return *this;
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // `operator[]`-s

    T& operator[](const size_t ind) {
        return ptr_.GetFirst()[ind];
    }

    T operator[](const size_t ind) const {
        return ptr_.GetFirst()[ind];
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Destructor

    ~UniquePtr() {
        Reset();
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Modifiers

    T* Release() {
        T* raw_ptr = ptr_.GetFirst();
        ptr_.GetFirst() = nullptr;
        return raw_ptr;
    }

    void Reset(T* ptr = nullptr) {
        T* raw_ptr = ptr_.GetFirst();
        ptr_.GetFirst() = ptr;
        if (raw_ptr != nullptr) {

            ptr_.GetSecond()(raw_ptr);
        }
    }

    void Swap(UniquePtr& other) {
        UniquePtr tmp = std::move(*this);
        *this = std::move(other);
        other = std::move(tmp);
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Observers

    T* Get() const {
        return ptr_.GetFirst();
    }

    Deleter& GetDeleter() {
        return ptr_.GetSecond();
    }

    const Deleter& GetDeleter() const {
        return ptr_.GetSecond();
    }

    explicit operator bool() const {
        return ptr_.GetFirst() != nullptr;
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Single-object dereference operators

    auto operator*() const {
        if constexpr (!std::is_void_v<T>) {
            return *ptr_.GetFirst();
        } else {
            return;
        }
    }

    auto operator->() const {
        if constexpr (!std::is_void_v<T>) {
            return ptr_.GetFirst();
        } else {
            return;
        }
    }

private:
    CompressedPair<T*, Deleter> ptr_;
};
