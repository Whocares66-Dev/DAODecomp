
namespace NXU
{
char *EnumToString(int value);
}

namespace NXU
{
bool StringToEnum(char *name, int *value);
}
extern "C" int _stricmp(const char *a, const char *b);

namespace NXU
{
class CustomCopy
{
  public:
    void customCopyTo(void *destination, const void *source);
};

class SoftBodyMeshDescCopyTarget
{
  public:
    char pad0[0x18];
    int unk18;
};

class NxSoftBodyMeshDesc : public CustomCopy
{
  public:
    char pad0[0x28];
    int unk28;
    void copyTo(SoftBodyMeshDescCopyTarget *destination, CustomCopy *copier);
};

// From src/ThirdParty_PhysX/0x0089D460_NXU_EnumToString.cpp
// FUNCTION: 0x0089D460 NXU::EnumToString
char *EnumToString(int value)
{
    char *result = 0;
    switch (value)
    {
    case 0:
        result = "NX_BP_TYPE_SAP_SINGLE";
        break;
    case 1:
        return "NX_BP_TYPE_SAP_MULTI";
    }
    return result;
}

// From src/ThirdParty_PhysX/0x0089D480_NXU_StringToEnum.cpp
// FUNCTION: 0x0089D480 NXU::StringToEnum
bool StringToEnum(char *name, int *value)
{
    bool result = false;
    if (name != 0)
    {
        if (_stricmp(name, "NX_BP_TYPE_SAP_SINGLE") == 0)
        {
            *value = 0;
            result = true;
        }
        else if (_stricmp(name, "NX_BP_TYPE_SAP_MULTI") == 0)
        {
            *value = 1;
            result = true;
        }
    }
    return result;
}

// From src/ThirdParty_PhysX/0x008A4370_NXU_NxSoftBodyMeshDesc_copyTo.cpp
// FUNCTION: 0x008A4370
void NxSoftBodyMeshDesc::copyTo(SoftBodyMeshDescCopyTarget *destination, CustomCopy *copier)
{
    destination->unk18 = unk28;
    copier->customCopyTo(destination, this);
}
} // namespace NXU
