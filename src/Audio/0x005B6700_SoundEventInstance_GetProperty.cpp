#include "EclipsePrivate/CContent.h"  // verified class header (tools/adopt.py)
class SoundEventInstance {
public:
    char pad0[0x70];
    EclipsePrivate::CContent* content;
    bool GetProperty(std::wstring* a, void* out);
};

// FUNCTION: 0x005B6700
bool SoundEventInstance::GetProperty(std::wstring* a, void* out)
{
    if (content != 0)
        return content->GetProperty(a, out);
    return false;
}
