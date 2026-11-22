// Candidate for 0x005B6720 SoundEventInstance::GetParameterInfoByIndex.

#include "EclipsePrivate/CContent.h"  // verified class header (tools/adopt.py)


class SoundEventInstance {
public:
    char pad0[0x70];
    EclipsePrivate::CContent* content;
    bool GetParameterInfoByIndex(int index, EclipsePrivate::ParamInfo* out);
};

// FUNCTION: 0x005B6720
bool SoundEventInstance::GetParameterInfoByIndex(int index, EclipsePrivate::ParamInfo* out)
{
    if (content)
        return content->GetParameterInfoByIndex(index, out);
    return false;
}
