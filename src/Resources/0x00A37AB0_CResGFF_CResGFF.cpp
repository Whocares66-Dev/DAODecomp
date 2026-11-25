// best attempt, score 4 (0 = match), GPT-6.1 Sol (Codex): Score 4: all 849 bytes identical, sole name reference at +0x252. Inline narrow-string c_str/destruction and ResRef-valued CopyLowered fixed stack layout; offset locals and early failure returns matched all remaining instructions. Tried genuine constructor-local static declarations, qualifiers, scope positions, version temporary types, barriers and volatile loads; checker misdemangles constructor-local static as ?1???0CResGFF::s_versionString. NAME: 0x00C1CBB4 CResGFF::CResGFF::s_versionString cannot be right as an externally qualified declaration because CResGFF::CResGFF is a constructor, not a type (VC8 C3083); truthful local-static spelling is rejected by tools/daodb.py. See scratch/0x00A37AB0/name_issue.txt. No fake nested class or namespace.
#include <string>
#include "ECBase/ECString.h"
#include "CResRef.h"
#include "ECLog.h"
#include "ECResMan.h"
#include "Resources.h"
#include "CResGFF.h"
#include <string.h>





#include "ResRef.h"


#include "Stub.h"


namespace EngineServices {
void* Get();
ECLog* GetLog();
}

namespace ECFileAccess {
namespace Aliases {
ECBase::ECString* Get();
}
}



extern unsigned int DAT_00AF046C;
// Stand-in for the constructor-local static; see name_issue.txt.



// FUNCTION: 0x00A37AB0
CResGFF::CResGFF(unsigned short resType, void* fileType, ResRef* name)
{
    void* ft = fileType;
    CResGFF* self = this;
    int zero = 0;
    if (EngineServices::Get() != 0) {
        EngineServices::GetLog()->DisableChannel(0x17);
    }
    unk1C = (int*)zero;
    unk20 = (int*)zero;
    unk24 = zero;
    unk28 = (int*)zero;
    unk2C = zero;
    unk30 = (int*)zero;
    unk34 = zero;
    unk38 = (int*)zero;
    unk3C = zero;
    unk40 = (int*)zero;
    unk44 = zero;
    unk48 = zero;
    unk4C = (int*)zero;
    unk50 = zero;
    unk54 = zero;
    unk4 = 0x6e;
    unk8 = 0x286;
    unkC = 0x62;
    unk10 = 0x72c;
    unk14 = 0xfd4;
    unk18 = 0xfd4;
    unk5C = zero;
    unk60 = zero;
    unk64 = zero;
    unkB0 = zero;
    char* dst = (char*)&fileType58;
    *(int*)dst = 0x20202020;
    strncpy(dst, ((std::wstring*)ft)->FUN_004C3AE0().c_str(), 3);
    // The discarded ResRef result supplies the original 65-byte stack temporary.
    ((CResRef*)((char*)this + 0x68))->CopyLowered(name);
    std::wstring base(name->ToCString());
    if (!ECFileAccess::Aliases::Get()->HasExtensionOfThree(&base)) {
        base.append(1, 0x2e);
        unsigned int t = resType;
        base.append(((ECResMan*)ECFileAccess::Aliases::Get())->GetExtensionForType((int*)&t));
    }
    resourceAC = Resources::Find(&base, DAT_00AF046C);
    if (resourceAC.resource != 0) {
        int* p = (int*)(&resourceAC)->Data();
        unk1C = p;
        if (*p != ((unsigned char)dst[0] | fileType58[1] << 8 | fileType58[2] << 16 | fileType58[3] << 24)) {
            unk1C = 0;
            return;
        } else {
            int ver = p[1];
            if (ver != ((unsigned char)s_versionString[0] | (unsigned char)s_versionString[1] << 8 | (unsigned char)s_versionString[2] << 16 | (unsigned char)s_versionString[3] << 24)) { unk1C = 0; return; }
            {
                if (p[3] != 0) {
                    int offset = p[2];
                    unk20 = (int*)((char*)(&resourceAC)->Data() + offset);
                }
                p = unk1C;
                if (p[5] != 0) {
                    int offset = p[4];
                    unk28 = (int*)((char*)(&resourceAC)->Data() + offset);
                }
                p = unk1C;
                if (p[7] != 0) {
                    int offset = p[6];
                    unk30 = (int*)((char*)(&resourceAC)->Data() + offset);
                }
                p = unk1C;
                if (p[9] != 0) {
                    int offset = p[8];
                    unk38 = (int*)((char*)(&resourceAC)->Data() + offset);
                }
                p = unk1C;
                if (p[11] != 0) {
                    int offset = p[10];
                    unk40 = (int*)((char*)(&resourceAC)->Data() + offset);
                }
                p = unk1C;
                if (p[13] != 0) {
                    int offset = p[12];
                    unk4C = (int*)((char*)(&resourceAC)->Data() + offset);
                }
                unk60 = 1;
                unk5C = 1;
                unk64 = 1;
                return;
            }
        }
    }
    return;
}
