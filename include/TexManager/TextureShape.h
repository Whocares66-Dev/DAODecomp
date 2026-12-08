#pragma once
// Drafted by tools/gen_headers.py for TexManager::TextureShape: verify and fix;
// every line is from what matched files prove. sizeof 0x14 (structs.csv /
// matched files), 0 virtual slots own, 0 overrides.
#include <stddef.h>
class TextureShape;

namespace TexManager
{
class TextureShape
{
  public:
    bool operator<(const TextureShape &other) const; // 0x00847870

    int a; // +0x0
    int b; // +0x4
    int c; // +0x8
    int d; // +0xC
    int e; // +0x10
};
} // namespace TexManager
