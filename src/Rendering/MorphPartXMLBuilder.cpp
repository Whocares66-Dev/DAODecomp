#include "../../include/GraphicsStructures/MorphPartXMLBuilder.h"

extern std::wstring g_morphNameAttribute;

// From src/Rendering/0x00587D50_GraphicsStructures_MorphPartXMLBuilder_MorphPartXMLBuilder.cpp
// FUNCTION: 0x00587D50
GraphicsStructures::MorphPartXMLBuilder::MorphPartXMLBuilder()
{
}

// From src/Rendering/0x00587DB0_GraphicsStructures_MorphPartXMLBuilder_MorphPartXMLBuilder.cpp
// FUNCTION: 0x00587DB0
GraphicsStructures::MorphPartXMLBuilder::~MorphPartXMLBuilder()
{
}

// From src/Rendering/0x00589C70_GraphicsStructures_MorphPartXMLBuilder_ReadAttributes.cpp
// FUNCTION: 0x00589C70
void GraphicsStructures::MorphPartXMLBuilder::ReadAttributes(stdext::hash_map<std::wstring, std::wstring>* attributeMap)
{
    morphName = (*attributeMap)[g_morphNameAttribute];
}
