#pragma once
#include <string>
#include <memory>

namespace mpp {

class Library final
{
public:
    explicit Library(const std::string& path = "");
    ~Library();

    Library(Library&&) = delete;
    Library(const Library&) = delete;

    Library& operator=(Library&&) = delete;
    Library& operator=(const Library&) = delete;

public:
    bool load();
    bool unload();
    bool isLoaded() const;

    std::string path() const;
    void setPath(const std::string& path);

    std::string errorString() const;
    void* resolve(const char* symbol);

private:
    class Private;
    std::unique_ptr<Private> d;
};
}