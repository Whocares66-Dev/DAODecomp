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
    bool CreateElement(void* document, void* parent, void* name, void** outElement);
    void PushNode(void* element);
    void BeginShape();
};
}

extern void* DAT_00bf93a8;
void __cdecl _invalid_parameter_noinfo();

// FUNCTION: 0x005AEBE0
void GraphicsStructures::PHYToXMLBuilder::BeginShape()
{
    GraphicsStructures::NodeVec* p = &nodes8;
    unk18 = -1;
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
    CreateElement(obj4, *(void**)p, DAT_00bf93a8, &local8);
    void* element = local8;
    PushNode(element);
    typedef void (__stdcall *Fn)(void*);
    void** vt = *(void***)element;
    Fn fn = (Fn)vt[2];
    fn(element);
}
