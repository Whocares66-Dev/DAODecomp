// The original translation unit of the object 0x0079BDA0..0x0079C330 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "CScriptEvent.h"
#include "CAIEvent.h"
#include "Gff4/Template.h" // verified class header (tools/adopt.py)
#define AddSaveField(t, id, type)                                                                                      \
    ((t)->*reinterpret_cast<void (Gff4::Template::*)(unsigned int, Gff4::FieldType)>(                                  \
               static_cast<void (Gff4::Template::*)(unsigned int, Gff4::FieldType)>(&Gff4::Template::AddField)))(id,   \
                                                                                                                 type)
#include "Angle.h"
#include <xmmintrin.h>
#include <math.h>

// From src/Core/0x004CB490_Math_ReciprocalNR.cpp

namespace Math
{
float __cdecl ReciprocalNR(float x);

}

// From src/AI/0x0079BDA0_CAIEvent_CAIEvent.cpp
// FUNCTION: 0x0079BDA0
CAIEvent::CAIEvent()
{
    dueDay = 0;
    dueMilliseconds = 0;
    callerId = 0xffffffff;
    targetId = 0xffffffff;
    kind = 0;
    data = 0;
}

// From src/AI/0x0079BDC0_CAIEvent_CAIEvent.cpp
// FUNCTION: 0x0079BDC0
CAIEvent::~CAIEvent()
{
}

// From src/AI/0x0079BDF0_CAIEvent_GetSaveStructType.cpp
// FUNCTION: 0x0079BDF0
unsigned int CAIEvent::GetSaveStructType()
{
    switch (kind)
    {
    case 10:
        return s_saveTemplateScript;
    case 6:
    case 7:
    case 11:
    case 12:
    case 13:
    case 16:
        return s_saveTemplateBase;
    case 27:
        return s_saveTemplateBase;
    default:
        return s_saveTemplateBase;
    }
}

// From src/AI/0x0079BE40_CAIEvent_WriteBaseToSave.cpp
// FUNCTION: 0x0079BE40
void CAIEvent::WriteBaseToSave(Gff4::BlockRef *saveStruct)
{
    int v = dueDay;
    saveStruct->SetUInt32(0x40f7, &v);
    void *p = (void *)dueMilliseconds;
    saveStruct->SetUInt32(0x40f8, &p);
    p = (void *)callerId;
    saveStruct->SetUInt32(0x40f9, &p);
    p = (void *)targetId;
    saveStruct->SetUInt32(0x40fa, &p);
    p = (void *)kind;
    saveStruct->SetUInt32(0x40fb, &p);
}

// From src/AI/0x0079BED0_CAIEvent_WriteToSaveWithData.cpp
// FUNCTION: 0x0079BED0
void CAIEvent::WriteToSaveWithData(void *saveStruct)
{
    WriteBaseToSave((Gff4::BlockRef *)saveStruct);
    if (data != 0)
    {
        Gff4::BlockRef local = reinterpret_cast<Gff4::BlockRef *>(saveStruct)->GetStructField(0x410a);
        reinterpret_cast<CScriptEvent *>(data)->WriteToSave(&local);
    }
}

// From src/AI/0x0079BF10_CAIEvent_WriteToSave.cpp
// FUNCTION: 0x0079BF10
void CAIEvent::WriteToSave(void *saveStruct)
{
    switch (kind)
    {
    case 6:
    case 7:
    case 11:
    case 12:
    case 13:
    case 16:
    case 27:
        WriteBaseToSave((Gff4::BlockRef *)saveStruct);
        break;
    case 10:
    case 24:
        WriteToSaveWithData(saveStruct);
        break;
    default:
        WriteBaseToSave((Gff4::BlockRef *)saveStruct);
        break;
    }
}

// From src/AI/0x0079BF60_CAIEvent_ReadBaseFromSave.cpp
// FUNCTION: 0x0079BF60
int CAIEvent::ReadBaseFromSave(Gff4::BlockRef *saveStruct)
{
    unsigned int a = dueDay;
    dueDay = saveStruct->GetRawDword(0x40f7, &a);
    unsigned int b = dueMilliseconds;
    dueMilliseconds = saveStruct->GetRawDword(0x40f8, &b);
    callerId = saveStruct->GetRawDword(0x40f9, &callerId);
    targetId = saveStruct->GetRawDword(0x40fa, &targetId);
    b = kind;
    kind = saveStruct->GetRawDword(0x40fb, &b);
    data = 0;
    return true;
}

// From src/AI/0x0079C000_CAIEvent_ReadFromSaveWithData.cpp
// FUNCTION: 0x0079C000
int CAIEvent::ReadFromSaveWithData(Gff4::BlockRef *saveStruct)
{
    int ok = ReadBaseFromSave(saveStruct);
    CScriptEvent *ev = new CScriptEvent();
    if (ev != 0)
    {
        Gff4::BlockRef buf = saveStruct->GetStructField(0x410a);
        ok = ok & ev->ReadFromSave(&buf);
    }
    void *result = ev;
    if (ok == 0)
    {
        delete ev;
        result = 0;
    }
    data = result;
    return ok;
}

// From src/AI/0x0079C0C0_CAIEvent_ReadFromSave.cpp
// FUNCTION: 0x0079C0C0
int CAIEvent::ReadFromSave(Gff4::BlockRef *saveStruct)
{
    int result = 0;
    unsigned int local = 0;
    int type = saveStruct->GetRawDword(0x40fb, &local);
    switch (type)
    {
    case 6:
    case 7:
    case 11:
    case 12:
    case 13:
    case 16:
    case 27:
        result = ReadBaseFromSave(saveStruct);
        break;
    case 10:
    case 24:
        result = ReadFromSaveWithData(saveStruct);
        break;
    default:
        break;
    }
    return result;
}

// From src/AI/0x0079C140_CAIEvent_DefineSaveStruct.cpp
// FUNCTION: 0x0079C140
void CAIEvent::DefineSaveStruct(void *templ, void *registry)
{
    Gff4::Template *t = (Gff4::Template *)templ;
    AddSaveField(t, 0x40f7, Gff4::FieldType(4));
    AddSaveField(t, 0x40f8, Gff4::FieldType(4));
    AddSaveField(t, 0x40f9, Gff4::FieldType(4));
    AddSaveField(t, 0x40fa, Gff4::FieldType(4));
    AddSaveField(t, 0x40fb, Gff4::FieldType(4));
}

// From src/AI/0x0079C1B0_CAIEvent_DefineScriptEventSaveStruct.cpp
// FUNCTION: 0x0079C1B0
void __cdecl CAIEvent::DefineScriptEventSaveStruct(void *templ, void *registry)
{
    DefineSaveStruct(templ, registry);
    AddSaveField((Gff4::Template *)templ, 0x410a,
                 Gff4::FieldType(CScriptEvent::DefineSaveStruct(registry) | 0x40000000));
}

// From src/AI/0x0079C1F0_CAIEvent_RegisterSaveStructs.cpp
// FUNCTION: 0x0079C1F0
void CAIEvent::RegisterSaveStructs(Gff4::RootedFile *registry)
{
    Gff4::Template a(0x53414245);
    DefineSaveStruct(&a, registry);
    s_saveTemplateBase = registry->AddTemplate(&a);
    Gff4::Template b(0x52435345);
    DefineScriptEventSaveStruct(&b, registry);
    s_saveTemplateScript = registry->AddTemplate(&b);
}

unsigned int CAIEvent::s_saveTemplateBase;

unsigned int CAIEvent::s_saveTemplateScript;

namespace Math
{
int __cdecl IsWithinTolerance(float a, float b, float tol);

}

#include "dao_x87.h"

namespace Math
{
float __cdecl SineEaseLookup(float t);

float __cdecl FastSqrt(float x);

} // namespace Math

static __forceinline float Rsqrt(float x)
{
    float r;
    _mm_store_ss(&r, _mm_rsqrt_ss(_mm_load_ss(&x)));
    r = r * ((3.0 - r * r * x) * 0.5);
    return r;
}

namespace Math
{
float __cdecl FastSqrtNoRefine(float x);

}

static __forceinline float RsqrtEstimate(float x)
{
    float r;
    _mm_store_ss(&r, _mm_rsqrt_ss(_mm_load_ss(&x)));
    return r;
}

#include "Math/SineFade.h"

namespace Math
{
float __stdcall Lerp(float a, float b, float t);

float __stdcall InverseLerp(float a, float b, float c);

float __cdecl Clamp(float value, float maximum, float minimum);

} // namespace Math

#define MAXM(a, b) (((a) > (b)) ? (a) : (b))
#define MINM(a, b) (((a) < (b)) ? (a) : (b))

// FUNCTION: 0x0079C2D0
float __cdecl Math::Clamp(float value, float maximum, float minimum)
{
    return MINM(MAXM(value, minimum), maximum);
}

namespace Math
{
unsigned short *__cdecl FloatsToHalfFloats(unsigned short *dest, const float *source, unsigned int count);

float SphereVolume(float radius);

float __cdecl BoxVolume(float *extents);

float __cdecl SphereVolume(float radius);

float __cdecl CapsuleVolume(float length, float radius);
} // namespace Math
