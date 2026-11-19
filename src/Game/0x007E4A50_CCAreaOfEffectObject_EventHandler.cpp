class SEffectsHolder {
public:
    void RemoveEffectById(int effectId);
};

class CClientExoApp {
public:
    unsigned int GetAreaById(unsigned int id);
    int GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class CCObject {
public:
    void EventHandler(int eventId, void* a, void* b, void* c, void* d);
};

class CCAreaOfEffectObject : public CCObject {
public:
    int pad0[0x118 / 4];
    unsigned int areaId;
    char pad1[0x2bd - 0x11c];
    unsigned char flag2bd;
    char pad2[0x49c - 0x2be];
    int effectId;
    void EventHandler(int eventId, void* a, void* b, void* c, void* d);
};

// FUNCTION: 0x007E4A50
void CCAreaOfEffectObject::EventHandler(int eventId, void* a, void* b, void* c, void* d)
{
    if (eventId == 0xb && this->effectId >= 0) {
        unsigned int id = this->areaId;
        void* area = (void*)g_clientExoApp->GetAreaById(id);
        this->flag2bd = 0;
        if (area != 0) {
            ((SEffectsHolder*)((char*)area + 0xcc))->RemoveEffectById(this->effectId);
            return;
        }
        void* obj = (void*)g_clientExoApp->GetObjectById(id);
        if (obj != 0) {
            ((SEffectsHolder*)((char*)obj + 0x70))->RemoveEffectById(this->effectId);
            return;
        }
    }
    ((CCObject*)this)->EventHandler(eventId, a, b, c, d);
}
