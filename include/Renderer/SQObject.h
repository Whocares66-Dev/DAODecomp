#pragma once

namespace Renderer {
class SQObject {
public:
    void GetClasses(unsigned int* count, void*** data);
    char pad_0000[0xC];  // +0x0 unproven
    unsigned version;  // +0xC used, 1 files [thin]
    char pad_0010[0x4];  // +0x10 unproven
    void** first;  // +0x14 own, 1 files; overlapped by weaker: std::vector<void*> classes +0x10
    void** last;  // +0x18 own, 1 files
};
}
