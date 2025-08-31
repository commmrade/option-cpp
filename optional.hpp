#pragma once
#include <cstring>
#include <optional>
#include <print>
#include <stdexcept>
#include <type_traits>
#include <utility>

struct empty_option_t {};
inline constexpr empty_option_t empty_option{};

template<typename T>
class option {
private:
    template<size_t Size, size_t Align>
    struct Storage {
        alignas(Align) unsigned char buf[Size];
    };

    bool m_has_value{false};
    Storage<sizeof(T), alignof(T)> m_storage;

    template<typename... Args> requires std::is_constructible_v<T, Args...>
    void construct(Args&&... args) {
        new (&m_storage) T{std::forward<Args>(args)...};
        m_has_value = true;
    }
    void destroy() {
        reinterpret_cast<T*>(&m_storage)->~T(); // Destroy an object
        m_has_value = false;
    }    

    void _reset() {
        destroy();
    }
public:
    option() = default;
    ~option() {
        if (m_has_value) {
            destroy();
        }
    }
    option(const option& rhs) {
        if (rhs.m_has_value) {
            construct(*reinterpret_cast<const T*>(&rhs.m_storage));
        }
    }

    // TODO: exception guarantee
    option& operator=(const option& rhs) { // TODO: copy and swap?
        reset();
        if (rhs.m_has_value) {
            construct(*reinterpret_cast<const T*>(&rhs.m_storage));
        }
        return *this;
    }

    // TODO: exception guarantee
    option(option&& rhs) noexcept {
        if (rhs.m_has_value) {
            construct(std::move(*reinterpret_cast<T*>(&rhs.m_storage)));
            rhs._reset();
        }
    }
    option& operator=(option&& rhs) noexcept {
        if (this == &rhs) return *this;
        reset();

        if (rhs.m_has_value) {
            construct(std::move(*reinterpret_cast<T*>(&rhs.m_storage)));
            rhs._reset();
        }
        
        return *this;
    }

    template<typename... Args> requires std::is_constructible_v<T, Args...>
    void operator=(Args&&... args) {
        emplace(std::forward<Args>(args)...);
    }
    void operator=(empty_option_t) {
        reset();
    }

    template<typename... Args> requires std::is_constructible_v<T, Args...>
    option(Args&&... args) {
        construct(std::forward<Args>(args)...);
    }

    template<typename... Args>
    void emplace(Args&&... args) {
        if (m_has_value) {
            destroy();
        }
        construct(std::forward<Args>(args)...);
    }

    T& value() {
        if (!m_has_value) throw std::bad_optional_access{};
        return *reinterpret_cast<T*>(&m_storage);
    }
    const T& value() const {
        return *reinterpret_cast<const T*>(&m_storage);
    }

    T& operator*() {
        return value();
    }
    const T& operator*() const {
        return value();
    }

    bool has_value() const {
        return m_has_value;
    }

    void reset() {
        if (m_has_value) {
            _reset();
        }
    }

};