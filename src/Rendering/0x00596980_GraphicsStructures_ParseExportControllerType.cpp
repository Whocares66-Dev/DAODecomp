#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace ECBase {

}

class GraphicsStructures {
public:
    static int __stdcall ParseExportControllerType(void* name);
};

// FUNCTION: 0x00596980
int __stdcall GraphicsStructures::ParseExportControllerType(void* name)
{
    ECBase::ECString* s = (ECBase::ECString*)name;
    if (s->EqualsNoCase(L"Vector3"))
        return 0;
    if (s->EqualsNoCase(L"Vector4"))
        return 1;
    if (s->EqualsNoCase(L"Quaternion"))
        return 2;
    if (s->EqualsNoCase(L"Float32"))
        return 3;
    if (s->EqualsNoCase(L"Float64"))
        return 4;
    if (s->EqualsNoCase(L"Int32"))
        return 5;
    if (s->EqualsNoCase(L"Gob_Vector3"))
        return 6;
    if (s->EqualsNoCase(L"Gob_Vector4"))
        return 7;
    if (s->EqualsNoCase(L"Gob_Quaternion"))
        return 8;
    if (s->EqualsNoCase(L"Color4"))
        return 9;
    return s->EqualsNoCase(L"UInt32") ? 0xa : -1;
}
