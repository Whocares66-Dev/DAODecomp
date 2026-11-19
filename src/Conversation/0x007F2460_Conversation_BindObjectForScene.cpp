// Candidate for 0x007F2460 Conversation::BindObjectForScene.

class CCCreature;
class CCObject;
class CCModule;
class CScriptEvent;
class CAppearance;
class LookAt;
class AIMaster;
class ModelObject;
class ModelNode;
class Anim;
class AnimHolder;

class SmartData {
public:
    class Attribute {
    public:
        unsigned int Get();
    };
};

class CClientExoApp {
public:
    CCModule* GetModule();
    int pad0[0x1ac / 4];
    AIMaster* aiMaster;
};

extern CClientExoApp* g_clientExoApp;

class CCModule {
public:
    char pad0[4];
    SmartData::Attribute attr;
};

class AIMaster {
public:
    void DeliverNow(unsigned int a, unsigned int b, int c, CScriptEvent* d);
};

class CDataArrays {
public:
    char pad0[0x20];
    void SetObject(int index, unsigned int value);
};

class CScriptEvent : public CDataArrays {
public:
    CScriptEvent();
    int type;
    unsigned int creator;
    unsigned int target;
    char pad1[0x50 - 0x2c];
};

class __declspec(align(16)) CAppearance {
public:
    CAppearance();
    ~CAppearance();
    char pad[0x1e8];
    void CopyFrom(const void* src);
    int IsDifferentFrom(const void* other);
};

class ModelNode {
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf0A(); virtual void vf0B();
    virtual void vf0C(); virtual void vf0D(); virtual void vf0E(); virtual void vf0F();
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13();
    virtual void vf14(); virtual void vf15(); virtual void vf16(); virtual void vf17();
    virtual void vf18();
};

class ModelObject {
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf0A(); virtual void vf0B();
    virtual void vf0C(); virtual void vf0D(); virtual void vf0E(); virtual void vf0F();
    virtual void vf10(); virtual void vf11(); virtual void vf12();
    virtual ModelNode* vf13();
};

class Anim {
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf0A(); virtual void vf0B();
    virtual void vf0C(); virtual void vf0D(); virtual void vf0E(); virtual void vf0F();
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13();
    virtual void vf14(); virtual void vf15(); virtual void vf16(); virtual void vf17();
    virtual void vf18(); virtual void vf19();
    virtual void vf1A();
};

class AnimHolder {
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf0A(); virtual void vf0B();
    virtual void vf0C(); virtual void vf0D(); virtual void vf0E(); virtual void vf0F();
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13();
    virtual void vf14(); virtual void vf15(); virtual void vf16(); virtual void vf17();
    virtual Anim* GetAnimation();
};

class CCObject {
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual CCCreature* vf04();
    virtual void vf05(); virtual void vf06(); virtual void vf07(); virtual void vf08();
    virtual CCObject* vf09();
    virtual void vf0A(); virtual void vf0B(); virtual void vf0C(); virtual void vf0D();
    virtual void vf0E(); virtual void vf0F(); virtual void vf10(); virtual void vf11();
    virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf1A(); virtual void vf1B(); virtual void vf1C(); virtual void vf1D();
    virtual void vf1E(); virtual void vf1F(); virtual void vf20(); virtual void vf21();
    virtual void vf22(); virtual void vf23(); virtual void vf24(); virtual void vf25();
    virtual void vf26(); virtual void vf27(); virtual void vf28(); virtual void vf29();
    virtual void vf2A(); virtual void vf2B(); virtual void vf2C(); virtual void vf2D();
    virtual void vf2E(); virtual void vf2F(); virtual void vf30(); virtual void vf31();
    virtual void vf32(); virtual void vf33(); virtual void vf34(); virtual void vf35();
    virtual void vf36(); virtual void vf37(); virtual void vf38(); virtual void vf39();
    virtual void vf3A(); virtual void vf3B(); virtual void vf3C(); virtual void vf3D();
    virtual void vf3E(); virtual void vf3F(); virtual void vf40(); virtual void vf41();
    virtual void vf42(); virtual void vf43(); virtual void vf44(); virtual void vf45();
    virtual void vf46(); virtual void vf47(); virtual void vf48(); virtual void vf49();
    virtual void vf4A(); virtual void vf4B(); virtual void vf4C(); virtual void vf4D();
    virtual void vf4E();
    virtual void vf4F(bool visible);
    virtual void vf50(bool active);
    void SaveLodState();
    ModelObject* GetModelObject();
    void ForScript_ClearAllCommands(bool a, bool b);
};

class LookAt {
public:
    void ResetToNeutral();
    void ClearEyeOffsetRotation();
    char pad0[0x16c];
    bool enabled;
};

class MovementController {
public:
    void HardStop();
    char pad0[0x75];
    bool enabled;
};

class CCCreature : public CCObject {
public:
    SmartData::Attribute attr;          // +4
    char pad1[0x70 - 5];
    AnimHolder animHolder;              // +0x70
    char pad2[0x768 - 0x74];
    LookAt* lookAt;                     // +0x768
    LookAt* GetLookAt();
    char pad3[0x7b0 - 0x76c];
    void* appearance;                   // +0x7b0
    char pad4[0xa30 - 0x7b4];
    MovementController movementController;  // +0xa30
    void DestroyPhysicsController();
    void StopAllSounds();
    void SnapshotAppearance();
    void HandleEquipAnimationEvent(unsigned int eventId);
    void SetCombatTrees(bool on);
    void SetAppearance(int a, int b, int c, int d);
};

class Conversation {
public:
    static void BindObjectForScene(CCObject* object);
};

// FUNCTION: 0x007F2460
void Conversation::BindObjectForScene(CCObject* object)
{
    if (object != 0) {
        object->vf50(true);
        object->vf4F(true);
        object->SaveLodState();
        CCCreature* creature = object->vf04();
        CCObject* other = object->vf09();
        if (creature != 0) {
            CClientExoApp* app = g_clientExoApp;
            if (app != 0) {
                CCModule* module = app->GetModule();
                if (module != 0) {
                    CScriptEvent* ev = new CScriptEvent();
                    ev->type = 0x56;
                    ev->creator = creature->attr.Get();
                    ev->SetObject(0, creature->attr.Get());
                    SmartData::Attribute* ma = &module->attr;
                    ev->target = ma->Get();
                    unsigned int b = ma->Get();
                    unsigned int c = creature->attr.Get();
                    AIMaster* ai = app->aiMaster;
                    ai->DeliverNow(c, b, 10, ev);
                }
            }
            creature->movementController.HardStop();
            creature->movementController.enabled = false;
            creature->GetLookAt()->ResetToNeutral();
            creature->GetLookAt()->ClearEyeOffsetRotation();
            creature->GetLookAt()->enabled = false;
            creature->DestroyPhysicsController();
            creature->ForScript_ClearAllCommands(true, false);
            Anim* anim = creature->animHolder.GetAnimation();
            if (anim != 0) {
                anim->vf1A();
            }
            creature->StopAllSounds();
            CAppearance saved;
            {
                void* ap = creature->appearance;
                saved.CopyFrom(ap);
            }
            creature->HandleEquipAnimationEvent(5);
            creature->HandleEquipAnimationEvent(6);
            creature->SetCombatTrees(false);
            {
                void* ap = creature->appearance;
                if (saved.IsDifferentFrom(ap)) {
                    void* ap2 = creature->appearance;
                    creature->SetAppearance((int)ap2, 0, 1, 0);
                }
            }
            creature->SnapshotAppearance();
        }
        if (other != 0) {
            ModelObject* m = other->GetModelObject();
            ModelNode* n = m->vf13();
            n->vf18();
            other->ForScript_ClearAllCommands(true, false);
        }
    }
}
