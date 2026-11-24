#include "ECBase/ECString.h"


class CResGFF {
public:
    ECBase::ECString ReadFieldCExoString(void* structRef, const char* label, int* success, const ECBase::ECString& def);
    int ReadFieldINT(void* structRef, const char* label, int* success, int defaultValue);
    float ReadFieldFLOAT(void* structRef, const char* label, int* success, float defaultValue);
};

class CCObject {
public:
    int ReadFields(void* reader, void* structRef, int mode);
};

class CCSoundObject : public CCObject {
public:
    int pad0[0x444 / 4];
    ECBase::ECString sound;
    int pad2[(0x47C - 0x460) / 4];
    float volume;
    float pitch;
    int fadeInMs;
    int fadeOutMs;
    float maxDistanceMult;
    float coneInside;
    float coneOutside;
    float coneVolume;
    int priority;
    unsigned char active;
    unsigned char pad1[2];
    unsigned char occludable;
    void SetActive(bool active);
    int ReadFields(void* reader, void* structRef, int mode);
};

// FUNCTION: 0x007C21C0
int CCSoundObject::ReadFields(void* reader, void* structRef, int mode)
{
    CCObject::ReadFields(reader, structRef, mode);
    __declspec(align(16)) int unused = mode;
    int success;
    CResGFF* gff = (CResGFF*)reader;
    SetActive(gff->ReadFieldINT(structRef, "Active", &success, active) != 0);
    {
        sound = gff->ReadFieldCExoString(structRef, "Sound", &success, L"");
    }
    volume = gff->ReadFieldFLOAT(structRef, "Volume", &success, 0.0f);
    pitch = gff->ReadFieldFLOAT(structRef, "Pitch", &success, 0.0f);
    fadeInMs = gff->ReadFieldINT(structRef, "FadeIn", &success, 0);
    fadeOutMs = gff->ReadFieldINT(structRef, "FadeOut", &success, 0);
    maxDistanceMult = gff->ReadFieldFLOAT(structRef, "MaxDistanceMult", &success, 0.0f);
    coneInside = gff->ReadFieldFLOAT(structRef, "ConeInside", &success, 0.0f);
    coneOutside = gff->ReadFieldFLOAT(structRef, "ConeOutside", &success, 0.0f);
    coneVolume = gff->ReadFieldFLOAT(structRef, "ConeVolume", &success, 0.0f);
    priority = gff->ReadFieldINT(structRef, "Priority", &success, 0);
    occludable = gff->ReadFieldINT(structRef, "Occludable", &success, 0) != 0;
    return 1;
}


