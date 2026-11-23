#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
#include "Gff4/ImageView.h"  // verified class header (tools/adopt.py)
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// Candidate for 0x006453E0 SaveGame::GetCampaignResource.

namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring& other);
    ~wstring();
    int pad[7];
};
}

extern std::wstring g_emptyString;

class SaveGame {
public:
    void* GetCampaignResource(void* outString);
    __int64 beginSaveClock;
    unsigned char* fileBuffer;
    unsigned int fileSize;
};

// FUNCTION: 0x006453E0
void* SaveGame::GetCampaignResource(void* outString)
{
    Gff4::ImageView image;
    image.unk0 = 0;
    _ReadWriteBarrier();
    image.unk4 = fileSize;
    image.unk0 = reinterpret_cast<unsigned int>(fileBuffer);
    Gff4::StructReader root;
    image.GetRootStructReader(&root);
    if (root.dataPtr != 0) {
        Gff4::StructReader field;
        {
            int tmpl[4];
            Gff4::Field* desc = static_cast<Gff4::Field*>(root.GetTemplateView(&tmpl)->FindFieldById(16000));
            root.GetStructField(&field, desc);
        }
        if (field.dataPtr != 0) {
            field.ReadWStringById(outString, 0x3e8e, &std::wstring());
            return outString;
        }
    }
    ((std::wstring*)outString)->std::wstring::wstring(g_emptyString);
    return outString;
}


