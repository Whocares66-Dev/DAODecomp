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
    int unk0;  // +0x0
    int count; // +0x4
};
