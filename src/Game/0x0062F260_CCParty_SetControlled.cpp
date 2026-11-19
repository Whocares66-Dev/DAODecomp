// Candidate for 0x0062F260 CCParty::SetControlled.

class CCPlayer {
public:
    void SetControlled(void* creature);
};

class CClientExoApp {
public:
    int GetObjectById(unsigned int id);
    char pad0[0xd0];
    CCPlayer* player;
    char pad1[0x114 - 0xd4];
    void* gameModeController;
};

extern CClientExoApp* g_clientExoApp;

namespace Messages {
class Message {
public:
    Message();
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
    virtual void vf0C();
    virtual ~Message();
};
void Send(void* msg, void* controller);
}

class FocusCameraOnObject : public Messages::Message {
public:
    FocusCameraOnObject(unsigned int i) : id(i) {}
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
    unsigned int id;
};

class CGameObject {
public:
    virtual ~CGameObject();
    virtual void SetId(unsigned int id);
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
    virtual void* GetItemContainer();
    virtual void vf38();
    virtual void* AsEffectsHolder();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void SaveToStruct(void* saveBlock);
    virtual unsigned char LoadPlacementFromStruct(void* gff4Struct, int b);
    virtual bool ReadFields(void* a1, void* a2, void* a3);
    virtual void GetDebugString(void* outString);
    virtual void vf64();
};

class CCParty : public CGameObject {
public:
    void SetControlled(unsigned int id);
};

// FUNCTION: 0x0062F260
void CCParty::SetControlled(unsigned int id)
{
    CCPlayer* player = g_clientExoApp->player;
    if (player != 0) {
        void* creature = (void*)g_clientExoApp->GetObjectById(id);
        player->SetControlled(creature);
        if (g_clientExoApp != 0) {
            FocusCameraOnObject msg(id);
            void* controller = g_clientExoApp->gameModeController;
            Messages::Send(&msg, controller);
        }
    }
    this->vf64();
}
