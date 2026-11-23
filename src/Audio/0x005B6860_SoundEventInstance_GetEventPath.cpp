#include "EclipsePrivate/CContent.h"

namespace ECBase {
class ECString {
public:
    char storage[0x1c];
    ECString();
    ECString(const wchar_t*);
    __forceinline ~ECString() { reinterpret_cast<std::wstring*>(this)->~basic_string(); }
    __forceinline void operator=(const std::wstring& s) { *reinterpret_cast<std::wstring*>(this) = s; }
    __forceinline void operator=(const ECString& s) { *reinterpret_cast<std::wstring*>(this) = *reinterpret_cast<const std::wstring*>(&s); }
    int FUN_004C10F0(const wchar_t*, unsigned);
    ECString operator+(const ECString&);
    ECString Left(int);
};
}

class SoundEventInstance {
public:
    char pad0[0x70];
    EclipsePrivate::CContent* content;
    char pad1[0x4];
    bool GetEventPath(std::wstring* outName);
};

// FUNCTION: 0x005B6860
bool SoundEventInstance::GetEventPath(std::wstring* outName)
{
    ECBase::ECString* path = reinterpret_cast<ECBase::ECString*>(outName);
    if (content != 0) {
        path->operator=(content->eventPath);
        ECBase::ECString tmp;
        int idx = -1;
        content->GetSoundDefIndex(&idx, *reinterpret_cast<std::wstring*>(&tmp));
        if (idx >= 0) {
            idx = path->FUN_004C10F0(L"/", 0xffffffff);
            if (idx > 0) {
                path->operator=(path->Left(idx + 1).operator+(tmp));
            }
        }
        return true;
    }
    return false;
}
