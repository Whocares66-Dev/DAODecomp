#include "GraphicsStructures/ModelHierarchyReader.h"
#include <string>
#include <vector>
#include "Multithreading/SynchSafePointer.h"
#include "Gff4/StructReader.h"
#include "GraphicsStructures/ObjectNodeLightProbe.h"
#include "Resources.h"

typedef ECBase::ECString (Gff4::StructReader::*StringValueReader)(unsigned int, const ECBase::ECString&);
template<> void std::vector<unsigned int>::push_back(const unsigned int& val);
extern int DAT_00AF046C;

// From src/Rendering/0x00576060_GraphicsStructures_ModelHierarchyReader_ModelHierarchyReader.cpp

// FUNCTION: 0x00576060
GraphicsStructures::ModelHierarchyReader::~ModelHierarchyReader() { }

// From src/Rendering/0x00596820_GraphicsStructures_ModelHierarchyReader_FinishOwnBlueprint.cpp
// FUNCTION: 0x00596820
bool GraphicsStructures::ModelHierarchyReader::FinishOwnBlueprint()
{
    return FinishBlueprint((char*)this + 0x24);
}

// From src/Rendering/0x0058E5D0_GraphicsStructures_ModelHierarchyReader_ReadLightProbeEnvMapNode.cpp
// FUNCTION: 0x0058E5D0
bool GraphicsStructures::ModelHierarchyReader::ReadLightProbeEnvMapNode(Gff4::StructReader* structReader, ObjectNodeLightProbeBlueprint* blueprint)
{
    std::vector<unsigned int>& stack = *reinterpret_cast<std::vector<unsigned int>*>(&ptrs);
    stack.push_back(7);
    blueprint->envMapName = (structReader->*reinterpret_cast<StringValueReader>(&Gff4::StructReader::ReadWStringById))(0xc20, ECBase::ECString());
    stack.pop_back();
    return true;
}

// From src/Rendering/0x005968B0_GraphicsStructures_LoadModelHierarchy.cpp
// FUNCTION: 0x005968B0
bool GraphicsStructures::ModelHierarchyReader::LoadModelHierarchy(void* id)
{
    bool result = false;
    Resources resource = Resources::Find(id, DAT_00AF046C);
    if (resource.resource != 0)
        result = ReadGff4(resource.Data(), resource.Size());
    return result;
}
