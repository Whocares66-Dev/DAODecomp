#pragma once

class ResourceHandle
{
  public:
    void *target;
    bool weak;
    void *GetDword_0x0(); // 0x004621C0: the linker-folded `mov eax,[ecx]` getter
                          // (reads target)
    ResourceHandle &operator=(const ResourceHandle &other);
};
