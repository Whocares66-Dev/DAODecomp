namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

namespace Gff4 {
class BlockRef {
public:
    std::wstring GetStringById(unsigned int id, const std::wstring& defaultValue);
};
}

class CCTrigger {
public:
    bool LoadFromStruct(void* saveStruct);
};

class CCTriggerAudioReverb : public CCTrigger {
public:
    int pad0[0x510 / 4];
    std::wstring reverbString;
    int priority;
    int LoadFromStruct(void* blockRef);
};

// FUNCTION: 0x0079A9D0
int CCTriggerAudioReverb::LoadFromStruct(void* blockRef)
{
    if (*(int*)blockRef != 0) {
        CCTrigger::LoadFromStruct(blockRef);
        std::wstring def(L"");
        this->reverbString = ((Gff4::BlockRef*)blockRef)->GetStringById(0x3eec, def);
        return 1;
    }
    return 0;
}
