#include "GraphicsStructures/ModelHierarchyReader.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include "Gff4/StructReader.h"
#include "Gff4/TemplateView.h"
#include "Gff4/GenericRef.h"
#include "Gff4/ListPtr.h"
#include "ECBase/ECString.h"
#include <intrin.h>

#pragma intrinsic(_ReadBarrier)
template <> void std::vector<unsigned int>::push_back(const unsigned int &val);
template <>
void std::vector<GraphicsStructures::EmitterPhysicsBindRule>::push_back(
    const GraphicsStructures::EmitterPhysicsBindRule &val);

static __forceinline unsigned int ReadEntryDword(Gff4::StructReader *reader, unsigned int id,
                                                 const unsigned int &fallback)
{
    Gff4::TemplateView view;
    void *field = reader->GetTemplateView(&view)->FindFieldById(id);
    return reader->ReadDword(field, const_cast<unsigned int *>(&fallback));
}
static __forceinline unsigned char ReadEntryByte(Gff4::StructReader *reader, unsigned int id,
                                                 const unsigned char &fallback)
{
    Gff4::TemplateView view;
    void *field = reader->GetTemplateView(&view)->FindFieldById(id);
    return reader->ReadByte(field, const_cast<unsigned char *>(&fallback));
}

// FUNCTION: 0x0058E8F0
bool GraphicsStructures::ModelHierarchyReader::ReadEmitterAttachments(Gff4::StructReader *reader,
                                                                      ObjectNodeEmitterBlueprint *node)
{
    ECBase::ECDynArray<unsigned int> *v;
    {
        unsigned int tag = 0x1b;
        (v = &fieldIds)->push_back(tag);
    }
    Gff4::ListPtr list;
    reader->GetListPtrById(&list, 0x1b57);

    const unsigned int *data = list.list;
    unsigned int count = data ? *data : 0;
    for (unsigned int i = 0; i < count; ++i)
    {
        const unsigned int *p = data + 2 + i * 2;
        unsigned int type = p[-1];
        unsigned int offset = p[0];
        _ReadBarrier();
        Gff4::GenericRef ref;
        ref.block = list.block;
        ref.unkC = static_cast<unsigned short>(type);
        ref.imageSize = list.imageSize;
        ref.a = offset;
        Gff4::StructReader entry;
        ref.GetStructReader(reinterpret_cast<unsigned int *>(&entry));
        Gff4::TemplateView label;
        if (entry.GetTemplateView(&label)->GetLabel() == 'tame')
        {
            EmitterPhysicsBindRule attachment;
            attachment.type = ReadEntryDword(&entry, 0x1866, 0);
            attachment.name = entry.ReadWStringById(0x1867, ECBase::ECString());
            attachment.spawnOnSurface = ReadEntryByte(&entry, 0x18c6, 0) != 0;
            attachment.useNormalForVelocity = ReadEntryByte(&entry, 0x18c7, 0) != 0;
            node->physicsBindRules.push_back(attachment);
        }
    }
    if (v->InlineSize() != 0)
        v->RawLastRef() = v->RawLast() - 1;
    return true;
}
