struct Txn {
    int pad[6];
    int signature;
    void Init();
    void AddTxn(const char*, char*);
    void AddChunk(const char*, int);
};

struct Builder {
    void FUN_00425F90(Txn*, int, unsigned, const char*);
    void FUN_004260E0(Txn*, int, unsigned, const char*);
};

extern char* DAT_00BF1634;

// FUNCTION: 0x004260E0
void Builder::FUN_004260E0(Txn* txn, int arg2, unsigned arg3, const char* arg4) {
    char* global = DAT_00BF1634;
    txn->Init();
    txn->signature = 0x61636869;
    txn->AddTxn("TXN", global);
    this->FUN_00425F90(txn, arg2, arg3, "names");
    txn->AddChunk("chunkSize", (int)arg4);
}
