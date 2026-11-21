#include <windows.h>

namespace std {
template<class T> class vector {
public:
    T* first;
    T* last;
    T* end;
    void push_back(const T& v);
};
}

template<class T> class FixedArray {
public:
    T* data;
    unsigned int count;
    void Resize(unsigned int n);
    T& operator[](unsigned int i);
};

class CSpeedTreeRT {
public:
    class SGeometry {
    public:
        int pad[102];
        SGeometry();
        ~SGeometry();
    };
    int GetNumBranchLodLevels();
    int GetNumFrondLodLevels();
};

namespace D3DDriver {
class D3DDevice {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54();
    virtual void* vf58(unsigned int a, unsigned int b, unsigned int c, unsigned int d);
    virtual void vf5C();
    virtual unsigned int vf60(void* a, void* b, unsigned int c, unsigned int d, unsigned int e,
                              unsigned int f, unsigned int g, unsigned int h, unsigned int i,
                              unsigned int j, unsigned int k);
};

class D3DGraphicsDriverManager {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18();
    virtual D3DDevice* vf1C();
    static D3DGraphicsDriverManager* Get();
};
}

namespace GraphicsStructures {

class SpeedTreeModel {
public:
    struct Lists {
        int unk0;
        int* p4;
        int** p8;
        int** pc;
    };

    class KindGeometry {
    public:
        int f00;
        int pad04;
        int f08;
        int pad0c[5];
        FixedArray<unsigned int> indices;   // 0x20
        Lists sub28;                        // 0x28
        int pad38[(0x88 - 0x38) / 4];
        Lists sub88;                        // 0x88
        int pad98[(0x1c0 - 0x98) / 4];
    };

    int pad0[0x1ec / 4];
    KindGeometry branchGeometry;
    KindGeometry frondGeometry;
    int pad1[(0xaac - 0x56c) / 4];
    unsigned int kindMask;
    int pad2[(0xd3c - 0xab0) / 4];
    std::vector<unsigned int> d3cList;

    struct LodMeshArray {
        static unsigned int s_default;
    };

    void BuildIndexBuffers(void* vertexBuffers, unsigned int baseVertex, unsigned int kind);
    void CreateLeafCardLodMeshes(void* buffer, unsigned int baseOffset);
    void CreateLeafMeshLodMeshes(void* buffer, unsigned int baseOffset);
};



// FUNCTION: 0x00536E80
void SpeedTreeModel::BuildIndexBuffers(void* vertexBuffers, unsigned int baseVertex, unsigned int kind)
{
    if ((kindMask & kind) == 0) {
        return;
    }
    Lists* lists = 0;
    KindGeometry* volatile geom = 0;
    unsigned int count = 0;
    CSpeedTreeRT::SGeometry sg;
    switch ((int)kind) {
    case 1:
        geom = &branchGeometry;
        lists = &branchGeometry.sub28;
        count = reinterpret_cast<CSpeedTreeRT*>(this)->GetNumBranchLodLevels();
        break;
    case 2:
        geom = &frondGeometry;
        lists = &frondGeometry.sub88;
        count = reinterpret_cast<CSpeedTreeRT*>(this)->GetNumFrondLodLevels();
        break;
    case 4:
        CreateLeafCardLodMeshes(vertexBuffers, baseVertex);
        return;
    case 8:
        CreateLeafMeshLodMeshes(vertexBuffers, baseVertex);
        return;
    case 0x100:
        return;
    }
    {
        FixedArray<unsigned int>* indices = &geom->indices;
        indices->Resize(count);
        D3DDriver::D3DGraphicsDriverManager* mgr = D3DDriver::D3DGraphicsDriverManager::Get();
        D3DDriver::D3DDevice* dev = mgr->vf1C();
        for (unsigned int i = 0; i < count; ++i) {
            unsigned int value = 0;
            if (lists->p4[i] != 0) {
                int n = *lists->p8[i];
                void* buf = dev->vf58(*lists->pc[i], n * 4, 2, 1);
                unsigned int tmpBuf = (unsigned int)buf;
                d3cList.push_back(tmpBuf);
                KindGeometry* current = geom;
                value = dev->vf60(buf, vertexBuffers, n, 1, baseVertex, 0, 0,
                                  current->f00, current->f08, 0, 0);
            }
            FixedArray<unsigned int>* array = &geom->indices;
            unsigned int* dest = i >= array->count ? &LodMeshArray::s_default : &array->data[i];
            *dest = value;
        }
    }
}

}
