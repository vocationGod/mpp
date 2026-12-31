#pragma once
#include <type_traits>

namespace mpp {
template <typename E>
class Flags final
{
    static_assert(std::is_enum_v<E>, "requires enum");
public:
    using value_type = std::underlying_type_t<E>;

    constexpr Flags() noexcept : value(0) {}
    constexpr Flags(E e) noexcept : value(static_cast<value_type>(e)) {}

    constexpr Flags& operator&=(Flags rhs) noexcept             { value &= rhs.value; return *this; }
    constexpr Flags& operator&=(value_type mask) noexcept       { value &= mask; return *this; }

    constexpr Flags& operator|=(Flags rhs) noexcept             { value |= rhs.value; return *this; }
    constexpr Flags& operator|=(value_type mask) noexcept       { value |= mask; return *this; }

    constexpr Flags& operator^=(Flags rhs) noexcept             { value ^= rhs.value; return *this; }
    constexpr Flags& operator^=(value_type mask) noexcept       { value ^= mask; return *this; }

    constexpr Flags operator&(Flags rhs) const noexcept         { return Flags(static_cast<E>(value & rhs.value)); }
    constexpr Flags operator&(value_type mask) const noexcept   { return Flags(static_cast<E>(value & mask)); }

    constexpr Flags operator|(Flags rhs) const noexcept         { return Flags(static_cast<E>(value | rhs.value)); }
    constexpr Flags operator|(value_type mask) const noexcept   { return Flags(static_cast<E>(value | mask)); }

    constexpr Flags operator^(Flags rhs) const noexcept         { return Flags(static_cast<E>(value ^ rhs.value)); }
    constexpr Flags operator^(value_type mask) const noexcept   { return Flags(static_cast<E>(value ^ mask)); }

    constexpr Flags operator~() const noexcept                  { return Flags(static_cast<E>(~value)); }

    constexpr bool operator==(Flags rhs) const noexcept         { return value == rhs.value; }
    constexpr bool operator!=(Flags rhs) const noexcept         { return value != rhs.value; }

    constexpr bool empty() const noexcept                       { return value == 0; }

    constexpr explicit operator bool() const noexcept           { return value != 0; }
    constexpr explicit operator value_type() const noexcept              { return value; }

private:
    value_type value;
};

template <typename E> struct enum_enable_operators { static constexpr bool value = false; };
template <typename E, std::enable_if_t<enum_enable_operators<E>::value, int> = 0> Flags<E> operator|(E lhs, E rhs) 
{ 
    return Flags<E>(static_cast<E>(static_cast<typename Flags<E>::value_type>(lhs) | static_cast<typename Flags<E>::value_type>(rhs)));
}

template <typename E, std::enable_if_t<enum_enable_operators<E>::value, int> = 0> Flags<E> operator&(E lhs, E rhs) 
{ 
    return Flags<E>(static_cast<E>(static_cast<typename Flags<E>::value_type>(lhs) & static_cast<typename Flags<E>::value_type>(rhs)));
}

template <typename E, std::enable_if_t<enum_enable_operators<E>::value, int> = 0> Flags<E> operator^(E lhs, E rhs) 
{ 
    return Flags<E>(static_cast<E>(static_cast<typename Flags<E>::value_type>(lhs) ^ static_cast<typename Flags<E>::value_type>(rhs)));
}

template <typename E, std::enable_if_t<enum_enable_operators<E>::value, int> = 0> Flags<E> operator~(E rhs) 
{ 
    return Flags<E>(static_cast<E>(~static_cast<typename Flags<E>::value_type>(rhs)));
}
}

#define MPP_FLAGS_ENABLE_OPERATORS(E) template <> struct mpp::enum_enable_operators<E> { static constexpr bool value = true; };
