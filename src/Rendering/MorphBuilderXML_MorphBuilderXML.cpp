// The original translation unit of the object 0x00587BD0..0x00587C30 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "GraphicsStructures/MorphBuilderXML.h"
#include "GraphicsStructures/Morph.h"
#include "GraphicsStructures/MorphPartXMLBuilder.h"
#include "GraphicsStructures/MorphNodeXMLBuilder.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECStringHashParams.h"
#include "Resources.h"
#include "Gff4/Field.h"
#include "Gff4/ImageView.h"
#include "Gff4/ListReader.h"
#include "Gff4/StructReader.h"

extern "C" int __cdecl _wcsicmp(const wchar_t *string1, const wchar_t *string2);

typedef stdext::hash_map<ECBase::ECString, GraphicsStructures::Morph::NodeInfo> MorphNodeMap;

template <> GraphicsStructures::Morph::NodeInfo &MorphNodeMap::operator[](const ECBase::ECString &);

extern ECBase::ECString g_morphNameAttribute;

extern ECBase::ECString g_morphBuilderMorExtension;

// From
// src/Rendering/0x00587BD0_GraphicsStructures_MorphBuilderXML_MorphBuilderXML.cpp
// FUNCTION: 0x00587BD0
GraphicsStructures::MorphBuilderXML::MorphBuilderXML(void *owner) : morph(0), owner(owner), unk18(0)
{
}

// From
// src/Rendering/0x00587C00_GraphicsStructures_MorphBuilderXML_MorphBuilderXML.cpp
// FUNCTION: 0x00587C00
GraphicsStructures::MorphBuilderXML::~MorphBuilderXML()
{
    morph = 0;
    unk18 = 0;
}

// From
// src/Rendering/0x00587C20_GraphicsStructures_MorphBuilderXML_TakeMorph.cpp
// FUNCTION: 0x00587C20
void *GraphicsStructures::MorphBuilderXML::TakeMorph()
{
    void *p = morph;
    morph = 0;
    unk18 = 0;
    return p;
}

namespace GraphicsStructures
{

// These two inlined calls preserve VC8's string-temporary layout and push_back
// argument order in both name-list loops.

} // namespace GraphicsStructures
