namespace std {
class wstring {
public:
    int pad0[5];
    int length;
    int pad1[1];
    wstring& operator=(const wstring& other);
};
}

class ECLog {
public:
    void OpenLogFile();
    void SetLogFile(void* name, unsigned char mode, unsigned int codePage);
    std::wstring logName;
    char pad0[0x40 - sizeof(std::wstring)];
    unsigned int entryLimit;
    unsigned char unk44;
    unsigned char mode;
};

// FUNCTION: 0x004BF960
void ECLog::SetLogFile(void* name, unsigned char mode, unsigned int codePage)
{
    std::wstring* n = (std::wstring*)name;
    if ((unsigned int)n->length > 0 && mode > 0) {
        this->mode = mode;
        this->unk44 = 0;
        if (codePage > 0) {
            this->entryLimit = codePage;
        }
        logName.operator=(*n);
        OpenLogFile();
    }
}
