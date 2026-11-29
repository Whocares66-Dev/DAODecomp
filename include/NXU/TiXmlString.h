#pragma once
#include <string.h>
#pragma intrinsic(strlen)
extern unsigned DAT_00c3ec58[];
namespace ECMemory
{
void __cdecl Free(void *p);
}
namespace NXU
{
class TiXmlString
{
  public:
    typedef unsigned int size_type;
    TiXmlString() : rep((char *)DAT_00c3ec58)
    {
    }
    TiXmlString(const char *str);
    ~TiXmlString()
    {
        if (rep != (char *)DAT_00c3ec58)
            ECMemory::Free(rep);
    }
    size_type length() const
    {
        return reinterpret_cast<size_type *>(rep)[0];
    }
    size_type capacity() const
    {
        return reinterpret_cast<size_type *>(rep)[1];
    }
    char *data() const
    {
        return rep + 8;
    }
    void FUN_008D5E60(size_type sz, size_type cap);
    void init(size_type sz, size_type cap); // 0x008D5E60
    void reserve(size_type cap);
    void swap(TiXmlString &other)
    {
        char *p = rep;
        rep = other.rep;
        other.rep = p;
    }
    TiXmlString &assign(const char *s, unsigned n);
    TiXmlString &append(const char *str, unsigned len);
    void operator=(const char *copy);
    char *rep;
};
} // namespace NXU
