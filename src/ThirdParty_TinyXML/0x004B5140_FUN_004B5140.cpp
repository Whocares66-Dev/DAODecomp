#include "TiXmlString.h"
inline TiXmlString::~TiXmlString()
{
    if (rep_ != nullrep_)
        ::operator delete(rep_);
}
class TiXmlStringAllocation : public TiXmlString
{
  public:
    __declspec(noinline) void init(unsigned sz, unsigned cap);
};
void TiXmlStringAllocation::init(unsigned sz, unsigned cap)
{
    if (cap)
    {
        rep_ = (char *)new int[(cap + 15) >> 2];
        ((Rep *)rep_)->size = sz;
        rep_[sz + sizeof(Rep)] = 0;
        ((Rep *)rep_)->capacity = cap;
    }
    else
        rep_ = nullrep_;
}
// Reserves space for the string while preserving its contents.
// FUNCTION: 0x004B5140
void TiXmlString::reserve(size_t cap)
{
    if (cap > capacity())
    {
        TiXmlStringAllocation tmp;
        tmp.init(size(), cap);
        memcpy(tmp.start(), start(), size());
        char *p = rep_;
        rep_ = tmp.rep_;
        tmp.rep_ = p;
    }
}
