namespace std {
struct wstring {
    int pad[7];
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
};
template<class T>
struct vector {
    int unk0;
    T* first;
    T* last;
    T* end;
    void _Tidy() throw();
    ~vector() { ((vector<void*>*)this)->_Tidy(); }
    __forceinline unsigned int size() const { T* p = (T* volatile&)first; return p == 0 ? 0 : (unsigned int)(last - p); }
};
}

class Resources {
public:
    void Release();
    ~Resources() { Release(); }
    int value;
};

namespace Math {
struct Vector4f {
    float x, y, z, w;
    Vector4f() : x(0.0), y(0.0), z(0.0) {}
};
}

class ConversationFile {
public:
    bool EndPlotTest();
    int EndPlotFlag();
    const wchar_t* EndPlotGuid();
    int EndScriptParameter();
    const wchar_t* EndScript();
};

class LookAt {
public:
    void ClearEyeOffsetRotation();
    char pad0[0x16d];
    unsigned char keepEyeOffsetRotation;
};

class CCCreature {
public:
    LookAt* GetLookAt();
    void SetLookAtTarget(int id, int slot);
    void ResumeLookAt();
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;




class Conversation {
public:
    struct Participant {
        unsigned int objectId;
        int pad[4];
    };
    template<class T> struct VectorAtOrEmpty { static T s_empty; };
    std::wstring name;
    Resources resourceHandle;
    void* dlgData;
    unsigned int dlgSize;
    unsigned int ownerId;
    unsigned int otherId;
    unsigned int playerId;
    unsigned char dialogueModeEntered;
    unsigned char ambient;
    unsigned char pad35[2];
    int currentLine;
    int startLine;
    int startStrref;
    std::wstring unk44;
    std::vector<unsigned int> usedLines;
    std::vector<Participant> participants;
    Math::Vector4f cameraTurnOffset;
    int passedLineCount;
    bool ending;
    ~Conversation();
    bool LeaveDialogueMode(bool endConversation);
    bool RunAction(const wchar_t* script, int scriptParameter, const wchar_t* plotGuid, int plotFlag, bool plotValue);
    bool ReleaseAllParticipants(bool onlyMarked);
};

// FUNCTION: 0x007F0F50
Conversation::~Conversation()
{
    void** this_00 = &dlgData;
    ending = true;
    int* piVar1 = (int*)*this_00;
    if (piVar1 && ((unsigned int*)this_00)[1] > 0x1c && *piVar1 == 0x20464647 &&
        piVar1[1] == 0x302e3456 && piVar1[3] == 0x564e4f43 &&
        piVar1[4] == 0x312e3056) {
        ConversationFile* f = reinterpret_cast<ConversationFile*>(this_00);
        RunAction(f->EndScript(), f->EndScriptParameter(), f->EndPlotGuid(), f->EndPlotFlag(), f->EndPlotTest());
    }
    ReleaseAllParticipants(false);
    std::vector<Participant>* v = &participants;
    unsigned int i = 0;
    for (; i < v->size(); ++i) {
        Participant* item;
        if (i < v->size()) item = &((Participant* volatile&)v->first)[i];
        else item = &VectorAtOrEmpty<Participant>::s_empty;
        CCCreature* creature = (CCCreature*)g_clientExoApp->GetCreatureById(item->objectId);
        if (creature) {
            LookAt* look = creature->GetLookAt();
            look->ClearEyeOffsetRotation();
            look = creature->GetLookAt();
            look->keepEyeOffsetRotation = 0;
            creature->SetLookAtTarget(-1, 1);
            creature->ResumeLookAt();
        }
    }
    LeaveDialogueMode(false);
}






