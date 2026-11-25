#include "ECBase/ECString.h"
#pragma inline_depth(0)
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

class CResGFF {
public:
    int GetStruct(int* outStruct, unsigned int* structHandle, char* label);
    unsigned char ReadFieldBYTE(unsigned int* structHandle, char* label, int* success, unsigned char defaultValue);
    int ReadFieldINT(unsigned int* structHandle, char* label, int* success, int defaultValue);
    std::wstring ReadFieldCExoString(void* structRef, char* label, int* success, void* defaultValue);
    int GetList(void* outList, unsigned int* structHandle, char* label);
    unsigned int GetListCount(void* list);
    int GetListElement(unsigned int* outStruct, void* list, unsigned int index);
    unsigned int GetStructType(unsigned int* structHandle);
};

#include "CAppearance.h"


__forceinline int ReadAppearanceInt(CResGFF* gff, unsigned int* handle, char* name, int* success, unsigned int value) {
 return gff->ReadFieldINT(handle,name,success,value);
}
template<class T> __forceinline T Snapshot(const T& field) {
    T value = field;
    _ReadWriteBarrier();
    return value;
}
// FUNCTION: 0x00748AE0
void* __cdecl CAppearance::ReadFromGff3(CAppearance* self, CResGFF* a, unsigned int* b, void* c)
{
    void* success;
    unsigned int handle;
    unsigned int tmp;
    unsigned int elem;
    a->GetStruct((int*)&handle, b, "Appearance Data");
    ((unsigned char*)&tmp)[0] = self->gender;
    self->SetGender(a->ReadFieldBYTE(&handle, "Gender", (int*)&success, tmp));
    unsigned short at = self->appearanceType;
    int t = ReadAppearanceInt(a, &handle, "Appearance_Type", (int*)&success, (unsigned int)at);
    self->SizeFromAprBase((unsigned short)t);
    self->SetOriginalType(Snapshot(self->appearanceType));
    int v = ReadAppearanceInt(a, &handle, "BodyTintMask", (int*)&success, self->bodyTintMask);
    self->SetBodyTintMask(v);
    v = ReadAppearanceInt(a, &handle, "BodyTint", (int*)&success, self->bodyTint);
    self->SetBodyTint(v);
    self->originalBodyTint = Snapshot(self->bodyTint);
    _ReadWriteBarrier();
    self->originalBodyTintMask = Snapshot(self->bodyTintMask);
    v = ReadAppearanceInt(a, &handle, "SkinTint", (int*)&success, self->skinTint);
    self->SetSkinTint(v);
    v = ReadAppearanceInt(a, &handle, "TattooTint", (int*)&success, self->tattooTint);
    self->SetTattooTint(v);
    unsigned int eyes = ReadAppearanceInt(a, &handle, "EyesColor", (int*)&success, self->eyesColor);
    self->SetEyesColor(eyes);
    int hair = ReadAppearanceInt(a, &handle, "HairColor", (int*)&success, self->hairColor);
    self->SetHairColor(hair);
    ((unsigned char*)&tmp)[0] = self->tattoo;
    self->SetTattoo(a->ReadFieldBYTE(&handle, "Tattoo", (int*)&success, tmp));
    {
        self->SetMorphName((const ECBase::ECString*)&a->ReadFieldCExoString(&handle, "HeadMorph", (int*)&success, &self->headMorphName));
    }
    char list[20];
    a->GetList(list, &handle, "PartList");
    if (a->GetListCount(list) < 6)
        tmp = a->GetListCount(list);
    else
        tmp = 6;
    unsigned int n = tmp;
    unsigned char index = 0;
    if (index < n) {
        do {
            if (a->GetListElement(&elem, list, index) == 1) {
                unsigned int part = a->GetStructType(&elem);
                self->SetHeadPartVariation((unsigned char)part, a->ReadFieldBYTE(&elem, "PartVariation", (int*)&success, self->GetHeadPartVariation((unsigned char)part)));
            }
            index = index + 1;
        } while (index < n);
    }
    return success;
}
