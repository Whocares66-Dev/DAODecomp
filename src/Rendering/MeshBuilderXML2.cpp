#include "ECBase/ECDynArray.h"
#include "Gff4/Field.h"

template<> void std::vector<Gff4::Field>::_Tidy() throw();
template<> __forceinline ECBase::ECDynArray<Gff4::Field>::~ECDynArray() {}

#include "GraphicsStructures/MeshBuilderXML2.h"
#include "GraphicsStructures/StreamDataXMLBuilder.h"
#include "Gff4/Template.h"
#include <string.h>

template<> std::vector<void*>::vector(size_type count);
template<> void std::vector<void*>::_Tidy() throw();
template<> void std::vector<GraphicsStructures::XMLBuilder*>::_Tidy() throw();

template<> __forceinline ECBase::ECDynArray<GraphicsStructures::XMLBuilder*>::~ECDynArray() {}

extern int g_meshVertexDeclaratorTemplate;
extern int g_meshChunkBoundsTemplate;
extern int g_meshChunkTemplate;

static __forceinline void AddMeshField(Gff4::Template& definition, unsigned int id, unsigned int type)
{
    definition.AddField(id, Gff4::FieldType(type));
}

// FUNCTION: 0x0057FE60
void GraphicsStructures::MeshBuilderXML2::CharacterData(const wchar_t* text, int length)
{
    if (!field2C) {
        if ((field1C.Back())->unk4 == 4) {
            StreamDataXMLBuilder* b = static_cast<StreamDataXMLBuilder*>(field1C.Back());
            int need = b->unk44 + length;
            if (b->unk48 <= (unsigned int)need + 1) {
                unsigned int cap = (unsigned int)need * 2 + 2;
                if (cap < 0x1000) {
                    cap = 0x1000;
                }
                wchar_t* dst = new wchar_t[cap];
                memset(dst, 0, cap * 2);
                b->unk48 = cap;
                if (b->unk40 != 0) {
                    memcpy(dst, b->unk40, b->unk44 * 2);
                    delete[] b->unk40;
                }
                b->unk40 = dst;
            }
            memcpy(b->unk40 + b->unk44, text, length * 2);
            b->unk44 = b->unk44 + length;
            b->unk40[b->unk44] = 0;
        }
    }
}

// FUNCTION: 0x00581200
Multithreading::SynchSafePointer<int> GraphicsStructures::MeshBuilderXML2::TakeResult()
{
    if (!field14)
        return Multithreading::SynchSafePointer<int>(0);
    Multithreading::SynchSafePointer<int> local(field8);
    field14 = false;
    field8 = (int*)0;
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

// FUNCTION: 0x005831F0
GraphicsStructures::MeshBuilderXML2::MeshBuilderXML2(XMLParser2::IXMLParser* parser, void* device)
    : XMLParser2::XMLBuilderBase(parser), field8(0), device(device), field14(false),
      field1C(0), field2C(false), field30(0), field34(0), field38(0), field3C(0), field40(0),
      mesh(0x4853454d, 0x312e3056), field_F0(0)
{
    DefineMeshTemplates();
}
