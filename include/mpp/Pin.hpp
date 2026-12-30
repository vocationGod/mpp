#pragma once
#include <mpp/Compiler.hpp>
#include <mpp/Ctrl.hpp>
#include <memory>
#include <string>

namespace mpp {
class Ctrl;
class MPP_API Pin
{
public:
    explicit Pin() : m_isRunning(false) {}
    virtual ~Pin() = default;

    Pin(Pin&&) = delete;
    Pin(const Pin&) = delete;

    Pin& operator=(Pin&&) = delete;
    Pin& operator=(const Pin&) = delete;

public:
    /** need override */
    virtual bool resume()
    {
        return (m_isRunning = true);
    }
    /** need override */
    virtual bool pause()
    {
        return !(m_isRunning = false);
    }
    /** need override */
    virtual int descriptor() const
    {
        return -1;
    }
    /** need override */
    virtual Ctrl* query(const std::string&) 
    { 
        return nullptr; 
    }

    bool isRunning() const
    {
        return m_isRunning;
    }

    template <typename T> T* query()
    {
        auto ctrl = query(unique_iid<T>());
        return ctrl ? static_cast<T*>(ctrl) : nullptr;
    }

protected:
    /** internal */
    void setRunning(bool isRunning)
    {
        m_isRunning = isRunning;
    }

private:
    bool m_isRunning;
};
}