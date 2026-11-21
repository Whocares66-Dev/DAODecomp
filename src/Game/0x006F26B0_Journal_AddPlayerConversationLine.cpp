namespace std {
class wstring {
public:
    union {
        wchar_t buf[8];
        wchar_t* ptr;
    } bx;
    int pad[3];
    wstring& operator=(const wstring& other);
    ~wstring();
};
}

class Stub {
public:
    void* GetAddress_0xC();
};

class LocString {
public:
    LocString();
    unsigned char resolved;
    unsigned char unk1;
    unsigned char unk2;
    unsigned char unk3;
    unsigned int stringId;
    std::wstring text;
    unsigned char tlkFlag;
    unsigned char hasText;
    unsigned char isLiteral;
};

class ConversationLine {
public:
    char pad0[0x88];
    ConversationLine(unsigned int line_strref);
};

void* operator new(unsigned int size);
void __cdecl _invalid_parameter_noinfo();

class ConversationRecord;
namespace ECBase {
template<class T> class ECDynArray {
public:
    void* unk0;
    int first;
    int last;
    static T s_default;
};
}

class CCreature {
public:
    char pad0[0xd4];
    Stub storyStub;
};

class CClientExoApp {
public:
    CCreature* GetControlledCreature();
};
extern CClientExoApp* g_clientExoApp;

namespace std {
template<class T> class vector {
public:
    void push_back(const T* value);
};
}

__forceinline void addLine(ECBase::ECDynArray<ConversationRecord*>* arr, ConversationLine* line) {
            ConversationRecord** piVar5;
            unsigned int m;
            if (arr->first == 0 || (m = (arr->last - arr->first) >> 2) == 0) {
                piVar5 = &ECBase::ECDynArray<ConversationRecord*>::s_default;
            } else {
                if (m <= 0) _invalid_parameter_noinfo();
                piVar5 = (ConversationRecord**)arr->first;
            }
            void* vec = ((Stub*)((char*)(*piVar5) + 0x58))->GetAddress_0xC();
            ((std::vector<ConversationLine*>*)vec)->push_back(&line);
}

class Journal {
public:
    char pad0[0x188];
    Stub conversations;
    void AddPlayerConversationLine(unsigned int line_strref);
};

// FUNCTION: 0x006F26B0
void Journal::AddPlayerConversationLine(unsigned int line_strref)
{
    ECBase::ECDynArray<ConversationRecord*>* arr = (ECBase::ECDynArray<ConversationRecord*>*)conversations.GetAddress_0xC();
    if (arr->first != 0) {
        int n = (arr->last - arr->first) >> 2;
        if (n != 0) {
            LocString local;
            CCreature* creature = g_clientExoApp->GetControlledCreature();
            if (creature != 0) {
                unsigned char* src = (unsigned char*)creature->storyStub.GetAddress_0xC();
                local.resolved = src[0];
                local.stringId = *(unsigned int*)(src + 4);
                local.text.operator=(*(std::wstring*)(src + 8));
                local.tlkFlag = src[0x24];
                local.hasText = src[0x25];
                local.isLiteral = src[0x26];
            }
            addLine(arr, new ConversationLine(line_strref));
        }
    }
}
