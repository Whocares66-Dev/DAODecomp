#include "GraphicsStructures/ModelHierarchyReader.h"

#include "Gff4/ImageView.h"
#include "Gff4/StructReader.h"
#include "GraphicsStructures/ObjectNodeLightProbe.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include "Resources.h"

// ReadWStringById exposes the hidden ECString result pointer in the shared header.
typedef ECBase::ECString (Gff4::StructReader::*StringValueReader)(unsigned int, const ECBase::ECString&);
template<> ECBase::ECDynArray<ECBase::ECString>::~ECDynArray();
template<> void std::vector<unsigned int>::push_back(const unsigned int& val);
extern int DAT_00AF046C;

// FUNCTION: 0x00576060
GraphicsStructures::ModelHierarchyReader::~ModelHierarchyReader()
{
}

// FUNCTION: 0x0057A510
Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> GraphicsStructures::ModelHierarchyReader::GetBlueprint()
{
    return blueprint;
}

// FUNCTION: 0x0058C1A0
bool GraphicsStructures::ModelHierarchyReader::VisitChildNodeAndFinish(void* node)
{
    VisitNodeChildren(static_cast<ObjectNodeBlueprint*>(node));
    static_cast<ObjectNodeEmitterBlueprint*>(node)->FinishLoading();
    return true;
}

// FUNCTION: 0x0058C1C0
bool GraphicsStructures::ModelHierarchyReader::VisitChildNode(ObjectNodeBlueprint* node)
{
    VisitNodeChildren(node);
    return true;
}

// FUNCTION: 0x0058C940
bool GraphicsStructures::ModelHierarchyReader::VisitLightProbeNode(ObjectNodeLightProbeBlueprint* probeNode)
{
    VisitNodeChildren(probeNode);
    if (probeNode->envMapName.length() != 0)
        probeNode->LoadEnvMap(probeNode->envMapName);
    return true;
}

// FUNCTION: 0x0058E5D0
bool GraphicsStructures::ModelHierarchyReader::ReadLightProbeEnvMapNode(Gff4::StructReader* structReader, ObjectNodeLightProbeBlueprint* blueprint)
{
    fieldIds.push_back(7);
    blueprint->envMapName = (structReader->*reinterpret_cast<StringValueReader>(&Gff4::StructReader::ReadWStringById))(0xc20, ECBase::ECString());
    fieldIds.pop_back();
    return true;
}

// FUNCTION: 0x00590C80
GraphicsStructures::ModelHierarchyReader::ModelHierarchyReader(unsigned int arg) : unk20(arg)
{
}

// FUNCTION: 0x00596820
bool GraphicsStructures::ModelHierarchyReader::FinishOwnBlueprint()
{
    return FinishBlueprint(&blueprint);
}

// FUNCTION: 0x00596830
bool GraphicsStructures::ModelHierarchyReader::ReadGff4(const void* image, unsigned int size)
{
    Gff4::ImageView view(const_cast<void*>(image), size);
    if (!view.IsValid()) {
        return false;
    }

    Gff4::StructReader reader = view.GetRootStructReader();
    blueprint = ReadObjectBlueprint(&reader);
    if (!blueprint.IsValid()) {
        return false;
    }
    return FinishOwnBlueprint();
}

// FUNCTION: 0x005968B0
bool GraphicsStructures::ModelHierarchyReader::LoadModelHierarchy(void* id)
{
    bool result = false;
    Resources resource = Resources::Find(id, DAT_00AF046C);
    if (resource.resource != 0)
        result = ReadGff4(resource.Data(), resource.Size());
    return result;
}
