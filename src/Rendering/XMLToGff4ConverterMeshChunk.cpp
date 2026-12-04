#include "GraphicsStructures/XMLToGff4Converter.h"
#include "GraphicsStructures/MeshChunkXMLBuilder.h"
#include "GraphicsStructures/StreamDataXMLBuilder.h"
#include "GraphicsStructures/MeshChunk.h"
#include "GraphicsStructures/StreamData.h"
#include "Gff4/Field.h"
#include "Gff4/TypeWord.h"
#include "Gff4/TemplateView.h"
#include "Gff4/FlatListRef.h"
#include "ECBase/ECDynArrayOps.h"

// Inline in the original: the unwind map calls the out-of-line copies, the
// normal path destroys the locals with no call.
namespace GraphicsStructures
{
static __forceinline Gff4::FlatRef NullRef()
{
    Gff4::FlatRef ref;
    ref.file = 0;
    return ref;
}

static __forceinline void StoreDword(Gff4::FlatRef &ref, unsigned int id, const unsigned int &value)
{
    ref.SetDwordField(ref.GetTemplateView().FindFieldById(id), &value);
}

static __forceinline void StoreDwordValue(Gff4::FlatRef &ref, unsigned int id, unsigned int value)
{
    ref.SetDwordField(ref.GetTemplateView().FindFieldById(id), &value);
}

static __forceinline void StoreVector(Gff4::FlatRef &ref, unsigned int id, const Math::Vector4f &v, float w)
{
    Math::Vector4f value(v.x, v.y, v.z, w);
    ref.SetVector4Field((Gff4::FieldRef *)ref.GetTemplateView().FindFieldById(id), &value.x);
}

// FUNCTION: 0x005A4070
void XMLToGff4Converter::WriteMeshChunk(XML_Document_Node *xmlNode, Gff4::FlatRef *out)
{
    MeshChunkXMLBuilder *builder = new MeshChunkXMLBuilder(new MeshChunk, NullRef(), 0, 0, 0, 0);
    if (!builder)
        return;
    for (StreamData **it = v0a8.Begin(); it != v0a8.End(); ++it)
    {
        StreamDataXMLBuilder *stream = new StreamDataXMLBuilder;
        stream->keepFormat = 1;
        if ((*it)->kind == 1)
        {
            stream->SetIsIndexData();
            stream->SetIndexType((*it)->indexType);
            stream->SetIndexCount((*it)->count);
            stream->SetPrimitiveType((*it)->primitiveType);
        }
        else if ((*it)->kind == 2)
        {
            stream->SetHasSemantic();
            stream->SetUsage((*it)->semantic);
            stream->SetDataType((*it)->elementType);
            stream->SetElementCount((*it)->count);
            if ((*it)->instance)
                stream->SetInstanced();
            if ((*it)->looping)
                stream->SetLooping();
            stream->SetFrequency((*it)->frequency);
        }
        stream->XMLNodeBuilder_data.buffer = (unsigned short *)(*it)->name50.c_str();
        stream->XMLNodeBuilder_data.length = (*it)->name50.size();
        stream->Finish();
        stream->XMLNodeBuilder_data.buffer = 0;
        stream->XMLNodeBuilder_data.length = 0;
        if (stream->isEmpty)
            delete stream;
        else
            builder->AddStream(stream);
    }
    builder->Finish();
    meshChunk = builder->TakeMeshChunk();
    if (!meshChunk->name.empty())
        out->SetStringField(2, &meshChunk->name);
    StoreDword(*out, 0x1f40, meshChunk->vertexSize);
    StoreDwordValue(*out, 0x1f41, meshChunk->vertexCount);
    StoreDwordValue(*out, 0x1f42, meshChunk->indexCount);
    StoreDwordValue(*out, 0x1f43, meshChunk->primitiveType);
    StoreDwordValue(*out, 0x1f44, meshChunk->indexFormat);

    Gff4::FlatFile *file = out->file;
    unsigned int vertices = file->AppendByteArray(meshChunk->GetVertexDataSize(), meshChunk->indexData);
    file = out->file;
    unsigned int indices = file->AppendByteArray(meshChunk->GetIndexDataSize(), meshChunk->vertexData);
    out->SetOffsetField(out->GetTemplateView().FindFieldById(0x1f56), vertices);
    out->SetOffsetField(out->GetTemplateView().FindFieldById(0x1f57), indices);

    Gff4::Field *field = out->GetTemplateView().FindFieldById(0x1f54);
    Gff4::FlatRef bounds;
    if (field)
    {
        unsigned int offset = field->offset;
        Gff4::TypeWord type = field->typeWord;
        bounds.Set(out->file, static_cast<unsigned short>(type), out->dataOffset + offset);
    }
    else
        bounds.Set(out->file, 0, 0);
    Math::Sphere sphere;
    Math::AABB box;
    meshChunk->GetBounds(&sphere, &box);
    StoreVector(bounds, 0x1f51, box.min, 1.0f);
    StoreVector(bounds, 0x1f52, box.max, 1.0f);
    StoreVector(bounds, 0x1f53, sphere.center, sphere.radius);

    VertexElement *elements = meshChunk->vertexElements;
    unsigned int count = CountVertexElements(elements);
    Gff4::FlatFile *vertexFile = out->file;
    unsigned int offset = vertexFile->AllocStructArray(tmplVertexDecl, count, 0);
    out->SetOffsetField(out->GetTemplateView().FindFieldById(0x1f59), offset);
    Gff4::FlatListRef list;
    out->file->GetOffsetFirstRefAt(static_cast<void *>(&list), offset);
    for (unsigned int i = 0; i < count; ++i)
    {
        Gff4::TemplateView view;
        Gff4::FlatRef ref;
        list.GetElement(ref, i, view);
        WriteVertexDeclaratorElement(&elements[i], &ref);
    }
    v0a8.DeleteAll(false);
    delete builder;
}
} // namespace GraphicsStructures

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).
