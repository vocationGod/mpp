#pragma once
#include <mpp/Pin.hpp>
#include <functional>

namespace mpp {
template <typename T>
class In : public Pin 
{
public:
    using Delegator = std::function<bool(const std::shared_ptr<T>&, int)>;

public:
    explicit In() : In(nullptr) {}
    explicit In(const Delegator& delegator) { setDelegator(delegator); }
    virtual ~In() = default;

public:
    Delegator delegator() const
    {
        return m_delegator;
    }

    void setDelegator(const Delegator& delegator)
    {
        m_delegator = delegator;
    }

    bool submit(const std::shared_ptr<T>& datagram, int timeout = 0)
    {
        if(!isRunning()) {
            return false;
        }

        return (!datagram || datagram->empty() || !m_delegator) ? false : m_delegator(datagram, timeout);
    }

private:
    Delegator m_delegator;
};
}