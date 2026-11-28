#include "ECBase/ECDynArray.h"
#include "Gff4/Field.h"

template <> void std::vector<Gff4::Field>::_Tidy() throw();
template <> __forceinline ECBase::ECDynArray<Gff4::Field>::~ECDynArray()
{
}

#include "GraphicsStructures/MeshBuilderXML2.h"
#include "GraphicsStructures/MeshChunkXMLBuilder.h"
#include "GraphicsStructures/MeshXMLBuilder.h"
#include "GraphicsStructures/StreamDataXMLBuilder.h"
#include "GraphicsStructures/MeshChunk.h"
#include "GraphicsStructures/Mesh.h"
#include "Gff4/Template.h"
#include <string.h>
#include <wchar.h>

extern int g_meshChunkTemplate;

template <> std::vector<void *>::vector(size_type count);
template <> std::vector<void *>::iterator std::vector<void *>::begin();
template <> void std::vector<void *>::_Tidy() throw();
template <> void std::vector<GraphicsStructures::XMLBuilder *>::_Tidy() throw();

template <> __forceinline ECBase::ECDynArray<GraphicsStructures::XMLBuilder *>::~ECDynArray()
{
}
template <> void *ECBase::ECDynArray<GraphicsStructures::XMLBuilder *>::At(unsigned int index);

extern int g_meshVertexDeclaratorTemplate;
extern int g_meshChunkBoundsTemplate;
extern int g_meshChunkTemplate;

static __forceinline void AddMeshField(Gff4::Template &definition, unsigned int id, unsigned int type)
{
    definition.AddField(id, Gff4::FieldType(type));
}

// FUNCTION: 0x0057FE60
void GraphicsStructures::MeshBuilderXML2::CharacterData(const wchar_t *text, int length)
{
    if (!field2C)
    {
        if ((field1C.Back())->unk4 == 4)
        {
            StreamDataXMLBuilder *b = static_cast<StreamDataXMLBuilder *>(field1C.Back());
            int need = b->textLength + length;
            if (b->textCapacity <= (unsigned int)need + 1)
            {
                unsigned int cap = (unsigned int)need * 2 + 2;
                if (cap < 0x1000)
                {
                    cap = 0x1000;
                }
                wchar_t *dst = new wchar_t[cap];
                memset(dst, 0, cap * 2);
                b->textCapacity = cap;
                if (b->text != 0)
                {
                    memcpy(dst, b->text, b->textLength * 2);
                    delete[] b->text;
                }
                b->text = dst;
            }
            memcpy(b->text + b->textLength, text, length * 2);
            b->textLength = b->textLength + length;
            b->text[b->textLength] = 0;
        }
    }
}

// FUNCTION: 0x00580D60
void GraphicsStructures::MeshBuilderXML2::EndElement(unsigned short *name)
{
    if (_wcsicmp(reinterpret_cast<const wchar_t *>(name), L"Meta") == 0)
    {
        field2C = false;
        return;
    }
    XMLBuilder *current = field1C.Back();
    int type = current->unk4;
    if (type == 1)
    {
        MeshXMLBuilder *builder = static_cast<MeshXMLBuilder *>(field1C.Back());
        builder->Finish();
        reinterpret_cast<Multithreading::SynchSafePointer<GraphicsStructures::Mesh> &>(field8) = builder->TakeModel();
        unsigned int count = field_F0.size();
        // The executable's out-of-line begin returns a raw pointer.
        typedef std::vector<void *> ChunkOffsets;
        typedef void **(ChunkOffsets::*RawBegin)();
        unsigned int offset = mesh.AddDwordArray(
            g_meshChunkTemplate, count,
            (field_F0.*reinterpret_cast<RawBegin>(
                           static_cast<ChunkOffsets::iterator (ChunkOffsets::*)()>(&ChunkOffsets::begin)))());
        Gff4::FlatRef rootBuffer;
        Gff4::FlatRef *root = mesh.GetRootRef(&rootBuffer);
        int viewBuffer[4];
        root->SetOffsetField(root->GetTemplateView(viewBuffer)->FindFieldById(0x1f55), offset);
        field14 = true;
        delete builder;
    }
    else if ((current = field1C.Back())->unk4 == 2)
    {
        MeshChunkXMLBuilder *builder = static_cast<MeshChunkXMLBuilder *>(field1C.Back());
        builder->Finish();
        field34 = builder->s3.a;
        field38 = builder->s3.b;
        field3C = builder->s3.c;
        if (!builder->buildFailed)
            static_cast<MeshXMLBuilder *>(*static_cast<XMLBuilder **>(field1C.At(0)))->AddChunk(builder);
        else
            delete builder;
    }
    else if ((current = field1C.Back())->unk4 == 4)
    {
        StreamDataXMLBuilder *builder = static_cast<StreamDataXMLBuilder *>(field1C.Back());
        builder->unk4C = reinterpret_cast<int>(device);
        if (builder->HasSemantic() == true)
            field40 = field40 > builder->GetElementCount() ? field40 : builder->GetElementCount();
        if (builder->IsSignaled() == true)
            builder->SetDword_0x5C(field40);
        builder->Finish();
        if (builder->isEmpty == 0)
        {
            XMLBuilder **parent = static_cast<XMLBuilder **>(field1C.At(field1C.size() - 2));
            static_cast<MeshChunkXMLBuilder *>(*parent)->AddStream(reinterpret_cast<ChunkElement *>(builder));
        }
        else
        {
            delete builder;
        }
    }
    field1C.pop_back();
}

// FUNCTION: 0x00581200
Multithreading::SynchSafePointer<int> GraphicsStructures::MeshBuilderXML2::TakeResult()
{
    if (!field14)
        return Multithreading::SynchSafePointer<int>(0);
    Multithreading::SynchSafePointer<int> local(field8);
    field14 = false;
    field8 = (int *)0;
    return local;
}

// FUNCTION: 0x00581550
GraphicsStructures::MeshBuilderXML2::~MeshBuilderXML2()
{
    field1C.DeleteAll(false);
}

// FUNCTION: 0x00582CD0
void GraphicsStructures::MeshBuilderXML2::DefineMeshTemplates()
{
    static int s_additionalStreamTemplate;

    Gff4::Template decl(0x6c636564);
    AddMeshField(decl, 0x1f5a, 5);
    AddMeshField(decl, 0x1f5b, 5);
    AddMeshField(decl, 0x1f5c, 4);
    AddMeshField(decl, 0x1f5d, 4);
    AddMeshField(decl, 0x1f5e, 4);
    AddMeshField(decl, 0x1f5f, 4);
    g_meshVertexDeclaratorTemplate = mesh.AddAlignedTemplate(&decl);

    Gff4::Template bnds(0x73646e62);
    AddMeshField(bnds, 0x1f51, 0xc);
    AddMeshField(bnds, 0x1f52, 0xc);
    AddMeshField(bnds, 0x1f53, 0xc);
    g_meshChunkBoundsTemplate = mesh.AddAlignedTemplate(&bnds);

    Gff4::Template strm(0x6d727473);
    AddMeshField(strm, 0x1f58, 0x80000000);
    AddMeshField(strm, 0x1f4c, 4);
    AddMeshField(strm, 0x1f4d, 4);
    AddMeshField(strm, 0x1f4e, 4);
    AddMeshField(strm, 0x1f4f, 0);
    AddMeshField(strm, 0x1f50, 0);
    s_additionalStreamTemplate = mesh.AddAlignedTemplate(&strm);

    Gff4::Template chnk(0x6b6e6863);
    AddMeshField(chnk, 2, 0xe);
    AddMeshField(chnk, 8000, 4);
    AddMeshField(chnk, 0x1f41, 4);
    AddMeshField(chnk, 0x1f42, 4);
    AddMeshField(chnk, 0x1f43, 4);
    AddMeshField(chnk, 0x1f44, 4);
    AddMeshField(chnk, 0x1f45, 4);
    AddMeshField(chnk, 0x1f46, 4);
    AddMeshField(chnk, 0x1f47, 4);
    AddMeshField(chnk, 0x1f48, 4);
    AddMeshField(chnk, 0x1f49, 4);
    AddMeshField(chnk, 0x1f54, g_meshChunkBoundsTemplate | 0x40000000);
    AddMeshField(chnk, 0x1f4b, s_additionalStreamTemplate | 0xc0000000);
    AddMeshField(chnk, 0x1f59, g_meshVertexDeclaratorTemplate | 0xc0000000);
    AddMeshField(chnk, 0x1f62, 4);
    g_meshChunkTemplate = mesh.AddAlignedTemplate(&chnk);

    Gff4::Template root(0x6873656d);
    AddMeshField(root, 2, 0xe);
    AddMeshField(root, 0x1f60, 4);
    AddMeshField(root, 0x1f55, g_meshChunkTemplate | 0xe0000000);
    AddMeshField(root, 0x1f56, 0x80000000);
    AddMeshField(root, 0x1f61, 0);
    AddMeshField(root, 0x1f57, 0x80000000);
    mesh.SetRootTemplate(&root);
}

// FUNCTION: 0x005812B0
void GraphicsStructures::MeshBuilderXML2::StartElement(unsigned short *element, unsigned short **attributeList)
{
    const wchar_t *name = reinterpret_cast<const wchar_t *>(element);
    const wchar_t **attributes = (const wchar_t **)attributeList;
    Gff4::FlatRef ref;
    if (_wcsicmp(name, L"Meta") == 0)
    {
        field2C = true;
    }
    else if (_wcsicmp(name, L"MODELMESHDATA") == 0)
    {
        field1C.push_back(new MeshXMLBuilder(
            Multithreading::SynchSafePointer<Mesh>(new Mesh(reinterpret_cast<int>(device))), *mesh.GetRootRef(&ref)));
        field1C.Back()->ReadAttributes(attributes);
    }
    else if (_wcsicmp(name, L"MESHGROUP") == 0)
    {
        void *offset = reinterpret_cast<void *>(mesh.AllocStruct(g_meshChunkTemplate, 0));
        field_F0.push_back(offset);
        field1C.push_back(new MeshChunkXMLBuilder(new MeshChunk,
                                                  *mesh.GetRefAtOffset(&ref, reinterpret_cast<unsigned int>(offset)),
                                                  field30, field34, field38, field3C));
        ++field30;
        field1C.Back()->ReadAttributes(attributes);
    }
    else if (_wcsicmp(name, L"DATA") == 0)
    {
        field1C.push_back(new StreamDataXMLBuilder);
        field1C.Back()->ReadAttributes(attributes);
    }
}

// FUNCTION: 0x005831F0
GraphicsStructures::MeshBuilderXML2::MeshBuilderXML2(XMLParser2::IXMLParser *parser, void *device)
    : XMLParser2::XMLBuilderBase(parser), field8(0), device(device), field14(false), field1C(0), field2C(false),
      field30(0), field34(0), field38(0), field3C(0), field40(0), mesh(0x4853454d, 0x312e3056), field_F0(0)
{
    DefineMeshTemplates();
}
