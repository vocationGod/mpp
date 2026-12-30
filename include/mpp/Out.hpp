#pragma once
#include <mpp/Pin.hpp>
#include <functional>

namespace mpp {
template <typename T>
class Out : public Pin 
{
public:
    using Delegator = std::function<std::shared_ptr<T>(int)>;

public:
    explicit Out() : Out(nullptr) {}
    explicit Out(const Delegator& delegator) { setDelegator(delegator); }
    virtual ~Out() = default;

public:
    Delegator delegator() const
    {
        return m_delegator;
    }

    void setDelegator(const Delegator& delegator)
    {
        m_delegator = delegator;
    }

    std::shared_ptr<T> acquire(int timeout = -1)
    {
        if(!isRunning()) {
            return nullptr;
        }

        return (!m_delegator) ? nullptr : m_delegator(timeout);
    }

private:
    Delegator m_delegator;
};
}