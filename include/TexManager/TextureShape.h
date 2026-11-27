#pragma once
// Drafted by tools/gen_headers.py for TexManager::TextureShape: verify and fix;
// every line is from what matched files prove. sizeof 0x14 (structs.csv /
// matched files), 0 virtual slots own, 0 overrides.
#include <stddef.h>
class TextureShape;

namespace TexManager {
class TextureShape {
public:
  int operator<(const TextureShape &other) const; // 0x00847870

  int a; // +0x0
  int b; // +0x4
  int c; // +0x8
  int d; // +0xC
  int e; // +0x10
};
} // namespace TexManager
typedef char TexManager__TextureShape_off_a
    [offsetof(TexManager::TextureShape, a) == 0x0 ? 1 : -1];
typedef char TexManager__TextureShape_off_b
    [offsetof(TexManager::TextureShape, b) == 0x4 ? 1 : -1];
typedef char TexManager__TextureShape_off_c
    [offsetof(TexManager::TextureShape, c) == 0x8 ? 1 : -1];
typedef char TexManager__TextureShape_off_d
    [offsetof(TexManager::TextureShape, d) == 0xC ? 1 : -1];
typedef char TexManager__TextureShape_off_e
    [offsetof(TexManager::TextureShape, e) == 0x10 ? 1 : -1];
typedef char TexManager__TextureShape_size
    [sizeof(TexManager::TextureShape) == 0x14 ? 1 : -1];
