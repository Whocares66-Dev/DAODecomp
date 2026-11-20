struct Receiver {
    int pad0[6];
    int unk18;
    void FUN_0041FE20();
    void FUN_00424690(const char*, const char*);
};

extern const char* DAT_00BF185C;
extern const char DAT_00AE31D8[];
extern const char DAT_00AE2EF0[];
extern const char DAT_00AE3AEC[];
extern const char DAT_00AE3AE4[];
extern const char DAT_00ADFF52[];

// Forwards a transaction and its reason/message fields to the receiver.
// FUNCTION: 0x004272A0
void __stdcall FUN_004272A0(Receiver* receiver, int reasonCode, const char* message)
{
    const char* txnValue = DAT_00BF185C;
    receiver->FUN_0041FE20();
    receiver->unk18 = 0x66737973;
    receiver->FUN_00424690(DAT_00AE31D8, txnValue);
    const char* reason = reasonCode != 5 ? DAT_00ADFF52 : DAT_00AE3AEC;
    receiver->FUN_00424690(DAT_00AE2EF0, reason);
    receiver->FUN_00424690(DAT_00AE3AE4, message);
}
