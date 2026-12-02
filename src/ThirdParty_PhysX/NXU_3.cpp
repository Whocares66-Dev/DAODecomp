#include <string.h>
#include <stdlib.h>
#include <intrin.h>

namespace NXU
{
char *EnumToString(int value);
}

namespace NXU
{
bool StringToEnum(char *name, int *value);
}

namespace NXU
{
class NxConvexMeshDesc;
class CustomCopy
{
  public:
    void customCopyTo(void *, void *);
};
class NxConvexMeshDesc
{
  public:
    int pad0[6];
    int unk18;
    int pad1[3];
    int unk28;
    void copyTo(NxConvexMeshDesc *destination, CustomCopy *customCopy);
};
} // namespace NXU

namespace NXU
{
const char *fstring(float, int);
class SchemaBlock
{
  public:
    char pad0[0x28];
    int unk28;
    void add(int, const char *, ...);
    void store(float value, const char *name, bool attribute);
};
} // namespace NXU

class NXU3ECMemory
{
  public:
    static void __cdecl Free(void *p);
};

extern void *DAT_00C3DFF4;
extern int DAT_00C3DFF8;
extern int DAT_00C3DFFC;

namespace NXU
{
void releaseGlobalStrings(void);
}

namespace NXU
{
extern int DAT_00AE5538;
class C_Array
{
  public:
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
};

class C_FloatArray : public C_Array
{
  public:
    int unk18;
    int unk1C;
    int unk20;
    void setText(int unused, const char *text);
};

int Asc2Bin(const char *, int, const int *, int);
} // namespace NXU

namespace NXU
{
class NxSimpleTriangleMesh
{
  public:
    void *unk00;
    void *unk04;
    void *unk08;
    void *unk0C;
    void *unk10;
    void *unk14;
    void *unk18;
    ~NxSimpleTriangleMesh();
};
} // namespace NXU

namespace NXU
{
struct Node
{
    int pad[5];
    int unk14;
    Node *child;
    int unk1c;
    char *name;
    int unk24;
    Node *next;
};
struct Entry
{
    Node *node;
    int element;
};
class ColladaImport
{
  public:
    int pad0[4];
    int depth;
    Entry entries[64];
    int current;
    void ProcessNode(int, char *, int, Node *);
    int getELEMENT(char *);
    bool isBlock(int);
    void closeNode(Node *);
    void traverse(Node *, int);
};

// From src/ThirdParty_PhysX/0x0089D350_NXU_EnumToString.cpp
// FUNCTION: 0x0089D350 NXU::EnumToString
char *EnumToString(int value)
{
    char *result = 0;
    switch (value)
    {
    case 0:
        return "NX_PRUNING_NONE";
    case 1:
        return "NX_PRUNING_OCTREE";
    case 2:
        return "NX_PRUNING_QUADTREE";
    case 3:
        return "NX_PRUNING_DYNAMIC_AABB_TREE";
    case 4:
        result = "NX_PRUNING_STATIC_AABB_TREE";
        break;
    }
    return result;
}

// From src/ThirdParty_PhysX/0x0089D3A0_NXU_StringToEnum.cpp
// FUNCTION: 0x0089D3A0
bool StringToEnum(char *name, int *value)
{
    bool result = false;
    if (name)
    {
        if (!_stricmp(name, "NX_PRUNING_NONE"))
        {
            *value = 0;
            result = true;
        }
        else if (!_stricmp(name, "NX_PRUNING_OCTREE"))
        {
            *value = 1;
            result = true;
        }
        else if (!_stricmp(name, "NX_PRUNING_QUADTREE"))
        {
            *value = 2;
            result = true;
        }
        else if (!_stricmp(name, "NX_PRUNING_DYNAMIC_AABB_TREE"))
        {
            *value = 3;
            result = true;
        }
        else if (!_stricmp(name, "NX_PRUNING_STATIC_AABB_TREE"))
        {
            *value = 4;
            result = true;
        }
    }
    return result;
}

// From src/ThirdParty_PhysX/0x0089FAE0_NXU_NxConvexMeshDesc_copyTo.cpp
// FUNCTION: 0x0089FAE0
void NXU::NxConvexMeshDesc::copyTo(NxConvexMeshDesc *destination, CustomCopy *customCopy)
{
    destination->unk18 = unk28;
    customCopy->customCopyTo(destination, this);
}

// From src/ThirdParty_PhysX/0x008BA2C0_NXU_SchemaBlock_store.cpp
// FUNCTION: 0x008BA2C0
void NXU::SchemaBlock::store(float value, const char *name, bool attribute)
{
    if (attribute)
    {
        add(1, " %s=\"%s\"", name, fstring(value, 0));
    }
    else
    {
        int count = unk28 + 1;
        for (int i = 0; i < count; ++i)
            add(0, "  ");
        add(0, "<%s>%s</%s>\r\n", name, fstring(value, 0), name);
    }
}

// From src/ThirdParty_PhysX/0x008BEAA0_NXU_releaseGlobalStrings.cpp
// FUNCTION: 0x008BEAA0
void releaseGlobalStrings(void)
{
    void *p = DAT_00C3DFF4;
    while (p != 0)
    {
        void *next = *(void **)p;
        NXU3ECMemory::Free(p);
        p = next;
    }
    DAT_00C3DFF4 = 0;
    DAT_00C3DFF8 = 0;
    DAT_00C3DFFC = 0;
}

// From src/ThirdParty_PhysX/0x008CC730_NXU_C_FloatArray_setText.cpp
// FUNCTION: 0x008CC730
void NXU::C_FloatArray::setText(int unused, const char *text)
{
    int count = this->unk14;
    if (count != 0 && this->unk20 == 0)
        this->unk20 = Asc2Bin(text, count, &DAT_00AE5538, 0);
}

// From
// src/ThirdParty_PhysX/0x008CF2A0_NXU_NxSimpleTriangleMesh_NxSimpleTriangleMesh.cpp
// FUNCTION: 0x008CF2A0
NXU::NxSimpleTriangleMesh::~NxSimpleTriangleMesh()
{
    if (unk10)
        free(unk10);
    unk10 = 0;
    unk14 = 0;
    unk18 = 0;
    _ReadWriteBarrier();
    if (unk00)
        free(unk00);
    unk00 = 0;
    unk04 = 0;
    unk08 = 0;
}

// From src/ThirdParty_PhysX/0x008D4760_NXU_ColladaImport_traverse.cpp
// FUNCTION: 0x008D4760
void ColladaImport::traverse(Node *node, int level)
{
    ProcessNode(node->unk14, node->name + 8, level, node);
    for (Node *p = node->child; p; p = p->next)
    {
        if (!p->child)
            ProcessNode(p->unk14, p->name + 8, level, p);
        else
        {
            int element = getELEMENT(p->name + 8);
            if (isBlock(element))
            {
                if (depth < 64)
                {
                    entries[depth].node = p;
                    entries[depth].element = element;
                    ++depth;
                }
                current = element;
            }
            traverse(p, level + 1);
            closeNode(p);
            if (isBlock(getELEMENT(p->name + 8)) && depth)
            {
                --depth;
                if (depth)
                {
                    entries[depth].element = 0x6f;
                    entries[depth].node = 0;
                    current = entries[depth - 1].element;
                }
                else
                    current = 0x6f;
            }
        }
    }
}
} // namespace NXU
