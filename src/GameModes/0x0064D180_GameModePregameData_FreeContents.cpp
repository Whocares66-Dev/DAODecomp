// Candidate for 0x0064D180 GameModePregameData::FreeContents.

class ECMemory {
public:
    static void operator_delete(void* p);
};

class PopupData {
public:
    ~PopupData();
};

class GameModeData {
public:
    virtual void FreeContents();
    virtual ~GameModeData();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
};

class GameModePregameData : public GameModeData {
public:
    int unk4;
    PopupData* popup;   // +0x8
    virtual void FreeContents();
    virtual void vf18();
};

// FUNCTION: 0x0064D180
void GameModePregameData::FreeContents()
{
    PopupData* p = popup;
    if (p != 0) {
        p->~PopupData();
        ECMemory::operator_delete(p);
        popup = 0;
    }
}
