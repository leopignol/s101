#ifndef HASH_HPP
#define HASH_HPP

#include <cstddef>
#include <string_view>

constexpr size_t hash_str(std::string_view str) noexcept {
  size_t hash = 14695981039346656037ULL;
  for (const unsigned char c : str) {
    hash ^= c;
    hash *= 1099511628211ULL;
  }
  return hash;
}

constexpr size_t operator""_h(const char *str, size_t len) noexcept { return hash_str(std::string_view(str, len)); }

#endif
