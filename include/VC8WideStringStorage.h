#pragma once
#include "VC8StringOperations.h"

// Some VC8 stack frames hold the string in word-aligned storage without a
// second /GS cookie.
class VC8WideStringStorage
{
  public:
    __forceinline explicit VC8WideStringStorage(const wchar_t *text)
    {
        get().std::basic_string<wchar_t>::basic_string(text);
    }
    __forceinline explicit VC8WideStringStorage(const std::wstring &text)
    {
        get().std::basic_string<wchar_t>::basic_string(text);
    }
    __forceinline VC8WideStringStorage(const VC8WideStringStorage &other)
    {
        get().std::basic_string<wchar_t>::basic_string(other.get());
    }
    __forceinline ~VC8WideStringStorage()
    {
        get().~basic_string();
    }
    __forceinline VC8WideStringStorage &operator=(const VC8WideStringStorage &other)
    {
        get() = other.get();
        return *this;
    }
    __forceinline std::wstring &get()
    {
        return *reinterpret_cast<std::wstring *>(words);
    }
    __forceinline const std::wstring &get() const
    {
        return *reinterpret_cast<const std::wstring *>(words);
    }

  private:
    unsigned words[sizeof(std::wstring) / sizeof(unsigned)];
};
