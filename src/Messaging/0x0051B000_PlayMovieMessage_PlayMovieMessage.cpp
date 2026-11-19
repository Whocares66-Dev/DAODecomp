// best attempt, score 4 (0 = match), Claude Haiku 5.5: 0 bytes differ (score 4, only 1 reference problem). Ctor matches exactly: Message::Message(this) call, vftable store at [esi], then movieName.wstring_copy(text) on this+4, with the usual EH/cookie frame. Remaining problem is a NAME issue: vftable slot +0x18 of PlayMovieMessage (0x006092D0) is named GUI::GoToCodexMessage::Read by the address library, but the packet/class skeleton (and matched GetType/InitType) say PlayMovieMessage::Read_UInt override. NAME: 0x006092D0 library name GUI::GoToCodexMessage::Read cannot be right for PlayMovieMessage's Read_UInt override slot (it is the vftable entry of PlayMovieMessage, not a GoToCodex member); needs checking by the address library keeper. Note: the packet's slot list also uses +0x18 for GetName while the vftable check reports Read_UInt at +0x18 in the aux line; the slot numbering may be off by one for one of them.
// Candidate for 0x0051B000 PlayMovieMessage::PlayMovieMessage.

namespace std {
struct wstring {
    int unk[5];
    void* wstring_copy(void* source);
};
}

namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    Message();
    static ClassInfo s_classInfo;
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void*stream);
};
}

class PlayMovieMessage : public Messages::Message {
public:
    PlayMovieMessage(void* text);
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf10();
    virtual void Read_UInt(void*stream);
    std::wstring movieName;
};

// FUNCTION: 0x0051B000
PlayMovieMessage::PlayMovieMessage(void* text) : Messages::Message()
{
    movieName.wstring_copy(text);
}
