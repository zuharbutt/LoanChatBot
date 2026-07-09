// FileUtils.h
#pragma once

#include <string>
#include <cstdint>

class FileUtils {
public:
    static bool fileExists(const std::string& path);
    static uintmax_t fileSize(const std::string& path); // returns 0 on error
    static bool hasAllowedExtension(const std::string& path);
    static bool copyToFolder(const std::string& srcPath, const std::string& destFolder, std::string &outDestPath); // returns true if copied
};
