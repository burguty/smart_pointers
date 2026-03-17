#pragma once

#include <array>
#include <exception>
#include <iostream>
#include <new>

class BadWeakPtr : public std::exception {};

template <typename T>
class SharedPtr;

template <typename T>
class WeakPtr;

struct ControlBlock {
    size_t count = 0;
    size_t weak_count = 0;

    ControlBlock() : count(0), weak_count(0) {
    }

    virtual ~ControlBlock() = default;

    virtual void Reset() = 0;

    size_t GetCount() {
        return count;
    }

    void Inc() {
        ++count;
    }
    void Dec() {
        --count;
    }
    void IncWeak() {
        ++weak_count;
    }
    void DecWeak() {
        --weak_count;
    }

    bool IsEmpty() const {
        return count == 0;
    }

    bool IsReadyToDie() const {
        return count == 0 && weak_count == 0;
    }
};

template <typename U>
struct ControlBlockObject : public ControlBlock {

    alignas(U) std::array<char, sizeof(U)> obj;

    ControlBlockObject() {
        new (&obj) U();
        ControlBlock::Inc();
    }

    template <typename... Args>
    ControlBlockObject(Args&&... args) {
        new (&obj) U(std::forward<Args>(args)...);
        ControlBlock::Inc();
    }
    ~ControlBlockObject() {
    }

    void Reset() override {
        reinterpret_cast<U*>(&obj)->~U();
    }
};

template <typename U>
struct ControlBlockPointer : public ControlBlock {
    U* ptr;

    ControlBlockPointer(U* ptr = nullptr) : ptr(ptr) {
        ControlBlock::Inc();
    }

    ~ControlBlockPointer() {
    }

    void Reset() override {
        delete ptr;
        ptr = nullptr;
    }
};
