// Candidate for 0x00844FB0 TexManager::TextureManager::SetNextTextureSize.

namespace D3DDriver {

class D3DGraphicsDriver {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void SetNextTextureSize(int width, int height);
};

class D3DGraphicsDriverManager {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual D3DGraphicsDriver* GetDriver();
    static D3DGraphicsDriverManager* Get();
};

}

namespace TexManager {

class TextureManager {
public:
    void SetNextTextureSize(int width, int height);
};

}

// FUNCTION: 0x00844FB0
void TexManager::TextureManager::SetNextTextureSize(int width, int height)
{
    D3DDriver::D3DGraphicsDriverManager* mgr = D3DDriver::D3DGraphicsDriverManager::Get();
    D3DDriver::D3DGraphicsDriver* drv = mgr->GetDriver();
    if (drv != 0) {
        drv->SetNextTextureSize(width, height);
    }
}
