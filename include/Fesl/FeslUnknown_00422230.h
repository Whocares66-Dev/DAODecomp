#pragma once

namespace Fesl
{

class FeslUnknown_0041F960;
struct FeslUnknown_00421FB0;
struct FeslUnknown_00426370;
struct FeslUnknown_00422100;
struct FeslUnknown_004221B0;

// The next-chunk cursor constructed by 0x00422230.
class FeslUnknown_00422230
{
  public:
    explicit FeslUnknown_00422230(FeslUnknown_0041F960 *fields); // 0x00422230

    bool FUN_00421FF0(FeslUnknown_00426370 *value); // 0x00421FF0
    bool FUN_004261B0(FeslUnknown_00421FB0 *value); // 0x004261B0
    bool FUN_00422120(FeslUnknown_00422100 *value); // 0x00422120
    bool FUN_00426790(FeslUnknown_004221B0 *value); // 0x00426790

  private:
    FeslUnknown_0041F960 *owner;
    int index;
    bool nextChunk;
};

} // namespace Fesl
