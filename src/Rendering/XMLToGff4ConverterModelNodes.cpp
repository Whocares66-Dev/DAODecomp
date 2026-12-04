#include "GraphicsStructures/XMLToGff4Converter.h"
#include "XML_Document_Node.h"
#include <utility>
#include <intrin.h>
#pragma intrinsic(_ReadBarrier, _WriteBarrier, _ReadWriteBarrier)

static __forceinline unsigned char *ModelDataBegin(std::vector<unsigned char> &data)
{
    if (!data.empty())
        return &*data.begin();
    return 0;
}

static __forceinline void WriteModelChildEntry(const std::pair<Gff4::FlatFile *, unsigned> &entry, Gff4::FlatRef child)
{
    unsigned offset = static_cast<unsigned char *>(child.GetDataPtr()) - ModelDataBegin(entry.first->data);
    reinterpret_cast<unsigned *>(entry.second + ModelDataBegin(entry.first->data))[1] = offset;
    // The first word identifies a struct reference and its template.
    unsigned tag = child.index | 0x40000000;
    reinterpret_cast<unsigned *>(entry.second + ModelDataBegin(entry.first->data))[0] = tag;
}

// FUNCTION: 0x005A62B0
void GraphicsStructures::XMLToGff4Converter::ReadXMLModelNodes(XML_Document_Node *node, Gff4::FlatRef *ref)
{
    PushNodeType(node->GetName());
    if (node->children.size() != 0)
    {
        Gff4::FlatFile *file = ref->file;
        unsigned long offset;
        std::vector<unsigned long> offsets;
        const std::vector<XML_Document_Node *> &children = node->children;
        for (std::vector<XML_Document_Node *>::const_iterator it = children.begin(); it != children.end(); ++it)
        {
            ECBase::ECString name = (*it)->GetName();
            if (name.EqualsNoCase(L"Data") && GetCurrentNodeType() == 16)
            {
                Gff4::FlatRef emptyChild;
                emptyChild.file = 0;
                ReadXMLModelNodes(*it, &emptyChild);
            }
            else
            {
                if (name.EqualsNoCase(L"Node") || name.EqualsNoCase(L"BoneHierarchy"))
                    offset = file->AllocStruct(tmplNode, 0);
                else if (name.EqualsNoCase(L"NodeMesh") || name.EqualsNoCase(L"MeshHierarchy"))
                    offset = file->AllocStruct(tmplMesh, 0);
                else if (name.EqualsNoCase(L"NodePointLight") || name.EqualsNoCase(L"NodeLightHierarchy"))
                    offset = file->AllocStruct(tmplPointLight, 0);
                else if (name.EqualsNoCase(L"NodeWeapontrail"))
                    offset = file->AllocStruct(tmplWeaponTrail, 0);
                else if (name.EqualsNoCase(L"NodeAmbientLight"))
                    offset = file->AllocStruct(tmplAmbientLight, 0);
                else if (name.EqualsNoCase(L"NodeLightProbe"))
                {
                    offset = file->AllocStruct(tmplLightProbe, 0);
                }
                else if (name.EqualsNoCase(L"NodeCrustHierarchy"))
                    offset = file->AllocStruct(tmplCrust, 0);
                else if (name.EqualsNoCase(L"NodeEmitter"))
                    offset = file->AllocStruct(tmplEmitter, 0);
                else if (name.EqualsNoCase(L"AgeMap"))
                    offset = file->AllocStruct(tmplAgeMap, 0);
                else if (name.EqualsNoCase(L"AgeMapElement"))
                    offset = file->AllocStruct(tmplAgeMapElement, 0);
                else if (name.EqualsNoCase(L"SplatParticle"))
                    offset = file->AllocStruct(tmplSplat, 0);
                else if (name.EqualsNoCase(L"SpawnVolume"))
                    offset = file->AllocStruct(tmplSpawnVolume, 0);
                else if (name.EqualsNoCase(L"EmitterAttachments"))
                    offset = file->AllocStruct(tmplEmitterAttachmentList, 0);
                else if (name.EqualsNoCase(L"EmitterAttachment"))
                    offset = file->AllocStruct(tmplEmitterAttachment, 0);
                else if (name.EqualsNoCase(L"NodeTerrain"))
                    offset = file->AllocStruct(tmplTerrain, 0);
                else if (name.EqualsNoCase(L"NodeGUI"))
                    offset = file->AllocStruct(unk29C, 0);
                else if (name.EqualsNoCase(L"NodeCloth"))
                    offset = file->AllocStruct(tmplCloth, 0);
                else if (name.EqualsNoCase(L"MeshGroup"))
                    offset = file->AllocStruct(tmplMeshGroup, 0);
                else if (name.EqualsNoCase(L"ClothAttachments"))
                    offset = file->AllocStruct(tmplClothAttachmentList, 0);
                else if (name.EqualsNoCase(L"ClothAttachment"))
                    offset = file->AllocStruct(tmplClothAttachment, 0);
                else if (name.EqualsNoCase(L"Translation"))
                    offset = file->AllocStruct(tmplTranslation, 0);
                else if (name.EqualsNoCase(L"Rotation"))
                    offset = file->AllocStruct(tmplRotation, 0);
                else if (name.EqualsNoCase(L"Scale"))
                    offset = file->AllocStruct(tmplScale, 0);
                else if (name.EqualsNoCase(L"Attribute"))
                    offset = file->AllocStruct(tmplAttribute, 0);
                else if (name.EqualsNoCase(L"Export"))
                    offset = file->AllocStruct(tmplExport, 0);
                else if (name.EqualsNoCase(L"BoundingBox"))
                    offset = file->AllocStruct(tmplBoundingBox, 0);
                else if (name.EqualsNoCase(L"Data"))
                    offset = file->AllocStruct(tmplData, 0);
                else if (name.EqualsNoCase(L"NodeUsePoint"))
                    offset = file->AllocStruct(tmplUserProp, 0);
                else if (name.EqualsNoCase(L"NodeSnaptoPoint"))
                    offset = file->AllocStruct(tmplSnap, 0);
                else if (name.EqualsNoCase(L"NodeEmitterTarget"))
                    offset = file->AllocStruct(tmplEmitterTarget, 0);
                else if (name.EqualsNoCase(L"ReflectionMap"))
                    offset = file->AllocStruct(tmplReflection, 0);
                else if (name.EqualsNoCase(L"IrradianceMap"))
                    offset = file->AllocStruct(tmplIrradiance, 0);
                else if (name.EqualsNoCase(L"NodeEmitterGroup"))
                    offset = file->AllocStruct(tmplEmitterGroup, 0);
                else
                {
                    name.EqualsNoCase(L"CollisionObject");
                    continue;
                }
                offsets.push_back(offset);
                Gff4::FlatRef allocatedChild;
                file->GetRefAtOffset(&allocatedChild, offset);
                ReadXMLModelNodes(*it, &allocatedChild);
            }
        }
        if (!offsets.empty())
        {
            unsigned blockOffset = file->AddCountedBlock(offsets.size(), 0);
            ref->SetOffsetField(ref->GetTemplateView().FindFieldById(6999), blockOffset);
            std::pair<Gff4::FlatFile *, unsigned> list = file->GetBlockRef(blockOffset);
            // The count is followed by (type word, byte offset) entries.
            for (unsigned i = 0; i < offsets.size(); ++i)
            {
                const unsigned long &childOffset = offsets[i];
                std::pair<Gff4::FlatFile *, unsigned> entry(list.first,
                                                            list.second + sizeof(unsigned) + i * 2 * sizeof(unsigned));
                Gff4::FlatRef child;
                WriteModelChildEntry(entry, *file->GetRefAtOffset(&child, childOffset));
            }
        }
    }
    ECBase::ECString name = node->GetName();
    if (name.EqualsNoCase(L"ModelHierarchy"))
    {
        ReadXMLModelHierarchy(node, ref, true);
    }
    else if (name.EqualsNoCase(L"NodePointLight") || name.EqualsNoCase(L"NodeLightHierarchy"))
    {
        ReadXMLNodeLight(node, ref, name.EqualsNoCase(L"NodeLightHierarchy"));
    }
    else if (name.EqualsNoCase(L"NodeMesh") || name.EqualsNoCase(L"MeshHierarchy"))
    {
        ReadXMLNodeMesh(node, ref, true);
    }
    else if (name.EqualsNoCase(L"Node") || name.EqualsNoCase(L"BoneHierarchy"))
    {
        ReadXMLNode(node, ref, true);
    }
    else if (name.EqualsNoCase(L"NodeWeapontrail"))
    {
        ReadXMLNodeWeapontrail(node, ref);
    }
    else if (name.EqualsNoCase(L"NodeAmbientLight"))
    {
        ReadXMLNodeAmbientLight(node, ref);
    }
    // Keep calls to the folded readers at their distinct original dispatch sites.
    else if (name.EqualsNoCase(L"NodeLightProbe"))
    {
        ReadXMLNamedNode(node, ref);
        _ReadBarrier();
    }
    else if (name.EqualsNoCase(L"NodeEmitter"))
    {
        ReadXMLNodeEmitter(node, ref);
    }
    else if (name.EqualsNoCase(L"SplatParticle"))
    {
        ReadXMLSplatParticle(node, ref);
    }
    else if (name.EqualsNoCase(L"AgeMap"))
    {
        ReadXMLAgeMap(node, ref);
    }
    else if (name.EqualsNoCase(L"AgeMapElement"))
    {
        ReadXMLAgeMapElement(node, ref);
    }
    else if (name.EqualsNoCase(L"SpawnVolume"))
    {
        ReadXMLSpawnVolume(node, ref);
    }
    else if (name.EqualsNoCase(L"EmitterAttachments"))
    {
        // The recursive walk has already written the attachment list.
    }
    else if (name.EqualsNoCase(L"EmitterAttachment"))
    {
        ReadXMLEmitterAttachment(node, ref);
    }
    else if (name.EqualsNoCase(L"NodeTerrain"))
    {
        ReadXMLNodeTerrain(node, ref);
    }
    else if (name.EqualsNoCase(L"NodeGUI"))
    {
        ReadXMLNodeTerrain(node, ref);
        _WriteBarrier();
    }
    else if (name.EqualsNoCase(L"NodeCloth"))
    {
        ReadXMLNodeCloth(node, ref);
    }
    else if (name.EqualsNoCase(L"MeshGroup"))
    {
        WriteMeshChunk(node, ref);
    }
    else if (name.EqualsNoCase(L"ClothAttachments"))
    {
        // The recursive walk has already written the attachment list.
    }
    else if (name.EqualsNoCase(L"ClothAttachment"))
    {
        ReadXMLClothAttachment(node, ref);
    }
    else if (name.EqualsNoCase(L"VertexMasses"))
    {
        ReadXMLVertexMasses(node, ref);
    }
    else if (name.EqualsNoCase(L"VertexFlags"))
    {
        ReadXMLVertexFlags(node, ref);
    }
    else if (name.EqualsNoCase(L"Translation"))
    {
        ReadXMLTranslation(node, ref);
    }
    else if (name.EqualsNoCase(L"Rotation"))
    {
        ReadXMLRotation(node, ref);
    }
    else if (name.EqualsNoCase(L"Scale"))
    {
        ReadXMLScale(node, ref);
    }
    else if (name.EqualsNoCase(L"Attribute"))
    {
        ReadXMLAttribute(node, ref);
    }
    else if (name.EqualsNoCase(L"Export"))
    {
        ReadXMLExport(node, ref);
    }
    else if (name.EqualsNoCase(L"BoundingBox"))
    {
        ReadXMLBoundingBox(node, ref);
    }
    else if (name.EqualsNoCase(L"Data"))
    {
        ReadXMLData(node, ref);
    }
    else if (name.EqualsNoCase(L"NodeCrustHierarchy"))
    {
        ReadXMLNodeCrustHierarchy(node, ref);
    }
    else if (name.EqualsNoCase(L"NodeUsePoint"))
    {
        ReadXMLNamedNode(node, ref);
        _WriteBarrier();
    }
    else if (name.EqualsNoCase(L"NodeSnaptoPoint"))
    {
        ReadXMLNamedNode(node, ref);
        _ReadWriteBarrier();
    }
    else if (name.EqualsNoCase(L"NodeEmitterTarget"))
    {
        ReadXMLNamedNode(node, ref);
    }
    else if (name.EqualsNoCase(L"ReflectionMap"))
    {
        ReadXMLReflectionMap(node, ref);
    }
    else if (name.EqualsNoCase(L"IrradianceMap"))
    {
        ReadXMLIrradianceMap(node, ref);
    }
    else if (name.EqualsNoCase(L"NodeEmitterGroup"))
    {
        ReadXMLNodeEmitterGroup(node, ref);
    }
    PopNodeType();
}

static __forceinline bool HasChildDescendant(const std::vector<XML_Document_Node *>::const_iterator &child,
                                             const ECBase::ECString &name)
{
    return (*child)->HasDescendant(&name);
}

// FUNCTION: 0x005A7090
unsigned char GraphicsStructures::XMLToGff4Converter::ReadXMLPhysicsNodes(XML_Document_Node *node, Gff4::FlatRef *ref)
{
    PushNodeType(node->GetName());
    if (node->children.size() != 0)
    {
        Gff4::FlatFile *file = ref->file;
        std::vector<unsigned long> offsets;
        const std::vector<XML_Document_Node *> &children = node->children;
        for (std::vector<XML_Document_Node *>::const_iterator it = children.begin(); it != children.end(); ++it)
        {
            ECBase::ECString name = (*it)->GetName();
            if (name.EqualsNoCase(L"NodeMesh") || name.EqualsNoCase(L"MeshHierarchy"))
            {
                if (!HasChildDescendant(it, L"CollisionObject"))
                    continue;
            }
            if (name.EqualsNoCase(L"VertexData") || name.EqualsNoCase(L"IndexData"))
            {
                Gff4::FlatRef emptyChild;
                emptyChild.file = 0;
                ReadXMLPhysicsNodes(*it, &emptyChild);
            }
            else
            {
                unsigned long offset;
                if (name.EqualsNoCase(L"Node") || name.EqualsNoCase(L"BoneHierarchy"))
                    offset = file->AllocStruct(tmplNode, 0);
                else if (name.EqualsNoCase(L"NodeMesh") || name.EqualsNoCase(L"MeshHierarchy"))
                    offset = file->AllocStruct(tmplMesh, 0);
                else if (name.EqualsNoCase(L"CollisionObject"))
                    offset = file->AllocStruct(tmplPhyCollisionObject, 0);
                else if (name.EqualsNoCase(L"Shape"))
                    offset = file->AllocStruct(tmplPhyShape, 0);
                else if (name.EqualsNoCase(L"Joint"))
                    offset = file->AllocStruct(tmplPhyJoint, 0);
                else
                {
                    if (name.EqualsNoCase(L"CollisionObject"))
                        continue;
                    if (name.EqualsNoCase(L"BoundingBox"))
                        continue;
                    if (name.EqualsNoCase(L"Translation"))
                        continue;
                    if (name.EqualsNoCase(L"Rotation"))
                        continue;
                    if (name.EqualsNoCase(L"Scale"))
                        continue;
                    if (name.EqualsNoCase(L"Attribute"))
                        continue;
                    if (name.EqualsNoCase(L"Export"))
                        continue;
                    if (name.EqualsNoCase(L"NodePointLight"))
                        continue;
                    if (name.EqualsNoCase(L"NodeCloth"))
                        continue;
                    if (name.EqualsNoCase(L"NodeCrustHierarchy"))
                        continue;
                    if (name.EqualsNoCase(L"NodeWeapontrail"))
                        continue;
                    if (name.EqualsNoCase(L"NodeEmitter"))
                        continue;
                    if (name.EqualsNoCase(L"NodeEmitterGroup"))
                        continue;
                    continue;
                }
                offsets.push_back(offset);
                Gff4::FlatRef child;
                file->GetRefAtOffset(&child, offset);
                ReadXMLPhysicsNodes(*it, &child);
            }
        }
        if (!offsets.empty())
        {
            unsigned block = file->AddCountedBlock(offsets.size(), 0);
            ref->SetOffsetField(ref->GetTemplateView().FindFieldById(6999), block);
            std::pair<Gff4::FlatFile *, unsigned> list = file->GetBlockRef(block);
            // The count is followed by (type word, byte offset) entries.
            for (unsigned i = 0; i < offsets.size(); ++i)
            {
                const unsigned long &childOffset = offsets[i];
                std::pair<Gff4::FlatFile *, unsigned> entry(list.first,
                                                            list.second + sizeof(unsigned) + i * 2 * sizeof(unsigned));
                Gff4::FlatRef child;
                WriteModelChildEntry(entry, *file->GetRefAtOffset(&child, childOffset));
            }
        }
    }
    ECBase::ECString name = node->GetName();
    if (name.EqualsNoCase(L"ModelHierarchy"))
        ReadXMLModelHierarchy(node, ref, false);
    else if (name.EqualsNoCase(L"NodeMesh") || name.EqualsNoCase(L"MeshHierarchy"))
        ReadXMLNodeMesh(node, ref, false);
    else if (name.EqualsNoCase(L"Node") || name.EqualsNoCase(L"BoneHierarchy"))
        ReadXMLNode(node, ref, false);
    else if (name.EqualsNoCase(L"CollisionObject"))
        ReadXMLCollisionObject(node, ref);
    else if (name.EqualsNoCase(L"Shape"))
        ReadXMLShape(node, ref);
    else if (name.EqualsNoCase(L"Joint"))
        ReadXMLJoint(node, ref);
    else if (name.EqualsNoCase(L"VertexData"))
        ReadXMLVertexData(node, ref);
    else if (name.EqualsNoCase(L"IndexData"))
        ReadXMLIndexData(node, ref);
    PopNodeType();
    return 1;
}
