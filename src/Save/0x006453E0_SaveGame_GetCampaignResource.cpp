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

namespace Gff4 {
class TemplateView {
public:
    void* FindFieldById(unsigned int fieldId);
};
class StructReader {
public:
    void GetStructField(void* out, void* field);
    void* ReadWStringById(void* out, unsigned int fieldId, const std::wstring& defaultText);
    TemplateView* GetTemplateView(void* out);
    int unk0;
    int unk4;
    int unk8;
    void* dataPtr;
};
class ImageView {
public:
    ImageView() : data() {}
    void* GetRootStructReader(void* out);
    const void* data[1];
    unsigned int size;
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
    _ReadWriteBarrier();
    image.size = fileSize;
    image.data[0] = fileBuffer;
    Gff4::StructReader root;
    image.GetRootStructReader(&root);
    if (root.dataPtr != 0) {
        Gff4::StructReader field;
        {
            int tmpl[4];
            void* desc = root.GetTemplateView(&tmpl)->FindFieldById(16000);
            root.GetStructField(&field, desc);
        }
        if (field.dataPtr != 0) {
            field.ReadWStringById(outString, 0x3e8e, std::wstring());
            return outString;
        }
    }
    ((std::wstring*)outString)->std::wstring::wstring(g_emptyString);
    return outString;
}

