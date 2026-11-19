struct Vector3;

class Stub {
public:
    void FreeBuffer_0xC();
};

struct VisualEffectParams {
    int row;
    int owner;
    float scale;
    void* tint;
    VisualEffectParams() : row(0), owner(-1), scale(1.0f), tint(0) {}
    ~VisualEffectParams() { ((Stub*)this)->FreeBuffer_0xC(); }
};

class CDataArrays {
public:
    char pad0[0x74];
    int unk74;
    Vector3* GetVector(unsigned int index);
};

class CGameEffect {
public:
    void GetVisualParams(void* effect, VisualEffectParams* p, void** out);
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
    virtual int CreateVisual(void* request, int a, int b, int c, int d);
};

class CCArea : public CGameObject {
public:
    int CreateVisualForEffect(void* effect);
};

// FUNCTION: 0x0067AB40
int CCArea::CreateVisualForEffect(void* effect)
{
    VisualEffectParams p;
    void* obj = effect;
    ((CGameEffect*)this)->GetVisualParams(obj, &p, &effect);
    int h = ((CDataArrays*)obj)->unk74;
    return CreateVisual(&p, h, (int)effect, (int)((CDataArrays*)obj)->GetVector(0), (int)((CDataArrays*)obj)->GetVector(1));
}
