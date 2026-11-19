// Candidate for 0x005D59B0 CClientExoApp::GetSoundObjectById.

class CGameObjectArray {
public:
    bool GetGameObject(unsigned int id, int* out);
};

class SoundGameObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void* vf40();
    char pad0[0x10];
    unsigned char kind14;
};

extern unsigned char DAT_00B59404;
extern unsigned char DAT_00B59409;

class CClientExoApp {
public:
    char pad0[0xcc];
    CGameObjectArray* stubObject;

    void* GetSoundObjectById(unsigned int id);
};

// FUNCTION: 0x005D59B0
void* CClientExoApp::GetSoundObjectById(unsigned int id)
{
    SoundGameObject* obj = 0;
    unsigned char r = stubObject->GetGameObject(id, (int*)&obj);
    if (r == DAT_00B59409 && obj != 0 && obj->kind14 == DAT_00B59404) {
        return obj->vf40();
    }
    return 0;
}
