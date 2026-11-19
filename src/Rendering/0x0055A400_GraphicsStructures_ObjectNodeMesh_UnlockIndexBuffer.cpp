namespace GraphicsStructures {
class ObjectBlueprint;
}

namespace Stub {
class Ref {
public:
    GraphicsStructures::ObjectBlueprint* GetDword_0x0();
};
class Ref2 {
public:
    int GetDword_0x0();
};
}

#define V4(a) virtual void a##0(); virtual void a##1(); virtual void a##2(); virtual void a##3();
struct Dev {
    V4(a) V4(b) V4(c) V4(d) V4(e) V4(f) V4(g) V4(h) V4(i) V4(j) V4(k)
    V4(l) V4(m) V4(n) V4(o) V4(p) V4(q) V4(r) V4(s) V4(t) V4(u)
    virtual void x0(); virtual void x1();  virtual void x2();
    virtual int Slot87(int v);
};
namespace D3DDriver {
class D3DGraphicsDriverManager {
public:
    static D3DGraphicsDriverManager* Get();
    virtual void m0(); virtual void m1(); virtual void m2(); virtual void m3();
    virtual void m4(); virtual void m5(); virtual void m6();
    virtual Dev* GetDevice();
};
}

struct Inner {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42();
    virtual Stub::Ref* Slot43();
};

namespace GraphicsStructures {
class ObjectBlueprint {
public:
    Stub::Ref2* GetMesh(unsigned index);
};

class ObjectNodeMesh {
public:
    int UnlockIndexBuffer();
};
}

// FUNCTION: 0x0055A400
int GraphicsStructures::ObjectNodeMesh::UnlockIndexBuffer()
{
    char* p = (char*)this;
    unsigned index = *(unsigned*)(*(char**)(p - 0x38) + 0x154);
    Inner* obj = *(Inner**)(p - 0x58);
    typedef int (__thiscall *Fn2)(void*, int);
    typedef void* (__thiscall *Fn0)(void*);
    int v = *(int*)(obj->Slot43()->GetDword_0x0()->GetMesh(index)->GetDword_0x0() + 0x30);
    D3DDriver::D3DGraphicsDriverManager* m = D3DDriver::D3DGraphicsDriverManager::Get();
    return m->GetDevice()->Slot87(v);
}
