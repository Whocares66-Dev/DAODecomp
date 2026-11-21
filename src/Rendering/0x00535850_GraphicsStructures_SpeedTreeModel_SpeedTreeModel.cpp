#include <windows.h>

extern void* DAT_00C31860;
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    int pad;
    T* first;
    T* last;
    T* end;
    __forceinline unsigned size() { if (!first) return 0; return last - first; }
    __forceinline T& operator[](unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
    __forceinline T& at(unsigned i) { if (i < size()) return (*this)[i]; return *(T*)&DAT_00C31860; }
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};

class wstring {
public:
    int pad[7];
    ~wstring();
};
}

namespace Graphics {
class MaterialObjectInstance { public: virtual ~MaterialObjectInstance(); };
class GraphicsDriver { public:
virtual void slot0();
virtual void slot1();
virtual void slot2();
virtual void slot3();
virtual void slot4();
virtual void slot5();
virtual void slot6();
virtual void slot7();
virtual void slot8();
virtual void slot9();
virtual void slot10();
virtual void slot11();
virtual void slot12();
virtual void slot13();
virtual void slot14();
virtual void slot15();
virtual void slot16();
virtual void slot17();
virtual void slot18();
virtual void slot19();
virtual void slot20();
virtual void slot21();
virtual void slot22();
virtual void DestroyStream(void*);
};
GraphicsDriver* GetSubmitDriver();
}

// The generated KindGeometry header declares SpeedTreeModel and CSpeedTreeRT
// as namespaces, which conflicts with both classes needed by this destructor.
class CSpeedTreeRT {
public:
    virtual ~CSpeedTreeRT();
};

namespace GraphicsStructures {
class SpeedTreeModel : public CSpeedTreeRT {
public:
    class KindGeometry {
    public:
        int pad[0x1c0 / 4];
        ~KindGeometry();
    };

    virtual ~SpeedTreeModel();

    int pad0[(0x1c8 - 4) / 4];
    std::wstring name;
    int pad1[2];
    KindGeometry branchGeometry;
    KindGeometry frondGeometry;
    KindGeometry leafCardGeometry;
    KindGeometry leafMeshGeometry;
    KindGeometry billboardGeometry;
    int pad2[(0xb90 - 0xaac) / 4];
    std::vector<void*> irradianceParams;
    int pad3[(0xd28 - 0xba0) / 4];
    Graphics::MaterialObjectInstance* branchMaterial;
    Graphics::MaterialObjectInstance* frondMaterial;
    Graphics::MaterialObjectInstance* leafCardMaterial;
    Graphics::MaterialObjectInstance* leafMeshMaterial;
    void* selectedMaterial;
    std::vector<void*> indexBufferHandles;
    int pad4[5];

    static int s_instanceCount;
    void ReleaseAllGeometry();
};

// FUNCTION: 0x00535850
SpeedTreeModel::~SpeedTreeModel()
{

    if (branchMaterial != 0) delete branchMaterial;
    Graphics::MaterialObjectInstance* m = frondMaterial;
    branchMaterial = 0;
    if (m != 0) delete m;
    m = leafCardMaterial;
    frondMaterial = 0;
    if (m != 0) delete m;
    m = leafMeshMaterial;
    leafCardMaterial = 0;
    if (m != 0) delete m;
    leafMeshMaterial = 0;
    s_instanceCount--;
    ReleaseAllGeometry();
    Graphics::GraphicsDriver* volatile driver = Graphics::GetSubmitDriver();
    unsigned int count = indexBufferHandles.size();
    for (unsigned int i = 0; i < count; ++i) {
        void** h = &indexBufferHandles.at(i);
        driver->DestroyStream(*h);
    }
}

}





