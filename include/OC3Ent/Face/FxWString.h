#pragma once

namespace OC3Ent
{
namespace Face
{

class FxWString
{
  public:
    wchar_t *data;
    int allocatedBytes; // +0x4: (length + 1) * 2, passed to FxAlloc and FxFree
    static wchar_t *__cdecl WidenChars(wchar_t *dst, const char *src,
                                       unsigned int count); // 0x0084C660
    FxWString(const char *ansi);                            // 0x0084C6A0
    ~FxWString();                                           // 0x0084C6F0
    __forceinline const wchar_t *GetData() const
    {
        return data;
    }
};

} // namespace Face
} // namespace OC3Ent
