#pragma once

#include <string>

namespace Gff4
{
// These callers keep their string temporaries in word-aligned storage.
// VC8 emits a different /GS frame for a local containing its inline wchar_t
// buffer.
class StringStorage
{
  public:
    __forceinline StringStorage(const wchar_t *text)
    {
        value().NativeString::basic_string(text);
    }
    __forceinline ~StringStorage()
    {
        value().~NativeString();
    }
    __forceinline std::wstring &value()
    {
        return *reinterpret_cast<NativeString *>(words);
    }

  private:
    typedef std::wstring NativeString;
    unsigned int words[sizeof(NativeString) / sizeof(unsigned int)];
};
} // namespace Gff4
