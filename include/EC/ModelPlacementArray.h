#pragma once

namespace EC
{
class ModelPlacement;

class ModelPlacementArray
{
  public:
    EC::ModelPlacement *GetAt(int index);               // 0x005380D0
    ~ModelPlacementArray();               // 0x005CE1B0
    void SetCapacity(unsigned int count); // 0x005CEF40
    ModelPlacementArray(int count);       // 0x005CF760
    ModelPlacement *Data();                         // 0x005D2120
    void SetSize(unsigned int count);     // 0x005D3560
    ModelPlacement *base;
    union {
        int unk4;
        unsigned int count;
    };
    int unk8;
};
} // namespace EC
