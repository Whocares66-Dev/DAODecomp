// Candidate for 0x005B6B30 SoundEventInstance::GetCategoryName.

#include "EclipsePrivate/CContent.h"  // verified class header (tools/adopt.py)
class SoundEventInstance {
public:
    char pad0[0x70];
    EclipsePrivate::CContent* content;
    bool GetCategoryName(std::wstring& outWstring);
};

// FUNCTION: 0x005B6B30
bool SoundEventInstance::GetCategoryName(std::wstring& outWstring)
{
    if (content != 0) {
        content->GetCategoryName(outWstring);
        return true;
    }
    return false;
}
