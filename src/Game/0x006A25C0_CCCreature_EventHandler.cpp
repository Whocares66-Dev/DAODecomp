// Candidate for 0x006A25C0 CCCreature::EventHandler.

class CCArea;

__declspec(align(16)) struct Vec3 {
    float x;
    float y;
    float z;
    float w;
};

class CNetLayer {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual void vf0D();
    virtual void vf0E();
    virtual void vf0F();
    virtual void RemovePlayer(unsigned int id, unsigned int a, int b, int c);
};

class CClientExoApp {
public:
    char pad0[0xC8];
    CNetLayer* netLayer;
    int GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class CDataArrays {
public:
    virtual ~CDataArrays();
    float GetFloat(unsigned int index);
    int GetObject(unsigned int index);
};

class CCObject {
public:
    virtual ~CCObject();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual void vf0D();
    virtual void vf0E();
    virtual void vf0F();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf1A();
    virtual void vf1B();
    virtual void vf1C();
    virtual void vf1D();
    virtual void vf1E();
    virtual void vf1F();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf2A();
    virtual void vf2B();
    virtual void vf2C();
    virtual void vf2D();
    virtual void vf2E();
    virtual void vf2F();
    virtual void vf30();
    virtual void vf31();
    virtual void EventHandler(int event, int a, void* data, int b, int c);
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf3A();
    virtual void vf3B();
    virtual void vf3C();
    virtual void vf3D();
    virtual void SetLocation(void* area, void* pos, int flag);
    CCArea* Area();
};

class CCCreature : public CCObject {
public:
    char pad0[0x7D4 - 4];
    unsigned char charType;   // 0x7D4
    char pad1[0xBDC - 0x7D5];
    int field_BDC;            // 0xBDC
    virtual void EventHandler(int event, int a, void* data, int b, int c);
};

// FUNCTION: 0x006A25C0
void CCCreature::EventHandler(int event, int a, void* data, int b, int c)
{
    if (event == 0x1b) {
        CNetLayer* net = g_clientExoApp->netLayer;
        net->RemovePlayer(field_BDC, 0xf6fb, 1, 1);
        return;
    }
    if (event == 0xb) {
        if (charType == 1) {
            return;
        }
    }
    else if (event == 0x18) {
        CDataArrays* arr = (CDataArrays*)data;
        float x = arr->GetFloat(0);
        float y = arr->GetFloat(1);
        float z = arr->GetFloat(2);
        unsigned int id = arr->GetObject(0);
        CCObject* creature = (CCObject*)g_clientExoApp->GetCreatureById(id);
        CCArea* area = Area();
        if (creature != 0 && area != 0) {
            Vec3 pos;
            pos.x = x;
            pos.y = y;
            pos.z = z;
            creature->SetLocation(area, &pos, 0);
        }
        if (data == 0) {
            return;
        }
        delete arr;
        return;
    }
    CCObject::EventHandler(event, a, data, b, c);
}
