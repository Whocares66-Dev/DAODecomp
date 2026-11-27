#pragma once
#include <stddef.h>
#include <xmmintrin.h>
#include <string.h>
#include <vector>
#include <hash_map>
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "Graphics/IMemoryFootprint.h"
#include "Graphics/GraphicsDriver.h"
#include "GraphicsStructures/XMLBuilder.h"
#include "GraphicsStructures/MaterialObjectInstancePropertiesBuilder.h"
#include "GraphicsStructures/Morph.h"
#include "GraphicsStructures/TransformBuilder.h"
#include "GraphicsStructures/VertexElement.h"
#include "XMLParser3000/XMLNodeBuilder.h"

namespace GraphicsStructures {
class StreamDataXMLBuilder;
struct Vec4 { float x, y, z, w; };

class MorphNodeXMLBuilder : public XMLParser3000::XMLNodeBuilder {
public:
    MorphNodeXMLBuilder(void* owner);                                               // 0x005888A0
    virtual Morph::NodeInfo* vf18();                                                // 0x00818630
    virtual ~MorphNodeXMLBuilder();                                                 // 0x00588410
    virtual void ReadAttributes(void* attributeMap);                                // 0x00589C90
    virtual void* StartChildElement(const wchar_t* name, void* attributeMap);       // 0x005892C0
    virtual bool EndChildElement(const wchar_t* name, void* child, bool* done);     // 0x00588490
    virtual void EndElement(const wchar_t* unused);                                 // 0x005885B0

    Morph::NodeInfo nodeInfo;                                                       // +0x10
    ECBase::ECString morphName;                                                     // +0x34
    ECBase::ECDynArray<StreamDataXMLBuilder*> list;                                 // +0x50
    Graphics::GraphicsDriver* owner;                                                // +0x60
    bool flag64;                                                                    // +0x64
};

typedef char MorphNodeXMLBuilder_off_nodeInfo[offsetof(MorphNodeXMLBuilder, nodeInfo) == 0x10 ? 1 : -1];
typedef char MorphNodeXMLBuilder_off_morphName[offsetof(MorphNodeXMLBuilder, morphName) == 0x34 ? 1 : -1];
typedef char MorphNodeXMLBuilder_off_list[offsetof(MorphNodeXMLBuilder, list) == 0x50 ? 1 : -1];
typedef char MorphNodeXMLBuilder_off_owner[offsetof(MorphNodeXMLBuilder, owner) == 0x60 ? 1 : -1];
typedef char MorphNodeXMLBuilder_off_flag64[offsetof(MorphNodeXMLBuilder, flag64) == 0x64 ? 1 : -1];

}
