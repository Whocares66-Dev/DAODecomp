#pragma once

class SafePointerNameMap
{
  public:
    struct Node
    {
        SafePointerNameMap *owner;
        int index;
    };
    void *FindOrDefault(void *name);
    int unk0;  // +0x0 own, 1 files
    int count; // +0x4 own, 1 files
};
