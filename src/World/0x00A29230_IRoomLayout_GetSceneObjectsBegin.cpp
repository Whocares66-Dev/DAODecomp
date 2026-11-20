#include <vector>
void __cdecl _invalid_parameter_noinfo();

class IRoomLayout {
public:
    virtual void vf00();
    virtual void vf04();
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
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual bool vf70();
    virtual bool vf74();
    int pad0[0x2A4 / 4];
    int proxy;      // +0x2A8: std::vector<void*> sceneObjects starts here (container proxy)
    void** first;   // +0x2AC
    void** last;    // +0x2B0
    void** end;     // +0x2B4
    void* GetSceneObjectsBegin();
};

static __forceinline unsigned Count(void** f, void** l) {
    return f == 0 ? 0 : (unsigned)(l - f);
}

static __forceinline void** Deref(IRoomLayout* self, void** p) {
    if (Count(p, self->last) != 0) {
        if (p > self->last) _invalid_parameter_noinfo();
        if (p >= self->last) _invalid_parameter_noinfo();
        return p;
    }
    return 0;
}

// FUNCTION: 0x00A29230
void* IRoomLayout::GetSceneObjectsBegin() {
    if (!((std::vector<void*>*)&proxy)->empty()) {
        return Deref(this, first);
    }
    return 0;
}
