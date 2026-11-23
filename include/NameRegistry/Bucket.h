#pragma once

#include "VC8StringOperations.h"

namespace NameRegistry {
class Bucket {
public:
    int unk0;
    std::wstring* text4;
    int pad8[14];
    std::wstring name40;
    ~Bucket();
};
}
