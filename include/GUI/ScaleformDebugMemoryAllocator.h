#pragma once

#include "../GDebugAllocator.h"

namespace GUI
{
class ScaleformDebugMemoryAllocator : public GDebugAllocator
{
  public:
    virtual void Free(char *p, int blocktype, const char *pfilename, int line,
                      const char *pclassname); // override slot 1, matched, 0x00510F40
    virtual void *Alloc(unsigned int size, int blocktype, const char *pfilename, int line,
                        const char *pclassname); // override slot 2, matched, 0x00510F50
    virtual void *Realloc(void *p, unsigned int size, int blocktype, const char *pfilename, int line,
                          const char *pclassname); // override slot 3, matched, 0x00510F60
    virtual void FreeAligned(char *p, int blocktype, const char *pfilename, int line,
                             const char *pclassname); // override slot 4, 0x00510F40 (folded with Free)
    virtual void *AllocAligned(unsigned int size, unsigned int align, unsigned int extra, int blocktype,
                               const char *pfilename, int line,
                               const char *pclassname); // override slot 5, matched, 0x00510F80
};
} // namespace GUI
