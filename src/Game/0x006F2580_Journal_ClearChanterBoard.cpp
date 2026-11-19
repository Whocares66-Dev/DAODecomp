struct unk_ptr;

namespace ECBase {
template <class T>
class ECDynArray {
public:
    void DestroyAll(char freeStorage);
};
}

class ChanterBoard {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void Release(int freeMemory);
};

class Stub {
public:
    void* GetAddress_0xC();
};

namespace SmartData {
class Attribute {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    ChanterBoard* Get();
    int pad[3];
};
}

class Journal {
public:
    char pad0[0xe8];
    SmartData::Attribute chanterBoard;
    void ClearChanterBoard();
};

// FUNCTION: 0x006F2580
void Journal::ClearChanterBoard() {
    if (chanterBoard.Get() != 0) {
        ((ECBase::ECDynArray<unk_ptr>*)((Stub*)((char*)chanterBoard.Get() + 0x58))->GetAddress_0xC())->DestroyAll(0);
        ChanterBoard* board = chanterBoard.Get();
        if (board != 0) {
            board->Release(1);
        }
        int* p = (int*)((Stub*)&chanterBoard)->GetAddress_0xC();
        *p = 0;
        chanterBoard.vf9();
    }
}
