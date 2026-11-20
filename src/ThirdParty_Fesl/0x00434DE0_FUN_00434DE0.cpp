namespace DirtySDK { int __cdecl NetConnStatus(int, int, void*, int); }
class FeslConnection {
public:
    virtual void unk00();
    virtual void unk04(int, int);
    void FUN_00433B10(int, int, int, const char*);
};
class FeslStatus {
public:
    int unk0;
    FeslConnection* unk4;
    int unk8, unkC;
    bool unk10;
    void FUN_00434DE0();
};
// Polls connection status and reports connection or error state.
// FUNCTION: 0x00434DE0
void FeslStatus::FUN_00434DE0() {
    if (unk10) {
        unsigned status = DirtySDK::NetConnStatus(0x636f6e6e, 0, 0, 0);
        if (status == 0x2b6f6e6c) {
            unk4->unk04(6, 0);
            return;
        }
        if ((status & 0xff000000) == 0x2d000000) {
            unk4->FUN_00433B10(-201, 2, 5, "");
            unk10 = false;
        }
    }
}
