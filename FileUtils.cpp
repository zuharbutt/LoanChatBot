// FileUtils.cpp
#include "FileUtils.h"
#include <filesystem>
#include <algorithm>
#include <cctype>

using namespace std;
namespace fs = std::filesystem;

bool FileUtils::fileExists(const string& path) {
    try {
        return fs::exists(fs::path(path));
    } catch (...) {
        return false;
    }
}

uintmax_t FileUtils::fileSize(const string& path) {
    try {
        if (!fileExists(path)) return 0;
        return fs::file_size(fs::path(path));
    } catch (...) {
        return 0;
    }
}

static std::string toLowerStr(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c){ return std::tolower(c); });
    return s;
}

bool FileUtils::hasAllowedExtension(const string& path) {
    string lower = toLowerStr(path);
    // check extensions
    if (lower.size() < 4) return false;
    if (lower.find(".png") != string::npos) return true;
    if (lower.find(".jpg") != string::npos) return true;
    if (lower.find(".jpeg") != string::npos) return true;
    if (lower.find(".pdf") != string::npos) return true;
    return false;
}

bool FileUtils::copyToFolder(const string& srcPath, const string& destFolder, string &outDestPath) {
    try {
        if (!fileExists(srcPath)) return false;
        fs::path src(srcPath);
        fs::path destDir(destFolder);
        if (!fs::exists(destDir)) fs::create_directories(destDir);
        fs::path dst = destDir / src.filename();
        fs::copy_file(src, dst, fs::copy_options::overwrite_existing);
        outDestPath = dst.string();
        return true;
    } catch (...) {
        return false;
    }
}
