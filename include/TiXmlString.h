#pragma once
#include <stddef.h>
#include <string.h>

class TiXmlString
{
  public:
    struct Rep
    {
        size_t size;
        size_t capacity;
    };
    TiXmlString() : rep_(nullrep_)
    {
    }
    TiXmlString(const char *copy);
    ~TiXmlString();
    inline char *alloc(unsigned int sz, unsigned int cap)
    {
        unsigned int *p = (unsigned int *)nullrep_;
        if (cap != 0)
        {
            p = new unsigned int[(cap + 0xf) >> 2];
            p[0] = sz;
            ((char *)p)[sz + 8] = 0;
            p[1] = cap;
        }
        return (char *)p;
    }
    void init(unsigned sz, unsigned cap); // 0x004B50F0
    void reserve(size_t cap);
    size_t size() const
    {
        return ((Rep *)rep_)->size;
    }
    size_t capacity() const
    {
        return ((Rep *)rep_)->capacity;
    }
    char *start() const
    {
        return rep_ + sizeof(Rep);
    }
    void set_size(size_t sz)
    {
        ((Rep *)rep_)->size = sz;
    }
    TiXmlString &assign(const char *str, unsigned int len);
    TiXmlString &append(const char *str, size_t len);
    TiXmlString &operator=(const char *copy);
    TiXmlString &operator+=(const TiXmlString &suffix);
    static char nullrep_[12];
    char *rep_;
};
