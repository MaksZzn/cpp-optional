#include <stdexcept>
#include <utility>
#include <algorithm>

class BadOptionalAccess : public std::exception {
public:
    using exception::exception;

    virtual const char* what() const noexcept override {
        return "Bad optional access";
    }
};

template <typename T>
class Optional {
public:
    // Constuctors

    Optional() noexcept = default;

    Optional(const T& value) {
        new (&data_) T{ value };
        is_initialized_ = true;
    }

    Optional(T&& value) {
        new (&data_) T{ std::move(value) };
        is_initialized_ = true;
    }

    Optional(const Optional& other) {
        if (!other.HasValue()) {
            return;
        }

        new (&data_) T{ *other };
        is_initialized_ = true;
    }

    Optional(Optional&& other) {
        if (!other.HasValue()) {
            return;
        }

        new (&data_) T{ std::move(*other) };
        is_initialized_ = true;
    }

    ~Optional() {
        Reset();
    }

    // copy move assignment operator

    Optional& operator=(const T& value) {
        if (HasValue()) {
            **this = value;
        }
        else {
            new (&data_) T{ value };
            is_initialized_ = true;
        }

        return *this;
    }

    Optional& operator=(T&& value) {
        if (HasValue()) {
            **this = std::move(value);
        }
        else {
            new (&data_) T{ std::move(value) };
            is_initialized_ = true;
        }

        return *this;
    }

    Optional& operator=(const Optional& rhs) {
        if (this == &rhs) {
            return *this;
        }

        if (rhs.HasValue()) {
            if (HasValue()) {
                **this = rhs.Value();
            }
            else {
                new (&data_) T{ *rhs };
                is_initialized_ = true;
            }
        }
        else {
            Reset();
        }

        return *this;
    }

    Optional& operator=(Optional&& rhs) {
        if (this == &rhs) {
            return *this;
        }

        if (rhs.HasValue()) {
            if (HasValue()) {
                **this = std::move(rhs.Value());
            }
            else {
                new (&data_) T{ std::move(*rhs) };
                is_initialized_ = true;
            }
        }
        else {
            Reset();
        }

        return *this;
    }

    // Interface methods

    bool HasValue() const {
        return is_initialized_;
    }

    T& operator*() {
        return *reinterpret_cast<T*>(data_);
    }

    const T& operator*() const {
        return *reinterpret_cast<const T*>(data_);
    }

    T* operator->() {
        return reinterpret_cast<T*>(data_);
    }

    const T* operator->() const {
        return reinterpret_cast<const T*>(data_);
    }

    T& Value() {
        if (!HasValue()) {
            throw BadOptionalAccess();
        }
    
        return **this;
    }

    const T& Value() const {
        if (!HasValue()) {
            throw BadOptionalAccess();
        }

        return **this;
    }

    void Reset() {
        if (HasValue()) {
            Value().~T();
            is_initialized_ = false;
        }
    }

private:
    alignas(T) char data_[sizeof(T)];
    bool is_initialized_ = false;
};