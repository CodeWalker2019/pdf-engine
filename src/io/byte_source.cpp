#include "byte_source.hpp"
#include <filesystem>
#include <stdexcept>
#include "error_handling/error_handling.hpp"

Byte_source::Byte_source(const std::filesystem::path &input_stream_path) {
    ifs.open(input_stream_path, std::ios::binary | std::ios::in);
    if (!ifs.is_open()) throw_open_error(input_stream_path);
    size = std::filesystem::file_size(input_stream_path);
    path = input_stream_path;
}

std::uint64_t Byte_source::read_at(std::uint64_t offset, std::span<std::byte> destination) {
    if (offset > size) return 0;
    ifs.clear();
    const auto bytes_count = std::min<std::uint64_t>(destination.size(), size - offset);
    ifs.seekg(static_cast<std::streamoff>(offset));
    ifs.read(reinterpret_cast<char *>(destination.data()), static_cast<std::streamsize>(bytes_count));
    return bytes_count;
}

std::uint64_t Byte_source::get_size() const {
    return size;
}
