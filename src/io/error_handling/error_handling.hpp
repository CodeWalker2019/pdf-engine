#ifndef PDF_ENGINE_ERROR_HANDLING_HPP
#define PDF_ENGINE_ERROR_HANDLING_HPP
#include <filesystem>
#include <fstream>

std::runtime_error make_open_error(const std::filesystem::path &path, std::string error);
[[noreturn]] void throw_open_error(const std::filesystem::path &path);

#endif //PDF_ENGINE_ERROR_HANDLING_HPP
