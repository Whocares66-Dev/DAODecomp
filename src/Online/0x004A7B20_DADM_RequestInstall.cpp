namespace std {
class wstring {
public:
    ~wstring() throw();
    int unk[5];
};
}

class DADM : public std::wstring {
public:
    void RequestInstall(void* message);
    bool IsOfferKnown(void* a, void* b, void* c);
    void BeginContentEvent(bool installed);
    bool QueueCommand8(int value, void* unused, bool flag);
    void ApplyInstalledContent(bool apply, bool success);
    int pad0[(0x158 - 0x14) / 4];
    char pad1, pad2, pad3;
    bool unk15b;
    bool unk15c;
};

// FUNCTION: 0x004A7B20
void DADM::RequestInstall(void* message)
{
    if (message != 0) {
        bool installed = IsOfferKnown((char*)message + 4, (char*)message + 0x20, (char*)message + 0x3c);
        BeginContentEvent(installed);
        bool ok = QueueCommand8(*(int*)message, this, false);
        if (!ok) {
            ApplyInstalledContent(false, installed);
        }
    }
}
