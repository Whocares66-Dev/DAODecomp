namespace GraphicsStructures {

class ParticleModel {
public:
    virtual void vslot0();
    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual void vslot6();
    virtual void vslot7();
    virtual void vslot8();
    virtual void vslot9();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual void vslot15();
    virtual void vslot16();
    virtual void vslot17();
    virtual void vslot18();
    virtual void vslot19();
    virtual void vslot20();
    virtual void vslot21();
    virtual void vslot22();
    virtual void vslot23();
    virtual void vslot24();
    virtual void vslot25();
    virtual void vslot26();
    virtual void vslot27();
    virtual void vslot28();
    virtual void vslot29();
    virtual void vslot30();
    virtual void vslot31();
    virtual void vslot32();
    virtual void vslot33();
    virtual void vslot34();
    virtual void vslot35();
    virtual void vslot36();
    virtual void vslot37();
    virtual void vslot38();
    virtual void vslot39();
    virtual void vslot40();
    virtual void vslot41();
    virtual void vslot42();
    virtual void vslot43();
    virtual void vslot44();
    virtual void vslot45();
    virtual void vslot46();
    virtual void vslot47();
    virtual void vslot48();
    virtual void vslot49();
    virtual void vslot50();
    virtual void vslot51();
    virtual void vslot52();
    virtual void vslot53();
    virtual void vslot54();
    virtual void vslot55();
    virtual void vslot56();
    virtual void vslot57();
    virtual void vslot58();
    virtual void vslot59();
    virtual void vslot60();
    virtual void vslot61();
    virtual void vslot62();
    virtual void vslot63();
    virtual void vslot64();
    virtual void vslot65();
    virtual void vslot66();
    virtual void vslot67();
    virtual void vslot68();
    virtual void vslot69();
    virtual void vslot70();
    virtual void vslot71();
    virtual void vslot72();
    virtual void vslot73();
    virtual void vslot74();
    virtual void vslot75();
    virtual void vslot76();
    virtual void vslot77();
    virtual void vslot78();
    virtual void vslot79();
    virtual void vslot80();
    virtual void vslot81();
    virtual void vslot82();
    virtual void vslot83();
    virtual void vslot84();
    virtual void vslot85();
    virtual void vslot86();
    virtual void vslot87();
    virtual void vslot88();
    virtual void CollectResourceFootprint(void* context);
};

class ObjectNodeEmitterBlueprint {
public:
    char pad0[0x2C0];
    ParticleModel* meshParticleModel;

    void CollectResourceFootprint(void* context);
};

class EmitterContext {
public:
    int pad0[9];
    int field24;
};

}

// FUNCTION: 0x005603B0
void GraphicsStructures::ObjectNodeEmitterBlueprint::CollectResourceFootprint(void* context)
{
    EmitterContext* ctx = (EmitterContext*)context;
    int saved = ctx->field24;
    ctx->field24 = 4;
    if (meshParticleModel) {
        meshParticleModel->CollectResourceFootprint(context);
    }
    ctx->field24 = saved;
}
