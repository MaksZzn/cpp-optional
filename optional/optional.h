#include <algorithm>
#include <stdexcept>
#include <utility>
#include <memory>

// Исключение этого типа должно генерироватся при обращении к пустому optional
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
        new (data_) T{ value };
        is_initialized_ = true;
    }

    Optional(T&& value) {
        new (data_) T{ std::move(value) };
        is_initialized_ = true;
    }

    Optional(const Optional& other) {
        if (!other.HasValue()) {
            return;
        }

        new (data_) T{ *other };
        is_initialized_ = true;
    }

    Optional(Optional&& other) {
        if (!other.HasValue()) {
            return;
        }

        new (data_) T{ std::move(*other) };
        is_initialized_ = true;
    }

    ~Optional() {
        Reset();
    }

    // copy move assignment operator

    Optional& operator=(const T& value) {
        if (HasValue()) {
            //**this = value;
            reinterpret_cast<T*>(data_)->operator=( value );
        }
        else {
            new (data_) T{ value };
            is_initialized_ = true;
        }

        return *this;
    }

    Optional& operator=(T&& value) {
        if (HasValue()) {
            //**this = std::move(value);
            reinterpret_cast<T*>(data_)->operator=(std::move(value));
        }
        else {
            new (data_) T{ std::move(value) };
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
                //**this = rhs.Value();
                reinterpret_cast<T*>(data_)->operator=(rhs.Value());
            }
            else {
                new (data_) T{ *rhs };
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
                //**this = std::move(*rhs);
                reinterpret_cast<T*>(data_)->operator=(std::move(*rhs));
            }
            else {
                new (data_) T{ std::move(*rhs) };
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

    T& operator*() & {
        return *reinterpret_cast<T*>(data_);
    }

    const T& operator*() const & {
        return *reinterpret_cast<const T*>(data_);
    }

    T&& operator*() && {
        return std::move(*reinterpret_cast<T*>(data_));
    }

    T* operator->() {
        return reinterpret_cast<T*>(data_);
    }

    const T* operator->() const {
        return reinterpret_cast<const T*>(data_);
    }

    template <typename... Args>
    void Emplace(Args&&... args) {
        Reset();
        //std::construct_at(reinterpret_cast<T*>(data_), std::forward<Args>(args)...);
        new (data_) T{ std::forward<Args>(args)... };
        is_initialized_ = true;
    }

    void Reset() {
        if (HasValue()) {
            std::destroy_at(reinterpret_cast<T*>(data_));
            //Value().~T();
            is_initialized_ = false;
        }
    }

    T& Value()& {
        if (!HasValue()) {
            throw BadOptionalAccess();
        }
    
        //return **this;
        return *reinterpret_cast<T*>(data_);
    }

    const T& Value() const& {
        if (!HasValue()) {
            throw BadOptionalAccess();
        }

        return *reinterpret_cast<const T*>(data_);
        //return **this;
    }

    T&& Value()&& {
        if (!HasValue()) {
            throw BadOptionalAccess();
        }
        return std::move(*reinterpret_cast<T*>(data_));
    }


private:
    alignas(T) char data_[sizeof(T)];
    bool is_initialized_ = false;
};