namespace SmartData {
class SmartObject {
public:
    virtual ~SmartObject();
};
class Attribute {
public:
    Attribute(void* value);
    ~Attribute();
    unsigned int Get();
};
}

__forceinline void* operator new(unsigned int, void* p) { return p; }

class CClientExoApp {
public:
    char pad0[0x158];
    void* guiSystem;  // +0x158
    void* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

namespace GUI {
// keeps its own GUIPaperdoll: C2620 member 'GUI::GUIPaperdoll::attr' of union 'GUI::GUIPaperdoll::<unnamed-tag>' has user-defined constructor or non-trivial default constructor
class GUIPaperdoll : public SmartData::SmartObject {
public:
    void Refresh(void* creature, bool a, bool b);
    bool HandleMessage_EquipmentChangedMessage(void* msg);
};
}

// FUNCTION: 0x007B8880
bool GUI::GUIPaperdoll::HandleMessage_EquipmentChangedMessage(void* msg)
{
    int owned = 0;
    volatile int local = 0;
    int raw[4];
    void* gui = (*(CClientExoApp* volatile*)&g_clientExoApp)->guiSystem;
    SmartData::Attribute* attr;
    if (gui != 0) {
        attr = (SmartData::Attribute*)((char*)gui + 0x15c);
    } else {
        local = 0xffffffff;
        attr = new (raw) SmartData::Attribute((void*)&local);
        owned = 1;
    }
    unsigned int id = attr->Get();
    if (owned & 1) {
        ((SmartData::Attribute*)raw)->SmartData::Attribute::~Attribute();
    }
    void* creature = g_clientExoApp->GetCreatureById(id);
    if (creature != 0) {
        Refresh(creature, false, false);
    }
    return true;
}
