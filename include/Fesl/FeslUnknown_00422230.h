#pragma once

namespace Fesl
{

class FeslUnknown_0041F960;

// The next-chunk cursor constructed by 0x00422230.
class FeslUnknown_00422230
{
  public:
    explicit FeslUnknown_00422230(FeslUnknown_0041F960 *fields); // 0x00422230

  private:
    FeslUnknown_0041F960 *owner;
    int index;
    bool nextChunk;
};

} // namespace Fesl
