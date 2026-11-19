namespace std {
class wstring {
public:
    int unk[5];
};
}

class DADM : public std::wstring {
public:
    void SetBusy();
    void ClearBusy(int unused);
    bool QueueCommand10(int value, int unused);
    void RequestDownloadOf(void* message);
    int unk14;
};

__declspec(noinline) void DADM::SetBusy()
{
    unk14 = 1;
}

// FUNCTION: 0x004A7AF0
void DADM::RequestDownloadOf(void* message)
{
    if (message) {
        SetBusy();
        bool ok = QueueCommand10(*(int*)message, (int)this);
        if (!ok) {
            ClearBusy(0);
        }
    }
}
