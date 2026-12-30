#include "Symlink.hpp"
#include "Exceptions.hpp"
#include "FSObject.hpp"
#include <memory>
#include <stdexcept>
#include <string>

Symlink::Symlink(const std::string& fileName, const std::shared_ptr<FSObject>& source) : FSObject(fileName), target(source) {}

Symlink::Symlink(const Symlink& other) : FSObject(other.getName()), target(other.target) {}

std::shared_ptr<FSObject> Symlink::resolve(int depth) {
    if (depth > MAX_DEPTH) throw SymlinkError("Too many levels of symbolic links\n");
    if (auto resolved = target.lock()) {
        return resolved->resolve(depth + 1);
    }
    else throw SymlinkError("Target has been deleted, dangling symlink\n");
}
