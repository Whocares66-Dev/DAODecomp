namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int pad[7];
};
}

namespace Gff4 {
class StructReader {
public:
    void * GetTemplateView(void* out, unsigned int fieldId);
    void * ReadStringPtr(void* field, void* defaultValue);
    int pad[4];
};
class TemplateView {
public:
    void * FindFieldById();
};
}

extern unsigned short DAT_00adef14;

class Conversation {
public:
    char pad0[0x20];
    void * dlgData;
    int dlgSize;
    unsigned int ownerId;
    unsigned int otherId;
    Gff4::StructReader * GetLine(void* out, unsigned int index);
    static unsigned int ResolveObjectTag(std::wstring* tag, unsigned int ownerId, int a, int b, int c);
    unsigned int LineListener(unsigned int index);
};

// FUNCTION: 0x007F02F0
unsigned int Conversation::LineListener(unsigned int index)
{
    void* defaultValue = &DAT_00adef14;
    int local48[4];
    int local38[4];
    Gff4::StructReader* reader = reinterpret_cast<Conversation*>(&dlgData)->GetLine(local48, index);
    void* view = reader->GetTemplateView(local38, 0x2fab);
    void* field = ((Gff4::TemplateView*)view)->FindFieldById();
    void* s = reader->ReadStringPtr(field, &defaultValue);
    unsigned int r;
    {
        std::wstring tag((const wchar_t*)s);
        r = ResolveObjectTag(&tag, ownerId, 0, 0, 0);
    }
    if (r == 0xffffffff) {
        return otherId;
    }
    return r;
}
