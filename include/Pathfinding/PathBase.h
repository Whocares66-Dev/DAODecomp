#pragma once

namespace ECMemory { void operator_delete(void* p); }
namespace std {
template<class T> struct vector {
    int unk0;
    T* first;
    T* last;
    T* end;
    vector() { first = 0; last = 0; end = 0; }
    void resize(unsigned int count, T value);
    __forceinline void _Tidy() throw() {
        if (first) ECMemory::operator_delete(first);
        first = 0; last = 0; end = 0;
    }
    __forceinline void Tidy() { _Tidy(); }
    ~vector() throw() { _Tidy(); }
};
}

namespace Pathfinding {
class PathBase {
public:
    ~PathBase();
    PathBase();
    bool flag0;  // +0x0 own, 1 files [type?]
    bool flag1;  // +0x1 own, 1 files
    char pad_0002[0x2];  // +0x2 unproven
    std::vector<void*> vecA;  // +0x4 own, 1 files; overlapped by weaker: PathVec vecA +0x8
    std::vector<void*> vecB;  // +0x14 own, 1 files; also: int unk14 (own, 1 files); overlapped by weaker: PathVec vecB +0x18
    int unk24;  // +0x24 own, 1 files
    int unk28;  // +0x28 own, 1 files
    int unk2C;  // +0x2C own, 1 files
    int unk30;  // +0x30 own, 1 files
    int unk34;  // +0x34 own, 1 files
    volatile float unk38;  // +0x38 own, 1 files [width from tsv]
    int unk3C;  // +0x3C own, 1 files
    int unk40;  // +0x40 own, 1 files
    int unk44;  // +0x44 own, 1 files
    int unk48;  // +0x48 own, 1 files
    int unk4C;  // +0x4C own, 1 files
    float unk50;  // +0x50 own, 1 files
    float unk54;  // +0x54 own, 1 files
    float unk58;  // +0x58 own, 1 files
    int unk5C;  // +0x5C own, 1 files
    float unk60;  // +0x60 own, 1 files
    float unk64;  // +0x64 own, 1 files
    float unk68;  // +0x68 own, 1 files
};
}
