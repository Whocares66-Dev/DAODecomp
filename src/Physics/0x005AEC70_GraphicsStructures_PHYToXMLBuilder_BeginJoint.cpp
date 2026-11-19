namespace GraphicsStructures {
struct NodeVec {
    unsigned f0;
    unsigned f4;
    unsigned f8;
};
class PHYToXMLBuilder {
public:
    char pad0[4];
    void* obj4;
    NodeVec nodes8;
    int unk14;
    int unk18;
    int unk1C;
    bool CreateElement(void* document, void* parent, void* name, void** outElement);
    void PushNode(void* element);
    void BeginJoint();
};
}

extern void* DAT_00bf941c;
void __cdecl _invalid_parameter_noinfo();

// FUNCTION: 0x005AEC70
void GraphicsStructures::PHYToXMLBuilder::BeginJoint()
{
    GraphicsStructures::NodeVec* p = &nodes8;
    unk1C = -1;
    unsigned ebx = p->f8;
    if (p->f4 > ebx) {
        _invalid_parameter_noinfo();
    }
    GraphicsStructures::NodeVec* v = p;
    volatile unsigned local4 = ebx;
    if (ebx <= p->f4) {
        _invalid_parameter_noinfo();
    }
    p = (GraphicsStructures::NodeVec*)(ebx - 4);
    if (!((unsigned)p < v->f8)) {
        _invalid_parameter_noinfo();
    }
    void* local8;
    CreateElement(obj4, *(void**)p, DAT_00bf941c, &local8);
    void* element = local8;
    PushNode(element);
    typedef void (__stdcall *Fn)(void*);
    void** vt = *(void***)element;
    Fn fn = (Fn)vt[2];
    fn(element);
}
