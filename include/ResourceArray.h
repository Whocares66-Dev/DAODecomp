#pragma once
// ResourceArray: the growable array of Resource (0x40 bytes each) an
// ECResMan::ErfSource holds at +0xBC. Layout read from Clear 0x004D0C80:
// [this+4] first, [this+8] last, [this+0xC] end of storage (a VC8
// std::vector<Resource>: allocator pad at +0, three pointers), so sizeof 0x10;
// ErfSource proves it too (its next member, `flag`, is at +0xCC while the array
// starts at +0xBC; include/ECResMan/ErfSource.h still carries that as
// padBC[0x10]). The four statics are the element-wise copy/fill helpers the
// library files under ResourceArray: cdecl, element = Resource (the library's
// `ResourceArray::Entry`; the matched sources spell it with a local struct of
// Resource's layout).
#include "Resource.h"
#include <vector>

class ResourceArray
{
  public:
    typedef Resource Entry;
    static Entry *__cdecl Copy(Entry *first, Entry *last,
                               Entry *dest); // 0x004CC4A0: dest[i] = first[i], returns end of dest
    static Entry *__cdecl CopyBackward(Entry *first, Entry *last,
                                       Entry *dest); // 0x004CC520: copies from the back, dest is the end
    static void __cdecl Fill(Entry *first, Entry *last,
                             Entry *src); // 0x004CC920: every element = *src
    static Entry *__cdecl CopyToNew(Entry *first, Entry *last,
                                    Entry *dest); // 0x004CCDF0: copy-constructs into raw storage,
                                                  // destroys on throw
    void Clear(bool destroy);                     // 0x004D0C80: true frees the storage, false resizes to 0

    std::vector<Resource> vec; // +0x00 (first at +4, last at +8, end at +0xC)
};
typedef char ResourceArray_size[sizeof(ResourceArray) == 0x10 ? 1 : -1];
