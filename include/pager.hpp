#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>

inline constexpr std::size_t PAGE_SIZE = 4096;
inline constexpr std::size_t TABLE_MAX_PAGES = 100;

class Pager {
  public:
    int file_descriptor = -1;
    std::size_t file_length = 0;
    std::array<std::unique_ptr<std::uint8_t[]>, TABLE_MAX_PAGES> pages{};
    explicit Pager(const std::string& filename);
    ~Pager();
    Pager(const Pager&) = delete;
    Pager& operator=(const Pager&) = delete;
    std::uint8_t* get_page(std::size_t page_num);
    void flush(std::size_t page_num, std::size_t size); 
};
