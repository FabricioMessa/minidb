#include "pager.hpp"
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <fcntl.h>
#include <memory>
#include <stdexcept>
#include <unistd.h>

Pager::Pager(const std::string& filename) {
  file_descriptor = ::open(filename.c_str(), O_RDWR | O_CREAT, S_IWUSR | S_IRUSR);
  if (file_descriptor == -1) {
    throw std::runtime_error("Unable to open file.");
  }
  off_t len = ::lseek(file_descriptor, 0, SEEK_END);
  if (len == -1) {
    ::close(file_descriptor);
    throw std::runtime_error("Unable to open file.");
  }
  file_length = static_cast<std::size_t>(len);
}

Pager::~Pager(){
  if (file_descriptor != -1) {
    ::close(file_descriptor);
  }
}

std::uint8_t* Pager::get_page(std::size_t page_num) {
  if (page_num >= TABLE_MAX_PAGES) {
    throw std::out_of_range("Page out of bounds.");
  }
  if (!pages[page_num]) {
    pages[page_num] = std::make_unique<std::uint8_t[]>(PAGE_SIZE);
    std::size_t num_pages = file_length / PAGE_SIZE;
    if (file_length % PAGE_SIZE != 0) {
      num_pages++;
    }
    if (page_num < num_pages) {
      ::lseek(file_descriptor, static_cast<off_t>(page_num * PAGE_SIZE), SEEK_SET);
      ssize_t bytes_read = ::read(file_descriptor, pages[page_num].get(), PAGE_SIZE);
      if (bytes_read == -1) {
        throw std::runtime_error("Error reading file.");
      }
    }
  }
  return pages[page_num].get();
}

void Pager::flush(std::size_t page_num, std::size_t size) {
  if (page_num >= TABLE_MAX_PAGES || !pages[page_num]) {
    return;
  }
  if (::lseek(file_descriptor, static_cast<off_t>(page_num * PAGE_SIZE), SEEK_SET) == -1) {
    throw std::runtime_error("Error seeking file.");
  }
  if(::write(file_descriptor, pages[page_num].get(), size) == -1) {
    throw std::runtime_error("Error writing file.");
  }
}
