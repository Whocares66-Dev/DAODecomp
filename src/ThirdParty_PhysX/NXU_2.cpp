#include <string.h>
#include <intrin.h>
#include <stdio.h>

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
char *StringToEnum(int value);
}

namespace NXU
{
struct CustomCopy
{
    void customCopyFrom(void *a, void *b);
};
struct NxConvexMeshDesc
{
    int pad[10];
    void copyFrom(NxConvexMeshDesc *src, CustomCopy *copy);
};
} // namespace NXU

namespace NXU
{
class NxActorGroupPair
{
  public:
    unsigned short unk0;
    unsigned short unk2;
    int unk4;
    int unk8;
    NxActorGroupPair();
};
} // namespace NXU

namespace NXU
{
class CustomCopy;
class NxJointLimitSoftDesc
{
  public:
    int data[5];
    __declspec(noinline) void copyTo(void *destination, CustomCopy *customCopy);
};
class NxJointLimitSoftPairDesc
{
  public:
    NxJointLimitSoftDesc low, high;
    void copyTo(void *destination, CustomCopy *customCopy);
};
__declspec(noinline) void NxJointLimitSoftDesc::copyTo(void *destination, CustomCopy *customCopy)
{
    *(int *)destination = 1;
}
} // namespace NXU

namespace NXU
{
class Vec3Like
{
  public:
    __declspec(noinline) void copyTo(void *destination, int customCopy);
};
class NxJointLimitPairDesc
{
  public:
    Vec3Like low;
    int pad[3];
    Vec3Like high;
    void copyTo(void *destination, int customCopy);
};
__declspec(noinline) void Vec3Like::copyTo(void *destination, int customCopy)
{
    *(int *)destination = 1;
}
} // namespace NXU

namespace NXU
{
class NxForceFieldGroupReference
{
  public:
    int unk0;
    int unk4;
    NxForceFieldGroupReference();
};
} // namespace NXU

namespace NXU
{
class NxSoftBodyAttachDesc
{
  public:
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    NxSoftBodyAttachDesc();
};
} // namespace NXU

namespace NXU
{
class NxuPhysicsCollection
{
  public:
    ~NxuPhysicsCollection();
};
void __cdecl releaseCollection(NxuPhysicsCollection *collection);
} // namespace NXU

namespace ECMemory
{
}

namespace NXU
{
bool __fastcall isUpper(char value);
}

namespace NXU
{
class SchemaBlock
{
  public:
    char pad0[0x28];
    int unk28;
    void add(int, const char *, ...);
    void store(unsigned short value, const char *name, bool attribute);
};
} // namespace NXU

#pragma intrinsic(_ReadWriteBarrier)
namespace NXU
{
void *getGlobalString(void *key);
int findInstance(void *key);
void setInstance(void *key, void *value);
} // namespace NXU
extern void *DAT_00C3E000;
extern int DAT_00C3E004;
extern int DAT_00C3E008;

namespace NXU
{
class StringCollection
{
  public:
    const char *getGlobalStr(const char *, bool *);
};
class SaveCollada
{
  public:
    static const char *__stdcall getName(const char *, int, int);
};
} // namespace NXU
extern NXU::StringCollection DAT_00C3EC1C;

namespace NXU
{
class NXU_FILE
{
  public:
    int write(void *buffer, unsigned int size, unsigned int count);
};
unsigned int nxu_fwrite(void *buffer, unsigned int size, unsigned int count, NXU_FILE *file);
} // namespace NXU

namespace NXU
{
extern int DAT_00B34D8C;
class C_IntArray
{
  public:
    char pad0[0x14];
    int unk14;
    char pad18[8];
    int unk20;
    void setText(int size, const char *text);
};
int Asc2Bin(const char *text, int size, const int &table, int flags);

// From src/ThirdParty_PhysX/0x0089D2A0_NXU_EnumToString.cpp
// FUNCTION: 0x0089D2A0 NXU::EnumToString
char *EnumToString(int value)
{
    char *result = 0;
    switch (value)
    {
    case 0:
        result = "NX_SCT_RIGIDBODY";
        break;
    case 1:
        return "NX_SCT_FLUID";
    case 2:
        return "NX_SCT_CLOTH";
    }
    return result;
}

// From src/ThirdParty_PhysX/0x0089D2D0_NXU_StringToEnum.cpp
// FUNCTION: 0x0089D2D0
bool StringToEnum(char *name, int *value)
{
    bool result = false;
    if (name)
    {
        if (_stricmp(name, "NX_SCT_RIGIDBODY") == 0)
        {
            *value = 0;
            result = true;
        }
        else if (_stricmp(name, "NX_SCT_FLUID") == 0)
        {
            *value = 1;
            result = true;
        }
        else if (_stricmp(name, "NX_SCT_CLOTH") == 0)
        {
            *value = 2;
            result = true;
        }
    }
    return result;
}

// From src/ThirdParty_PhysX/0x0089D6D0_NXU_StringToEnum.cpp
// FUNCTION: 0x0089D6D0
char *StringToEnum(int value)
{
    char *result = 0;
    switch (value)
    {
    case 1:
        return "NX_CLOTH_MESH_DUMMY0";
    case 2:
        return "NX_CLOTH_MESH_DUMMY1";
    case 4:
        return "NX_CLOTH_MESH_DUMMY2";
    case 8:
        return "NX_CLOTH_MESH_DUMMY3";
    case 16:
        return "NX_CLOTH_MESH_DUMMY4";
    case 32:
        return "NX_CLOTH_MESH_DUMMY5";
    case 64:
        return "NX_CLOTH_MESH_DUMMY6";
    case 128:
        return "NX_CLOTH_MESH_DUMMY7";
    case 256:
        return "NX_CLOTH_MESH_TEARABLE";
    case 512:
        result = "NX_CLOTH_MESH_WELD_VERTICES";
        break;
    }
    return result;
}

// From src/ThirdParty_PhysX/0x0089FAC0_NXU_NxConvexMeshDesc_copyFrom.cpp
// FUNCTION: 0x0089FAC0 NXU::NxConvexMeshDesc::copyFrom
void NXU::NxConvexMeshDesc::copyFrom(NxConvexMeshDesc *src, CustomCopy *copy)
{
    *(int *)((char *)this + 0x28) = *(int *)((char *)src + 0x18);
    copy->customCopyFrom(this, src);
}

// From
// src/ThirdParty_PhysX/0x008A0680_NXU_NxActorGroupPair_NxActorGroupPair.cpp
// FUNCTION: 0x008A0680
NXU::NxActorGroupPair::NxActorGroupPair()
{
    unk0 = 0;
    unk2 = 0;
    unk8 = 0;
}

// From src/ThirdParty_PhysX/0x008A2480_NXU_NxJointLimitSoftPairDesc_copyTo.cpp
// FUNCTION: 0x008A2480
void NXU::NxJointLimitSoftPairDesc::copyTo(void *destination, CustomCopy *customCopy)
{
    low.copyTo(destination, customCopy);
    high.copyTo((char *)destination + 0x10, customCopy);
}

// From src/ThirdParty_PhysX/0x008A2AC0_NXU_NxJointLimitPairDesc_copyTo.cpp
// FUNCTION: 0x008A2AC0
void NXU::NxJointLimitPairDesc::copyTo(void *destination, int customCopy)
{
    low.copyTo(destination, customCopy);
    high.copyTo((char *)destination + 0xc, customCopy);
}

// From
// src/ThirdParty_PhysX/0x008A3F90_NXU_NxForceFieldGroupReference_NxForceFieldGroupReference.cpp
// FUNCTION: 0x008A3F90
NXU::NxForceFieldGroupReference::NxForceFieldGroupReference() : unk4(0)
{
}

// From
// src/ThirdParty_PhysX/0x008A4390_NXU_NxSoftBodyAttachDesc_NxSoftBodyAttachDesc.cpp
// FUNCTION: 0x008A4390
NXU::NxSoftBodyAttachDesc::NxSoftBodyAttachDesc()
{
    unk0 = 0;
    unk4 = 0;
    unkC = 0;
}

// From src/ThirdParty_PhysX/0x008B59C0_NXU_releaseCollection.cpp
// FUNCTION: 0x008B59C0 NXU::releaseCollection
void __cdecl releaseCollection(NXU::NxuPhysicsCollection *collection)
{
    if (collection != 0)
    {
        collection->~NxuPhysicsCollection();
        ::operator delete(collection);
    }
}

// From src/ThirdParty_PhysX/0x008B6E70_NXU_isUpper.cpp
// FUNCTION: 0x008B6E70
bool __fastcall isUpper(char value)
{
    bool result = false;
    unsigned char offset = (unsigned char)(value - 'A');
    if (offset <= 25)
        result = true;
    return result;
}

// From src/ThirdParty_PhysX/0x008BA250_NXU_SchemaBlock_store.cpp
// FUNCTION: 0x008BA250
void NXU::SchemaBlock::store(unsigned short value, const char *name, bool attribute)
{
    if (attribute)
    {
        add(1, " %s=\"%u\"", name, value);
    }
    else
    {
        int count = unk28 + 1;
        for (int i = 0; i < count; ++i)
        {
            add(0, "  ");
        }
        add(0, "<%s>%u</%s>\r\n", name, value, name);
    }
}

// From src/ThirdParty_PhysX/0x008BEB50_NXU_setInstance.cpp
// FUNCTION: 0x008BEB50 NXU::setInstance
void setInstance(void *key, void *value)
{
    if (findInstance(key) == 0)
    {
        void *globalString = getGlobalString(key);
        ++DAT_00C3E004;
        DAT_00C3E008 += 0xc;
        int *node = (int *)::operator new(0xc);
        void *head = DAT_00C3E000;
        void *v = *(void *volatile *)&value;
        _ReadWriteBarrier();
        node[0] = (int)head;
        DAT_00C3E000 = node;
        node[1] = (int)globalString;
        node[2] = (int)v;
    }
}

// From src/ThirdParty_PhysX/0x008BF070_NXU_SaveCollada_getName.cpp
// FUNCTION: 0x008BF070
const char *__stdcall NXU::SaveCollada::getName(const char *name, int suffix, int index)
{
    char buffer[512];
    bool found;
    if (suffix)
        sprintf(buffer, "%s%d_%d", name, index, suffix);
    else
        sprintf(buffer, "%s%d", name, index);
    return DAT_00C3EC1C.getGlobalStr(buffer, &found);
}

// From src/ThirdParty_PhysX/0x008C1A40_NXU_nxu_fwrite.cpp
// FUNCTION: 0x008C1A40 NXU::nxu_fwrite
unsigned int nxu_fwrite(void *buffer, unsigned int size, unsigned int count, NXU_FILE *file)
{
    unsigned int result = 0;
    if (file != 0)
    {
        result = file->write(buffer, size, count);
    }
    return result;
}

// From src/ThirdParty_PhysX/0x008CC600_NXU_C_IntArray_setText.cpp
// FUNCTION: 0x008CC600
void C_IntArray::setText(int size, const char *text)
{
    if (unk14 != 0 && unk20 == 0)
        unk20 = Asc2Bin(text, unk14, DAT_00B34D8C, 0);
}
} // namespace NXU
