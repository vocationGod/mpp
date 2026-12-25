#include "pluginfactory.hpp"
#include <algorithm>
#include <cstring>
#ifdef MPP_WIN_OS
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <dirent.h>
#include <sys/stat.h>
#endif

static bool MPPMatchSuffix(const char* name, const std::vector<std::string>& patterns)
{
    std::size_t len = std::strlen(name);
    for(std::size_t i = 0; i < patterns.size(); ++i) {
        const std::string& p = patterns[i];
        if(len >= p.size() &&
           std::strncmp(name + (len - p.size()), p.c_str(), p.size()) == 0) {
            return true;
        }
    }
    return false;
}

static bool MPPSkipEntry(const char* name)
{
    return name[0] == '.' &&
           (name[1] == '\0' || (name[1] == '.' && name[2] == '\0'));
}

#ifdef MPP_WIN_OS
static void MPPScanDir(const std::string& dir, const std::vector<std::string>& patterns,
                bool recurse, std::vector<std::string>& out)
{
    WIN32_FIND_DATAA fd;
    HANDLE h = ::FindFirstFileA((dir + "\\*").c_str(), &fd);
    if(h == INVALID_HANDLE_VALUE) {
        return;
    }

    do {
        if(MPPSkipEntry(fd.cFileName)) {
            continue;
        }
        std::string full = dir + "\\" + fd.cFileName;
        if(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            if(recurse) {
                MPPScanDir(full, patterns, recurse, out);
            }
        } else if(MPPMatchSuffix(fd.cFileName, patterns)) {
            out.push_back(full);
        }
    } while(::FindNextFileA(h, &fd));

    ::FindClose(h);
}
#else
static void MPPScanDir(const std::string& dir, const std::vector<std::string>& patterns,
                bool recurse, std::vector<std::string>& out)
{
    DIR* dp = ::opendir(dir.c_str());
    if(!dp) {
        return;
    }

    struct dirent* ent = nullptr;
    while((ent = ::readdir(dp)) != nullptr) {
        if(MPPSkipEntry(ent->d_name)) {
            continue;
        }
        std::string full = dir + "/" + ent->d_name;

        bool isDir = false, isReg = false, needStat = true;
#ifdef _DIRENT_HAVE_D_TYPE
        if(ent->d_type == DT_DIR) {
            isDir = true;  needStat = false;
        } else if(ent->d_type == DT_REG) {
            isReg = true;  needStat = false;
        }
#endif
        if(needStat) {                       // DT_LNK / DT_UNKNOWN 才回退 stat
            struct stat st;
            if(::stat(full.c_str(), &st) != 0) {
                continue;
            }
            isDir = S_ISDIR(st.st_mode);
            isReg = S_ISREG(st.st_mode);
        }

        if(isDir) {
            if(recurse) {
                MPPScanDir(full, patterns, recurse, out);
            }
        } else if(isReg && MPPMatchSuffix(ent->d_name, patterns)) {
            out.push_back(full);
        }
    }

    ::closedir(dp);
}
#endif

std::vector<std::string> mpp::PluginFactory::scan(const std::string& dir, const std::vector<std::string>& patterns, bool recurse)
{
    std::vector<std::string> out;
    std::string root = dir;
    while(!root.empty() && (root.back() == '/' || root.back() == '\\')) {
        root.pop_back();
    }
    if(root.empty()) {
        return out;
    }

    MPPScanDir(root, patterns, recurse, out);
    std::sort(out.begin(), out.end());
    return out;
}