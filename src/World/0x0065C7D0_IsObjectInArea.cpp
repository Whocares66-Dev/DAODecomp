// Candidate for 0x0065C7D0 IsObjectInArea. Check: python tools/daocheck.py <this file>

class CGameObject;
class CAreaComponent;

class CClientExoApp {
public:
    CGameObject* GetGameObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class CAreaComponent {
public:
    virtual void* unkSlot0();
    virtual void* unkSlot1();
    virtual void* unkSlot2();
    virtual void* unkSlot3();
    virtual void* unkSlot4();
    virtual void* unkSlot5();
    virtual void* unkSlot6();
    virtual void* unkSlot7();
    virtual void* unkSlot8();
    virtual void* unkSlot9();
    virtual void* unkSlot10();
    virtual void* unkSlot11();
    virtual void* unkSlot12();
    virtual void* unkSlot13();
    virtual void* unkSlot14();
    virtual void* unkSlot15();
    virtual void* unkSlot16();
    virtual void* unkSlot17();
    virtual void* unkSlot18();
    virtual void* unkSlot19();
    virtual void* unkSlot20();
    virtual void* unkSlot21();
    virtual void* unkSlot22();
    virtual void* unkSlot23();
    virtual void* unkSlot24();
    virtual void* unkSlot25();
    virtual void* unkSlot26();
    virtual void* unkSlot27();
    virtual void* unkSlot28();
    virtual void* unkSlot29();
    virtual void* unkSlot30();
    virtual void* unkSlot31();
    virtual void* unkSlot32();
    virtual void* unkSlot33();
    virtual void* unkSlot34();
    virtual void* unkSlot35();
    virtual void* unkSlot36();
    virtual void* unkSlot37();
    virtual void* unkSlot38();
    virtual void* unkSlot39();
    virtual void* GetArea();
};

class CGameObject {
public:
    virtual void* unkSlot0();
    virtual void* unkSlot1();
    virtual void* GetSlot2();
    virtual void* unkSlot3();
    virtual void* unkSlot4();
    virtual void* unkSlot5();
    virtual CAreaComponent* GetComponent();
};

// FUNCTION: 0x0065C7D0
bool __stdcall IsObjectInArea(unsigned int objectId, void* area)
{
    CGameObject* obj = g_clientExoApp->GetGameObjectById(objectId);
    bool result = false;
    if (obj != 0) {
        CAreaComponent* comp = obj->GetComponent();
        if (comp != 0)
            result = comp->GetArea() == area;
        else
            result = obj->GetSlot2() == area;
    }
    return result;
}
