class CCObject;

class CClientExoApp {
public:
    int GetCreatureById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

class CDataArrays {
public:
    CDataArrays();
    virtual ~CDataArrays();
    virtual bool Equals(const void* other);
    virtual bool NotEquals(unsigned int arg);
    int unk4[7];
    void SetObject(int a, void* b);
};

class CCObject {
public:
    void QueuePlayerCommand(int a, int b, int c);
};

class Orders {
public:
    static void OrderReceived(CCObject* param_1, unsigned param_2);
    static void __stdcall Attack(int targetId, void* target);
};

// FUNCTION: 0x007F6410
void __stdcall Orders::Attack(int targetId, void* target)
{
    CCObject* obj = (CCObject*)g_clientExoApp->GetCreatureById(targetId);
    if (obj != 0) {
        CDataArrays* arr = new CDataArrays();
        arr->SetObject(0, target);
        obj->QueuePlayerCommand(1, (int)arr, 1);
        Orders::OrderReceived(obj, (unsigned)target);
    }
}
