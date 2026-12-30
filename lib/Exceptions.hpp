#pragma once

#include <stdexcept>
#include <string>

class FileSystemError : public std::runtime_error {
private:
    std::string m_path;

public:
    explicit FileSystemError(const std::string& message, const std::string& path = "")
        : std::runtime_error(message), m_path(path) {}

    const std::string& path() const noexcept { return m_path; }
    void setPath(const std::string& path) { m_path = path; }
};

class NotFoundError : public FileSystemError {
public:
    explicit NotFoundError(const std::string& path = "")
        : FileSystemError("No such file or directory", path) {}
};

class AlreadyExistsError : public FileSystemError {
public:
    using FileSystemError::FileSystemError;
};

class NotDirectoryError : public FileSystemError {
public:
    using FileSystemError::FileSystemError;
};

class SymlinkError : public FileSystemError {
public:
    using FileSystemError::FileSystemError;
};

class ChecksumError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};
