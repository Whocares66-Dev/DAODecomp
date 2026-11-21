#include "../../include/GraphicsStructures/SpeedTreeModel/KindGeometry.h"

struct Stub {
    int GetDword_0x0();
};

namespace Graphics {
void* __cdecl GetSubmitDriver();
}

struct Driver {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26();
    virtual void DestroyBatch(void* b);
};

// From src/Rendering/0x00535440_GraphicsStructures_SpeedTreeModel_KindGeometry_KindGeometry.cpp
// FUNCTION: 0x00535440
GraphicsStructures::SpeedTreeModel::KindGeometry::KindGeometry()
    : indices(0)
{
    vertexElements = 0;
    vertexSize = 0;
    vertexCount = 0;
}

template<class K, class V> inline Map<K, V>::~Map() { map._Tidy(); }

// From src/Rendering/0x005354D0_GraphicsStructures_SpeedTreeModel_KindGeometry_KindGeometry.cpp
// FUNCTION: 0x005354D0
GraphicsStructures::SpeedTreeModel::KindGeometry::~KindGeometry()
{
    if (vertexElements != 0) {
        operator delete(vertexElements);
    }
    unsigned int n = indices._Count;
    int* arr = (int*)((Stub*)&indices)->GetDword_0x0();
    Driver* drv = (Driver*)Graphics::GetSubmitDriver();
    for (unsigned int i = 0; i < n; i++) {
        if (arr[i] != 0) {
            drv->DestroyBatch((void*)arr[i]);
        }
    }
}



