class ScriptVariableTable {
public:
    int ForScript_GetLocalInt(void* key);
    void ForScript_SetLocalInt(void* key, int value, int create, bool flag);
};

class GameObject {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual int GetScriptHost();
};

class CClientExoApp {
public:
    unsigned int GetGameObjectById(int id);
};

extern CClientExoApp* g_clientExoApp;

class Conversation {
public:
    struct Participant {
        int unk0;
        unsigned char state;
        unsigned char flag5;
        char pad2[2];
        int unk8;
        float unkC;
        int unk10;
    };
    void* FindParticipant(int participantId);
    bool ReleaseParticipant(unsigned int objectId);
    static void __cdecl ReleaseObjectFromSceneByObjectId(int objectId);
};

// FUNCTION: 0x007F0790
bool Conversation::ReleaseParticipant(unsigned int objectId)
{
    Participant* p = (Participant*)FindParticipant(objectId);
    if (p != 0 && p->state == 1) {
        GameObject* obj = (GameObject*)g_clientExoApp->GetGameObjectById(objectId);
        if (obj != 0) {
            int host = obj->GetScriptHost();
            if (host != 0 && p->unk10 > 0) {
                ScriptVariableTable* sb = (ScriptVariableTable*)(host + 0x2e0);
                if (sb != 0) {
                    int key[2];
                    key[0] = 0;
                    key[1] = 1;
                    int v = sb->ForScript_GetLocalInt(key);
                    key[0] = 0;
                    key[1] = 1;
                    sb->ForScript_SetLocalInt(key, v | 1, 1, true);
                    key[0] = 0;
                    key[1] = 3;
                    sb->ForScript_SetLocalInt(key, p->unk10, 1, true);
                }
            }
        }
        ReleaseObjectFromSceneByObjectId(objectId);
        p->unkC = 0.0f;
        p->unk8 = -1;
        p->unk10 = -1;
        p->state = 0;
        p->flag5 = 1;
        return true;
    }
    return false;
}
