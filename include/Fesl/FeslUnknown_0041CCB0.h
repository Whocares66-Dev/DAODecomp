#pragma once

namespace Fesl
{

// Default initialization for a 32-byte text field and its two counters.
class FeslUnknown_0041CCB0
{
  public:
    __forceinline char *GetText()
    {
        return text;
    }
    FeslUnknown_0041CCB0(); // 0x0041CCB0

  private:
    char text[32];
    int unk20;
    int unk24;
};

} // namespace Fesl
