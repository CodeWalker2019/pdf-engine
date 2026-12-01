#ifndef PDF_ENGINE_BYTE_SOURCE_HPP
#define PDF_ENGINE_BYTE_SOURCE_HPP
#include <filesystem>
#include <fstream>
#include <cstddef>
#include <span>

class Byte_source {
    std::ifstream ifs;
    std::filesystem::path path;
    std::uint64_t size;

    public:
        explicit Byte_source(const std::filesystem::path &path);
        std::uint64_t read_at(std::uint64_t offset, std::span<std::byte> destination);
        std::uint64_t get_size() const;
};

#endif //PDF_ENGINE_BYTE_SOURCE_HPP
