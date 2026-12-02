#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#include <../../../Tools/NxuStream2/NXU_schema.h>

// From src/ThirdParty_PhysX/0x0089E110_NXU_EnumToString.cpp
// FUNCTION: 0x0089E110 NXU::EnumToString
const char *NXU::EnumToString(NxWheelShapeFlags value)
{
    const char *result = 0;
    switch (value)
    {
    case 1:
        return "NX_WF_WHEEL_AXIS_CONTACT_NORMAL";
    case 2:
        return "NX_WF_INPUT_LAT_SLIPVELOCITY";
    case 4:
        return "NX_WF_INPUT_LNG_SLIPVELOCITY";
    case 8:
        return "NX_WF_UNSCALED_SPRING_BEHAVIOR";
    case 0x10:
        return "NX_WF_AXLE_SPEED_OVERRIDE";
    case 0x20:
        return "NX_WF_EMULATE_LEGACY_WHEEL";
    case 0x40:
        result = "NX_WF_CLAMPED_FRICTION";
    }
    return result;
}

// TinyXML 2.4.3 TiXmlBase::StringEqual (NXU copy): does p start with tag?
#include "NXU/TiXmlBase.h"

extern "C" int __cdecl tolower(int c);

static inline int ToLower(int v, int encoding)
{
    if (encoding == 1)
    {
        if (v < 128)
            return tolower(v);
        return v;
    }
    else
    {
        return tolower(v);
    }
}

// From src/ThirdParty_PhysX/0x008DE630_NXU_TiXmlBase_StringEqual.cpp
// FUNCTION: 0x008DE630
bool NXU::TiXmlBase::StringEqual(const char *p, const char *tag, bool ignoreCase, int encoding)
{
    if (!p || !*p)
    {
        return false;
    }

    const char *q = p;

    if (ignoreCase)
    {
        while (*q && *tag && ToLower(*q, encoding) == ToLower(*tag, encoding))
        {
            ++q;
            ++tag;
        }

        if (*tag == 0)
            return true;
    }
    else
    {
        while (*q && *tag && *q == *tag)
        {
            ++q;
            ++tag;
        }

        if (*tag == 0)
            return true;
    }
    return false;
}
