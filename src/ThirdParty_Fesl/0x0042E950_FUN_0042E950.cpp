struct FeslTxn
{
    int pad0[6];
    int unk18;
    void Init();
    void SetTxn(const char*, int);
};
struct FeslWrapper
{
    void Build(FeslTxn*, int, int, int, int, int, int, int, int, int, int, int, int);
    void Forward(FeslTxn*, int, int, int, int, int, int, int, int, int, int, int, int);
};
extern int DAT_00BF15D4;

// FUNCTION: 0x0042E950
void FeslWrapper::Build(FeslTxn* txn, int a1, int a2, int a3, int a4, int a5,
                       int a6, int a7, int a8, int a9, int a10, int a11, int a12)
{
    int value = DAT_00BF15D4;
    txn->Init();
    txn->unk18 = 0x61636374;
    txn->SetTxn("TXN", value);
    Forward(txn, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12);
}
