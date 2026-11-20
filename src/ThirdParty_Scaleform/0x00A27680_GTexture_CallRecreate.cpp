class ChangeHandler {
public:
    virtual void vf00();
    virtual void vf04(int, int);
    virtual bool vf08(int);
};
struct HandlerArray { ChangeHandler** items; unsigned size; };
class GTexture {
public:
    virtual ~GTexture();
    virtual bool InitDynamicTexture(int,int,int,int,int,int) = 0;
    virtual bool InitTexture(void*,int,int) = 0;
    virtual bool InitTextureFromFile(char*,int,int) = 0;
    virtual void Update(int,int,void*,void*) = 0;
    virtual int vf14() = 0;
    int pad4[4];
    bool unk14;
    union { ChangeHandler* handler; HandlerArray* handlers; };
    bool CallRecreate();
};
// FUNCTION: 0x00A27680
bool GTexture::CallRecreate() {
    int value = vf14();
    if (unk14) {
        HandlerArray* array = handlers;
        for (unsigned i = 0; i < array->size; ++i) {
            if (array->items[i]->vf08(value)) return true;
            array = handlers;
        }
    } else if (handler && handler->vf08(value)) {
        return true;
    }
    return false;
}
