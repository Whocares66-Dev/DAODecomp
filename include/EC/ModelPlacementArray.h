#pragma once

namespace EC
{
class ModelPlacement;

class ModelPlacementArray
{
  public:
    EC::ModelPlacement *GetAt(int index);       // 0x005380D0
    ~ModelPlacementArray();                     // 0x005CE1B0
    void SetCapacity(unsigned int newCapacity); // 0x005CEF40
    ModelPlacementArray(int initialCapacity);   // 0x005CF760
    ModelPlacement *Data();                     // 0x005D2120
    void SetSize(unsigned int newCount);        // 0x005D3560
    ModelPlacement *base;                       // +0x00
    unsigned int count;                         // +0x04
    unsigned int capacity;                      // +0x08
};
} // namespace EC
