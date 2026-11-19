// Candidate for 0x0051B060 PlayMovieMessage::PlayMovieMessage_copy.

namespace std {
struct wstring {
    int unk[5];
    wstring();
    wstring(const wstring& o);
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
    Message(const Message& other);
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
    PlayMovieMessage(const PlayMovieMessage& other);
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf10();
    virtual void Read_UInt(void*stream);
    std::wstring movieName;
};

// FUNCTION: 0x0051B060
PlayMovieMessage::PlayMovieMessage(const PlayMovieMessage& other) : Messages::Message(other), movieName(other.movieName)
{
}
