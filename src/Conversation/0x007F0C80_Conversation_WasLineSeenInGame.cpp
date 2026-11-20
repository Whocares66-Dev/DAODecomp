namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

class Core { public: template<class T> bool VectorContains(T* value); };

namespace Gff4 {
class TemplateView {
public:
    void * FindFieldById(unsigned int fieldId);
};
class StructReader {
public:
    void * GetTemplateView(void* out);
    int ReadDword(void* field, unsigned int* out);
    int pad[4];
};
}

class CCParty {
public:
    char pad0[0x2f0];
    Core seenLines;
};

class CClientExoApp {
public:
    CCParty * GetParty();
};
extern CClientExoApp* g_clientExoApp;

class Conversation {
public:
    char pad0[0x20];
    void * dlgData;
    Gff4::StructReader * GetLine(void* out, unsigned int index);
    void * GetLineText(void* out, unsigned int line);
    bool WasLineSeenInGame(int line);
};

__forceinline bool Contains(Core& v, unsigned int value) { return v.VectorContains<unsigned int>(&value); }

// FUNCTION: 0x007F0C80
bool Conversation::WasLineSeenInGame(int line)
{
    unsigned int seen = 0;
    int buf1[4];
    int buf2[4];
    int text[10];
    Conversation* dlg = reinterpret_cast<Conversation*>(&dlgData);
    int line_00 = line;
    Gff4::StructReader* reader = dlg->GetLine(buf1, line_00);
    void* field = ((Gff4::TemplateView*)reader->GetTemplateView(buf2))->FindFieldById(0x2fae);
    int r = reader->ReadDword(field, &seen);
    if (r == 2) {
        CCParty* party = g_clientExoApp->GetParty();
        if (party != 0) {
            void* t = reinterpret_cast<Conversation*>(&dlgData)->GetLineText(text, line_00);
            bool b = Contains(party->seenLines, *(unsigned int*)((char*)t + 4));
            reinterpret_cast<std::wstring*>((char*)text + 8)->~wstring();
            return b;
        }
    }
    return false;
}
