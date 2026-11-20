float FUN_00915B20(float value);

struct Run {
    int unk0, unk4;
    float* unk8;
};
struct Info {
    Run run;
    int unkC;
    unsigned unk10;
    float unk14, unk18, unk1C, unk20;
    int unk24;
    char unk28;
};

struct Result;
struct ReleaseTable {
    void (__fastcall *unk0)(Result*, int);
    void (__fastcall *release)(Result*, int);
};
struct Result {
    int unk4;
    ReleaseTable* unk8;
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual bool v3(Info*);
};
struct Interface {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual Result* v3(int);
};
struct Returned {
    int pad0[4];
    Interface iface;
};
class GFxEditTextCharacter {
public:
    virtual void v0();  virtual void v1();  virtual void v2();  virtual void v3();
    virtual void v4();  virtual void v5();  virtual void v6();  virtual void v7();
    virtual void v8();  virtual void v9();  virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual Returned* v16();
    class TextDocumentListener {
    public:
        bool FUN_009208F0(int, Info*);
    };
};

// Converts text dimensions from twips to pixels and forwards the event to the listener.
// FUNCTION: 0x009208F0
bool GFxEditTextCharacter::TextDocumentListener::FUN_009208F0(int, Info* p)
{
    GFxEditTextCharacter* owner = (GFxEditTextCharacter*)((char*)this - 0xd4);
    Returned* returned = owner->v16();
    Interface* iface = (Interface*)((char*)returned + 16);
    Result* r = iface->v3(3);
    if (r) {
        Info copy;
        copy.unk18 = FUN_00915B20(p->unk18);
        copy.unk20 = FUN_00915B20(p->unk20);
        copy.unkC = p->unkC;
        copy.unk1C = FUN_00915B20(p->unk1C);
        Run run = p->run;
        unsigned count = p->unk10;
        copy.run.unk8 = run.unk8;
        copy.unk10 = count;
        copy.run.unk0 = run.unk0;
        copy.run.unk4 = run.unk4;
        copy.unk24 = p->unk24;
        copy.unk14 = FUN_00915B20(p->unk14);
        copy.unk28 = p->unk28;

        unsigned i = 0;
        if (count > 0) {
            do {
                float* v = &p->run.unk8[i];
                *v = FUN_00915B20(*v);
                ++i;
            } while (i < copy.unk10);
        }

        if (r->v3(&copy)) {
            p->unk24 = copy.unk24;
            p->unk28 = copy.unk28;
            r->unk8->release(r, 0);
            return true;
        }
        r->unk8->release(r, 0);
    }
    return false;
}
