#pragma once
#include "Graphics/IMemoryFootprint.h"

#ifndef WIN32
#define WIN32
#endif
#pragma push_macro("min")
#pragma push_macro("max")
#undef min
#undef max
#include <Nx.h>
#pragma pop_macro("max")
#pragma pop_macro("min")

namespace Physics
{

class MemoryWriteStream;
class MemoryReadStream;

class MemoryStream : public Graphics::IMemoryFootprint
{
  public:
    MemoryStream();                                                // 0x00830090
    virtual ~MemoryStream();                                       // 0x00830100
    virtual void GetMemoryFootprint(int *, int *);                 // 0x00830030
    virtual MemoryStream *storeByte(unsigned char);                // 0x0082FF70
    virtual MemoryStream *storeWord(NxU16);                        // 0x0082FF90
    virtual MemoryStream *storeDword(int);                         // 0x0082FFB0
    virtual MemoryStream *storeFloat(float);                       // 0x0082FFD0
    virtual MemoryStream *storeDouble(double);                     // 0x0082FFF0
    virtual MemoryStream *storeBuffer(const void *, unsigned int); // 0x00830010
    virtual MemoryStream *Clone();                                 // 0x00830190
    MemoryReadStream MakeReadStream();                             // 0x00830160
    MemoryWriteStream *buffer;
};
} // namespace Physics
