#pragma once
#include "ECFileAccess/FileAccess.h"
#include "ECBase/ECString.h"
#include "XMLParser2/IXMLParser.h"
#pragma push_macro("DAO_ADOPT_AREA_LOAD_TYPES")
#ifndef DAO_ADOPT_AREA_LOAD_TYPES
#define DAO_ADOPT_AREA_LOAD_TYPES
#endif
#pragma push_macro("resource")
#define resource ptr
#include "Resources.h"
#pragma pop_macro("resource")
#pragma pop_macro("DAO_ADOPT_AREA_LOAD_TYPES")

namespace XMLParser2
{
class SimpleXMLBuilderHelper
{
  public:
    virtual ~SimpleXMLBuilderHelper(); // slot 0, 0x008521B0

    SimpleXMLBuilderHelper(void *name, bool fromResources);
    void *unk4;       // +0x4 own, 3 files; also: int unk04 (base-of-matched, 3 files)
    Resources unk8;   // +0x8 own, 2 files [width from tsv]; also: int unk08
                      // (base-of-matched, 3 files), int unk8 (base-of-matched, 1 files)
    IXMLParser *unkC; // +0xC own, 1 files; also: int unk0C (base-of-matched, 3
                      // files), XMLParserBase* unkC (base-of-matched, 1 files)
};
} // namespace XMLParser2
