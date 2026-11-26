#include "Gff4/StructReader.h"
#include "GraphicsStructures/ModelHierarchyReader.h"
#include "GraphicsStructures/ObjectNodeLightProbe.h"
#include <vector>

typedef ECBase::ECString (Gff4::StructReader::*StringValueReader)(unsigned int, const ECBase::ECString&);

template<> void std::vector<unsigned int>::push_back(const unsigned int& val);

// FUNCTION: 0x0058E5D0
bool GraphicsStructures::ModelHierarchyReader::ReadLightProbeEnvMapNode(Gff4::StructReader* structReader, ObjectNodeLightProbeBlueprint* blueprint)
{
    std::vector<unsigned int>& stack = *reinterpret_cast<std::vector<unsigned int>*>(&ptrs);
    stack.push_back(7);
    blueprint->envMapName = (structReader->*reinterpret_cast<StringValueReader>(&Gff4::StructReader::ReadWStringById))(0xc20, ECBase::ECString());
    stack.pop_back();
    return true;
}
