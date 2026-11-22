// Candidate for 0x005B69A0 SoundEventInstance::SetReverbPresetName.

#pragma auto_inline(off)
#pragma inline_depth(0)

#include "EclipsePrivate/CContent.h"  // verified class header (tools/adopt.py)
class SoundEventInstance {
public:
    char pad0[0x54];
    std::wstring reverbPreset;
    EclipsePrivate::CContent* content;
    void SetReverbPresetName(const std::wstring& name);
};

// FUNCTION: 0x005B69A0
void SoundEventInstance::SetReverbPresetName(const std::wstring& name)
{
    typedef std::wstring& (std::wstring::*Assign)(const std::wstring&);
    Assign assign = &std::wstring::operator=;
    (reverbPreset.*assign)(name);
    if (content != 0)
        content->SetReverbPresetName(name);
}
