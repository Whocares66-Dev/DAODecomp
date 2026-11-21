#pragma once

namespace EC {
class __declspec(align(16)) ModelPlacement {
public:
    ModelPlacement();
    ~ModelPlacement();
    void* operator=(void* other);
    int pad[0x50];
};
class ModelPlacementArray {
public:
    void* GetAt(int index);
    ~ModelPlacementArray();
    void SetCapacity(unsigned int count);
    ModelPlacementArray(int count);
    void* Data();
    void SetSize(unsigned int count);
    ModelPlacement* base;
    union { int unk4; unsigned int count; };
    int unk8;  // +0x8 own, 3 files; also: unsigned int unk8 (own, 1 files)
};
}

