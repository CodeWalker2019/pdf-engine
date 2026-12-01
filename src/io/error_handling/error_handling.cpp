#include "error_handling.hpp"
#include <format>

std::runtime_error make_open_error(const std::filesystem::path &path, std::string error) {
    const std::string error_message = std::format("cannot open \"{}\": {}", path.string(), error);
    return std::runtime_error(error_message);
}

void throw_open_error(const std::filesystem::path &path) {
    std::error_code ec;
    std::filesystem::file_status status = std::filesystem::status(path, ec);

    if (status.type() == std::filesystem::file_type::not_found) {
        throw make_open_error(path, "file not found");
    }

    if (ec) throw make_open_error(path, ec.message());

    if (status.type() == std::filesystem::file_type::directory) {
        throw make_open_error(path, "it is a directory");
    }

    if (status.type() == std::filesystem::file_type::unknown) {
        throw make_open_error(path, "unknown reason");
    }

    if (status.type() == std::filesystem::file_type::regular) {
        throw make_open_error(path, "unknown reason");
    }

    throw make_open_error(path, "not a regular file");
}
