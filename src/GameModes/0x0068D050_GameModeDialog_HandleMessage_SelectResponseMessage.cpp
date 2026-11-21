namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int buf[7];
};
}

namespace ECBase {
class ECString {
public:
    int buf[7];
    ECString(const int& value, std::wstring*& result) { result = &FromLong(value, 0); }
    operator std::wstring&() { return *(std::wstring*)this; }
    ~ECString() { ((std::wstring*)this)->~wstring(); }
    std::wstring& FromLong(long value, const wchar_t* format);
};
}

class Core {
public:
    void* VectorAt(unsigned int index);
};

struct IntVecStandIn : public Core {
    int proxy;
    int* first;
    int* last;
    int* end;
    __forceinline int size() const {
        if (first == 0) return 0;
        return (int)(last - first);
    }
};

class LocString {
public:
    int head[2]; char textBuf[0x1c]; char tail[4];
    ~LocString() { ((std::wstring*)&textBuf)->~wstring(); }
    void* GetText();
};

class Conversation {
public:
    LocString GetLineLocString(unsigned int line);
};

struct LocTmp {
    int head;
    char textBuf[0x1c];
    char tail[8];
    LocTmp() {}
    ~LocTmp() { ((std::wstring*)&textBuf)->~wstring(); }
};

namespace GUI {
class InvokeCallbackMessage {
public:
    InvokeCallbackMessage(const std::wstring* movie, const std::wstring* function, const std::wstring* argument);
    __forceinline InvokeCallbackMessage(const std::wstring& argument, const std::wstring& movie, const std::wstring& function) {
        this->InvokeCallbackMessage::InvokeCallbackMessage(&movie, &function, &argument);
    }
    ~InvokeCallbackMessage();
    char body[0x58];
};
}

namespace Messages {
bool Send(void* param_1, void* param_2);
}

__forceinline void SendCallback(GUI::InvokeCallbackMessage& cb, void* system) { Messages::Send(&cb, system); }

class ClientExoApp {
public:
    char pad0[0x158];
    void* guiSystem;
};
extern ClientExoApp* g_clientExoApp;

class GameModeDialog {
public:
    int pad0[0x1a4 / 4];
    IntVecStandIn offeredReplies;
    bool continueWaitsForClick;
    char unk1B5;
    char unk1B6;
    char unk1B7;
    int pad1[(0x1c8 - 0x1b8) / 4];
    Conversation* conversation;
    int pad2[(0x258 - 0x1cc) / 4];
    float inputLockout;
    int pad3[(0x2bc - 0x25c) / 4];
    bool finished;
    bool QueueReply(unsigned int index);
    bool HandleMessage_SelectResponseMessage(int* msg);
};

// FUNCTION: 0x0068D050
bool GameModeDialog::HandleMessage_SelectResponseMessage(int* msg)
{
    int* m = msg;
    if (finished || !(inputLockout <= 0.0f)) return false;
    {
        {
            bool bVar2 = offeredReplies.size() > (unsigned)m[1] && !continueWaitsForClick &&
                (*(int*)offeredReplies.VectorAt(m[1]) == -1 ||
                 ((int*)conversation->GetLineLocString(*(unsigned int*)offeredReplies.VectorAt(m[1])).GetText())[5] == 0);
            if (!bVar2) {
                bool ok = QueueReply(m[1]);
                if (ok) {
                    std::wstring* result;
                    GUI::InvokeCallbackMessage cb((ECBase::ECString(m[1], result), *result), L"conversation", L"Conversation.HandleResponseSelection");
                    SendCallback(cb, g_clientExoApp->guiSystem);
                }
                return ok;
            }
        }
    }
    return false;
}
