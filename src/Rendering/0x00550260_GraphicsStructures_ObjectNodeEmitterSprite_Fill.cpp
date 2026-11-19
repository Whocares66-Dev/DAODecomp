namespace GraphicsStructures {

class ObjectNodeEmitter {
public:
    virtual ~ObjectNodeEmitter();
private:
    int pad0[(0x180 - 0x4) / 4];
public:
    void FillSplats();
};

class ObjectNodeEmitterSprite : public ObjectNodeEmitter {
public:
    virtual ~ObjectNodeEmitterSprite();
    void Fill();
private:
    int pad1[(0x4e0 - 0x180) / 4];
    float unk4E0;
    int pad2[(0x50c - 0x4e4) / 4];
    unsigned char unk50c;
    char pad3[3];
    int unk510;
};

}

// FUNCTION: 0x00550260
void GraphicsStructures::ObjectNodeEmitterSprite::Fill()
{
    unk50c = 0;
    FillSplats();
    float zero = 0.0f;
    if (unk4E0 > zero) {
        if (unk510 == 0) {
            void** vt = *(void***)this;
            ((void (__thiscall*)(void*))vt[44])(this);
            return;
        }
        if (unk510 == 1) {
            void** vt = *(void***)this;
            ((void (__thiscall*)(void*))vt[45])(this);
            return;
        }
    }
}
