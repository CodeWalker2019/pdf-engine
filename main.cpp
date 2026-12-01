#include <iostream>
#include "src/io/byte_source.hpp"

int main() {
    auto byte_source { Byte_source("/Users/serhii_sharyi/Desktop/Serhii_Sharyi-Embedded.pdf") };
    std::cout << "size: " << byte_source.get_size();

    std::vector<std::byte> buffer(8);
    const std::size_t count = byte_source.read_at(0, buffer);

    std::cout << "read " << count << " bytes ";

    for (std::size_t i = 0; i < count; i++) {
        std::cout << static_cast<char>(buffer[i]);
    }

    return 0;
}
