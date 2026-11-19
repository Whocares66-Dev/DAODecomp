namespace std {
class wstring {
public:
    int pad[7];
    ~wstring();
};

template<class T>
class vector {
public:
    int pad[4];
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace Multithreading {
template<class T>
class SynchSafePointer {
public:
    int pad[2];
    void Release();
    ~SynchSafePointer() { Release(); }
};
}

namespace Graphics {
class SubmitDriver {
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
    virtual void vf6C(void* batch);
};
void* GetSubmitDriver();
}

namespace GraphicsStructures {
class ObjectNodeBlueprint {
public:
    virtual ~ObjectNodeBlueprint();
    int pad0[(0x120 - 4) / 4];
    void* drawBatch;
};

class ObjectNodeMeshBlueprint : public ObjectNodeBlueprint {
public:
    virtual ~ObjectNodeMeshBlueprint();
    int pad1[(0x130 - 0x124) / 4];
    std::wstring name130;
    void* boundingShape;
    int pad2[2];
    std::wstring name158;
    Multithreading::SynchSafePointer<int> unk174;
    Multithreading::SynchSafePointer<int> unk17C;
    Multithreading::SynchSafePointer<int> unk184;
    Multithreading::SynchSafePointer<int> unk18C;
    Multithreading::SynchSafePointer<int> unk194;
    int pad3[(0x1c0 - 0x19c) / 4];
    std::vector<void*> unk1C0;
};
}

// FUNCTION: 0x0057CDB0
GraphicsStructures::ObjectNodeMeshBlueprint::~ObjectNodeMeshBlueprint()
{
    if (drawBatch != 0) {
        ((Graphics::SubmitDriver*)Graphics::GetSubmitDriver())->vf6C(drawBatch);
        drawBatch = 0;
    }
}
