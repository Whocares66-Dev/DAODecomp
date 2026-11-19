namespace std {
class wstring {
public:
    int ptr;
    unsigned int size;
    unsigned int capacity;
    wchar_t buf[8];
    wstring();
    ~wstring();
    wstring &operator=(const wstring &other);
};
}

class OwnerObj {
public:
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual int Poll();
};

class CDataArrays {
public:
    std::wstring *GetString(unsigned int index);
    int GetInteger(unsigned int index);
};

struct SubAction {
    int pad0[7];
    CDataArrays *arrays;
};

class CSSubActionHandler {
public:
    int SpeakString(void *subAction, void *owner);
};

// FUNCTION: 0x007A1FC0
int CSSubActionHandler::SpeakString(void *subAction, void *owner)
{
    std::wstring text;
    SubAction *sa = (SubAction *)subAction;
    CDataArrays *arrays = sa->arrays;
    text = *arrays->GetString(0);
    arrays->GetInteger(0);
    int r = ((OwnerObj *)owner)->Poll();
    if (r == 0) {
        return -1;
    }
    return 1;
}
