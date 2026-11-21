namespace GraphicsStructures { class ObjectBlueprint; }
struct ResourceHandle { void* target; bool weak; ResourceHandle& operator=(const ResourceHandle&); };
namespace Multithreading {
template<class T> class SynchSafePointer : public ResourceHandle {
public:
    SynchSafePointer(void*);
    void Release();
    ~SynchSafePointer() { Release(); }
    T* Get();
};
}
namespace Graphics { class MaterialState; }
namespace std {
class wstring { public: int pad[7]; wstring(const char*); ~wstring(); };
template<class T> class vector { public: int pad[4]; vector(unsigned int); void _Tidy(); ~vector() { _Tidy(); } };
}
namespace Math { class VectorUA4f { public: float v[4]; VectorUA4f(float,float,float,float); }; }
namespace GraphicsStructures {
class ObjectBlueprint { public: void* Instantiate(const std::wstring&, int, int, int, const std::vector<Multithreading::SynchSafePointer<Graphics::MaterialState> >&); };
Multithreading::SynchSafePointer<ObjectBlueprint> __cdecl BuildTriangleMeshBlueprint(int,int,void*,int,void*,int);
void __cdecl SetColor(void*, const Math::VectorUA4f&);
void __cdecl SetPrimitiveMaterial(void*,bool,bool);
void* __cdecl CreatePolygonPrimitive(int,int,void*,int,void*,int);
}
extern bool g_primitiveMaterialNoD, g_primitiveMaterialW;
// FUNCTION: 0x00559BE0
void* __cdecl GraphicsStructures::CreatePolygonPrimitive(int p1,int p2,void* p3,int p4,void* p5,int p6)
{
    Multithreading::SynchSafePointer<ObjectBlueprint> blueprint(0);
    blueprint.ResourceHandle::operator=(BuildTriangleMeshBlueprint(p1,p2,p3,p4,p5,p6));
    void* inst = blueprint.Get()->Instantiate("Primitive",-1,-1,0,std::vector<Multithreading::SynchSafePointer<Graphics::MaterialState> >(0));
    void* sub = inst ? (char*)inst + 8 : 0;
    SetColor(sub, Math::VectorUA4f(1.0f,1.0f,1.0f,1.0f));
    SetPrimitiveMaterial(inst ? (char*)inst + 8 : 0,g_primitiveMaterialW,g_primitiveMaterialNoD);
    return inst ? (char*)inst + 8 : 0;
}


