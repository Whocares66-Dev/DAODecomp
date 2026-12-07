#pragma once
#include <stddef.h>
#include "XMLParser2/SimpleXMLBuilder.h"
namespace ECBase { template <class T> class ECDynArray; }

struct Range5
{
    int idx;
    float a, b, c, d;
};

class ScaleformAtlasMap
{
  public:
    bool Insert(const ECBase::ECString &name, const Range5 &record); // 0x00526DE0
};

class ScaleformAtlasReader : public XMLParser2::SimpleXMLBuilder
{
  public:
    ScaleformAtlasReader(ECBase::ECString *xmlName, ScaleformAtlasMap *atlasTable,
                         ECBase::ECDynArray<ECBase::ECString> *textureNames); // 0x005265E0
    virtual ~ScaleformAtlasReader();          // 0x00526620
    virtual void StartElement(const ECBase::ECString &elementName,
                              XMLParser2::XMLAttributes &attributes); // 0x00526E80

    // LoadAtlasFile calls this folded wrapper for virtual slot 1 (Parse, 0x00852060).
    __declspec(noinline) bool ParseAtlas() // 0x00442940
    {
        return Parse();
    }

    ScaleformAtlasMap *atlasTable;                      // +0x44
    ECBase::ECDynArray<ECBase::ECString> *textureNames; // +0x48
};

typedef char ScaleformAtlasReader_size[sizeof(ScaleformAtlasReader) == 0x4C ? 1 : -1];
typedef char ScaleformAtlasReader_offsets[(offsetof(ScaleformAtlasReader, atlasTable) == 0x44 &&
                                           offsetof(ScaleformAtlasReader, textureNames) == 0x48)
                                              ? 1
                                              : -1];
