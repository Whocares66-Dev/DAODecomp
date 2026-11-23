#define XMLBUILDER_OUT_OF_LINE
#include "../../include/GraphicsStructures/XMLBuilder.h"

// From src/Rendering/0x0057F750_GraphicsStructures_XMLBuilder_XMLBuilder.cpp
// FUNCTION: 0x0057F750
inline GraphicsStructures::XMLBuilder::~XMLBuilder() {}

// Keep an emitted copy for the annotated owner and its vftable check.
#pragma optimize("", off)
void EmitXMLBuilderDestructor(GraphicsStructures::XMLBuilder* p) { p->GraphicsStructures::XMLBuilder::~XMLBuilder(); }
#pragma optimize("", on)
