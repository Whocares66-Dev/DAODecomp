class GRefCountBaseImpl {
public:
    GRefCountBaseImpl();
    virtual ~GRefCountBaseImpl() throw();
    bool SetRefCountMode(unsigned int) throw();
    int unk4, unk8, unkC;
};
struct RefObject;
struct RefOps {
    void (__thiscall *addRef)(RefObject*) throw();
    void (__fastcall *release)(RefObject*, int) throw();
};
struct RefObject { int unk0, unk4; RefOps* ops; };
class GFxMovieDefBindStates : public GRefCountBaseImpl {
public:
    RefObject *unk10, *unk14, *unk18, *unk1C, *unk20, *unk24, *unk28, *unk2C;
    GFxMovieDefBindStates(const GFxMovieDefBindStates&) throw();
};
// Copies the binding state pointers and adjusts their reference counts.
// FUNCTION: 0x0091DF20
GFxMovieDefBindStates::GFxMovieDefBindStates(const GFxMovieDefBindStates& other) throw() {
    *(RefObject* volatile*)&unk10 = 0; *(RefObject* volatile*)&unk14 = 0; *(RefObject* volatile*)&unk18 = 0; *(RefObject* volatile*)&unk1C = 0; *(RefObject* volatile*)&unk20 = 0; *(RefObject* volatile*)&unk24 = 0; *(RefObject* volatile*)&unk28 = 0; *(RefObject* volatile*)&unk2C = 0;
    SetRefCountMode(1);
#define COPY(x) { RefObject* p = other.x; if (p) p->ops->addRef(p); } if (x) x->ops->release(x, 0); x = other.x;
    COPY(unk10) COPY(unk14) COPY(unk18) COPY(unk1C) COPY(unk24) COPY(unk20) COPY(unk28) COPY(unk2C)
#undef COPY
}








