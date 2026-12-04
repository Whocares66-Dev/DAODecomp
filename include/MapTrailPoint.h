#pragma once

namespace Gff4
{
class StructReader;
}

class MapTrailPoint
{
  public:
    __declspec(noalias) virtual ~MapTrailPoint(); // slot 0, deleting destructor
                                                  // 0x007C54F0
    MapTrailPoint();
    __declspec(noalias) void LoadFromResource(Gff4::StructReader *resourceStruct);
    float x; // +0x4
    float y; // +0x8
};
