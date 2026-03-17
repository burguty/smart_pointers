#pragma once

// Paste here your implementation of compressed_pair from seminar 2 to use in UniquePtr
#include <iostream>
#include <type_traits>

template <typename T>
inline constexpr bool is_empty_class = std::is_empty_v<T> && !std::is_final_v<T>;  // NOLINT

template <typename T, bool IsEmptyClass = is_empty_class<T>>
class FirstElement;

template <typename T>
class FirstElement<T, true> : public T {
public:
    FirstElement() : T() {
    }

    template <typename U>
    FirstElement(U&& value) : T(std::forward<U>(value)) {
    }

    template <typename U>
    FirstElement& operator=(FirstElement<U>&& other) noexcept {
        T::operator=(std::forward<U>(static_cast<U>(other)));
        return *this;
    }
    ~FirstElement() = default;

    T& Get() {
        return static_cast<T&>(*this);
    }
    const T& Get() const {
        return static_cast<const T&>(*this);
    }
};

template <typename T>
class FirstElement<T, false> {
public:
    FirstElement() : element_() {
    }

    template <typename U>
    FirstElement(U&& value) : element_(std::forward<U>(value)) {
    }

    template <typename U>
    FirstElement& operator=(FirstElement<U>&& other) noexcept {
        element_ = std::forward<U>(other.element_);
        return *this;
    }
    ~FirstElement() = default;

    T& Get() {
        return element_;
    }
    const T& Get() const {
        return element_;
    }

private:
    T element_;
};

template <typename T, bool IsEmptyClass = is_empty_class<T>>
class SecondElement;

template <typename T>
class SecondElement<T, true> : public T {
public:
    SecondElement() : T() {
    }

    template <typename U>
    SecondElement(U&& value) : T(std::forward<U>(value)) {
    }

    template <typename U>
    SecondElement& operator=(SecondElement<U>&& other) noexcept {
        T::operator=(std::forward<U>(static_cast<U>(other)));
        return *this;
    }
    ~SecondElement() = default;

    T& Get() {
        return static_cast<T&>(*this);
    }
    const T& Get() const {
        return static_cast<const T&>(*this);
    }
};

template <typename T>
class SecondElement<T, false> {
public:
    SecondElement() : element_() {
    }

    template <typename U>
    SecondElement(U&& value) : element_(std::forward<U>(value)) {
    }

    template <typename U>
    SecondElement& operator=(SecondElement<U>&& other) noexcept {
        element_ = std::forward<U>(other.element_);
        return *this;
    }
    ~SecondElement() = default;

    T& Get() {
        return element_;
    }
    const T& Get() const {
        return element_;
    }

private:
    T element_;
};

template <typename F, typename S>
class CompressedPair : FirstElement<F>, SecondElement<S> {
public:
    CompressedPair() : FirstElement<F>(), SecondElement<S>() {
    }

    template <typename UF, typename US>
    CompressedPair(UF&& first, US&& second)
        : FirstElement<F>(std::forward<UF>(first)), SecondElement<S>(std::forward<US>(second)) {
    }

    template <typename UF, typename US>
    CompressedPair& operator=(CompressedPair<UF, US>&& other) {
        FirstElement<F>::operator=(
            std::forward<FirstElement<UF>>(static_cast<FirstElement<UF>&&>(other)));
        SecondElement<S>::operator=(
            std::forward<SecondElement<US>>(static_cast<SecondElement<US>&&>(other)));
        return *this;
    }

    ~CompressedPair() = default;

    F& GetFirst() {
        return FirstElement<F>::Get();
    }
    const F& GetFirst() const {
        return FirstElement<F>::Get();
    }

    S& GetSecond() {
        return SecondElement<S>::Get();
    }
    const S& GetSecond() const {
        return SecondElement<S>::Get();
    };

private:
    // fields are defined as Parents!
};
