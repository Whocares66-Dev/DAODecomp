// Candidate for 0x007999B0 CCTriggerAudioReverb::ReadFields.

namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

class CResGFF {
public:
    std::wstring ReadFieldCExoString(void* structRef, const char* label, int* success, const std::wstring& def);
    int ReadFieldINT(void* structRef, const char* label, int* success, int defaultValue);
};

class CCTrigger {
public:
    int ReadFields(void* gff, void* gffStruct, int mode);
};

class CCTriggerAudioReverb : public CCTrigger {
public:
    int pad0[0x510 / 4];
    std::wstring reverbString;
    int priority;
    int ReadFields(void* gff, void* gffStruct, int mode);
};

// FUNCTION: 0x007999B0
int CCTriggerAudioReverb::ReadFields(void* gff, void* gffStruct, int mode)
{
    int success;
    {
        std::wstring def(L"");
        this->reverbString = ((CResGFF*)gff)->ReadFieldCExoString(gffStruct, "ReverbPreset", &success, def);
    }
    this->priority = ((CResGFF*)gff)->ReadFieldINT(gffStruct, "Priority", &success, 0);
    return CCTrigger::ReadFields(gff, gffStruct, mode);
}
