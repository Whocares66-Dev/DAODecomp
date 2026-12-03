#include "GraphicsStructures/PHYToXMLBuilder.h"
#include "Physics/PhysicsManager.h"
#ifndef WIN32
#define WIN32
#endif
#include <NxConvexMesh.h>
#include <NxTriangleMesh.h>
#include <cloth/NxClothMesh.h>
#include <NxConvexMeshDesc.h>
#include <NxTriangleMeshDesc.h>
#include <cloth/NxClothMeshDesc.h>

namespace GraphicsStructures
{
struct NodeVec
{
    unsigned f0, f4, f8;
};
} // namespace GraphicsStructures

namespace GraphicsStructures
{
struct PHYVariant
{
    unsigned short vt;
    unsigned short r1;
    unsigned short r2;
    unsigned short r3;
    BSTR bstrVal;
    unsigned int pad;
};
} // namespace GraphicsStructures

typedef int(__stdcall *PHYSetAttrFn)(void *self, BSTR name, GraphicsStructures::PHYVariant value);

namespace GraphicsStructures
{
struct PHYObj;
}

namespace GraphicsStructures
{
struct PHYObjVtbl
{
    void *slot0;
    void *slot1;
    void(__stdcall *slot2)(PHYObj *self);
};
} // namespace GraphicsStructures

namespace GraphicsStructures
{
struct PHYObj
{
    PHYObjVtbl *vt;
};
} // namespace GraphicsStructures

extern "C" void __cdecl _invalid_parameter_noinfo();

int swprintf(wchar_t *buffer, const wchar_t *format, ...);

int swprintf(wchar_t *, const wchar_t *, ...);

struct NodeVectorView
{
    unsigned first, second, last;
    void resize(int);
};

class CookedStream
{
  public:
    virtual ~CookedStream();
};

extern const int DAT_00B57F90;

extern const int DAT_00B57FA0;

namespace Multithreading
{
}

#include <stddef.h>
#include "Multithreading/SynchSafePointer.h"
namespace
{
typedef GraphicsStructures::PHYToXMLBuilder StdLayoutClass0;
typedef char StdOffset0_obj4[offsetof(StdLayoutClass0, obj4) == 0x4 ? 1 : -1];
typedef char StdOffset0_nodes8[offsetof(StdLayoutClass0, nodes8) == 0x8 ? 1 : -1];
typedef char StdOffset0_shapeType[offsetof(StdLayoutClass0, shapeType) == 0x18 ? 1 : -1];
typedef char StdOffset0_jointType[offsetof(StdLayoutClass0, jointType) == 0x1C ? 1 : -1];
typedef char StdOffset0_str20[offsetof(StdLayoutClass0, str20) == 0x20 ? 1 : -1];
} // namespace

// From src/Physics/0x005ACD50_GraphicsStructures_PHYToXMLBuilder_GetXml.cpp
// The inline destructor of the builder interface: its out-of-line copy is
// emitted with the PHYBuilder vftable that the constructor builds.
// FUNCTION: 0x005ACEC0 GraphicsStructures::PHYBuilder::~PHYBuilder

// FUNCTION: 0x005ACD50
void GraphicsStructures::PHYToXMLBuilder::GetXml(ECBase::ECString *outWString)
{
    IXMLDOMDocument *document = obj4;
    BSTR local;
    int hr = document->get_xml(&local);
    if (hr >= 0)
    {
        if (SysStringLen(local))
            outWString->Assign(local);
        else
            outWString->resize(0);
        SysFreeString(local);
        return;
    }
    outWString->resize(0);
}

// From
// src/Physics/0x005ACF80_GraphicsStructures_PHYToXMLBuilder_PHYToXMLBuilder.cpp
// FUNCTION: 0x005ACF80
GraphicsStructures::PHYToXMLBuilder::~PHYToXMLBuilder()
{
    obj4->Release();
    obj4 = 0;
}

// From
// src/Physics/0x005AD000_GraphicsStructures_PHYToXMLBuilder_SetCollisionObjectType.cpp
// FUNCTION: 0x005AD000
void GraphicsStructures::PHYToXMLBuilder::SetCollisionObjectType(int type)
{
    static wchar_t *s_Static = L"Static";
    static wchar_t *s_Dynamic = L"Dynamic";
    static wchar_t *s_Kinematic = L"Kinematic";
    switch (type)
    {
    case 0:
        SetAttribute(*nodes8.rbegin(), s_Dynamic, L"true");
        break;
    case 1:
        SetAttribute(*nodes8.rbegin(), s_Kinematic, L"true");
        break;
    case 2:
        SetAttribute(*nodes8.rbegin(), s_Static, L"true");
        break;
    }
}

// From
// src/Physics/0x005AD110_GraphicsStructures_PHYToXMLBuilder_SetShapeName.cpp
// FUNCTION: 0x005AD110
void GraphicsStructures::PHYToXMLBuilder::SetShapeName(void *target)
{
    static void *s_Name = (void *)L"Name";
    SetAttribute(*nodes8.rbegin(), s_Name, target);
}

// From
// src/Physics/0x005AD170_GraphicsStructures_PHYToXMLBuilder_SetShapeType.cpp
// FUNCTION: 0x005AD170
void GraphicsStructures::PHYToXMLBuilder::SetShapeType(int shape)
{
    static const wchar_t *s_Type = L"Type";
    const wchar_t *value = 0;
    shapeType = shape;
    switch (shape)
    {
    case 2:
        value = L"Box";
        break;
    case 3:
        value = L"Capsule";
        break;
    case 4:
        value = L"Convex";
        break;
    case 5:
        value = L"Mesh";
        break;
    case 1:
        value = L"Sphere";
        break;
    }
    NodeVectorView *v = (NodeVectorView *)&nodes8;
    struct
    {
        unsigned a;
        unsigned b;
    } volatile tmp;
    unsigned last = v->last;
    if (v->second > last)
    {
        _invalid_parameter_noinfo();
    }
    tmp.a = (unsigned)v;
    tmp.b = last;
    if (last <= v->second)
    {
        _invalid_parameter_noinfo();
    }
    unsigned p = last - 4;
    if (p >= ((NodeVectorView *)tmp.a)->last)
    {
        _invalid_parameter_noinfo();
    }
    SetAttribute(*(void **)p, (void *)s_Type, (void *)value);
}

// From
// src/Physics/0x005AD220_GraphicsStructures_PHYToXMLBuilder_SetShapeAllowEmitterSpawn.cpp
// FUNCTION: 0x005AD220
void GraphicsStructures::PHYToXMLBuilder::SetShapeAllowEmitterSpawn(bool allow)
{
    static const wchar_t *s_AllowEmitterSpawn = L"AllowEmitterSpawn";
    const wchar_t *value = allow ? L"true" : L"false";
    GraphicsStructures::NodeVec *p = (GraphicsStructures::NodeVec *)&nodes8;
    unsigned last = p->f8;
    if (p->f4 > last)
    {
        _invalid_parameter_noinfo();
    }
    GraphicsStructures::NodeVec *v = p;
    struct
    {
        unsigned a;
        unsigned b;
    } volatile tmp;
    tmp.b = last;
    if (last <= p->f4)
    {
        _invalid_parameter_noinfo();
    }
    p = (GraphicsStructures::NodeVec *)(last - 4);
    if (!((unsigned)p < v->f8))
    {
        _invalid_parameter_noinfo();
    }
    SetAttribute(*(void **)p, (void *)s_AllowEmitterSpawn, (void *)value);
}

// From
// src/Physics/0x005AD290_GraphicsStructures_PHYToXMLBuilder_SetShapeFadeable.cpp
// FUNCTION: 0x005AD290
void GraphicsStructures::PHYToXMLBuilder::SetShapeFadeable(bool fadeable)
{
    static void *s_Fadeable = (void *)L"Fadeable";
    const wchar_t *str = fadeable ? L"true" : L"false";
    SetAttribute(*nodes8.rbegin(), s_Fadeable, (void *)str);
}

// From
// src/Physics/0x005AD300_GraphicsStructures_PHYToXMLBuilder_SetShapeRadius.cpp
// FUNCTION: 0x005AD300
void GraphicsStructures::PHYToXMLBuilder::SetShapeRadius(float radius)
{
    static const wchar_t *s_Radius = L"Radius";
    ECBase::ECString *s = &str20;
    ECBase::ECString::Format(s, (unsigned short *)L"%f", (double)radius);
    SetAttribute(*nodes8.rbegin(), (void *)s_Radius, (void *)s->c_str());
}

// From
// src/Physics/0x005AD390_GraphicsStructures_PHYToXMLBuilder_SetShapeHeight.cpp
// FUNCTION: 0x005AD390
void GraphicsStructures::PHYToXMLBuilder::SetShapeHeight(float height)
{
    wchar_t buf[256];
    static const wchar_t *s_Height = L"Height";
    swprintf(buf, L"%f", (double)height);
    SetAttribute(*nodes8.rbegin(), (void *)s_Height, buf);
}

// From
// src/Physics/0x005AD430_GraphicsStructures_PHYToXMLBuilder_SetShapeBoxDimensions.cpp
// FUNCTION: 0x005AD430
void GraphicsStructures::PHYToXMLBuilder::SetShapeBoxDimensions(float x, float y, float z)
{
    static wchar_t *s_DimX = (wchar_t *)L"DimX";
    static wchar_t *s_DimY = (wchar_t *)L"DimY";
    static wchar_t *s_DimZ = (wchar_t *)L"DimZ";
    wchar_t buf[256];
    swprintf(buf, L"%f", (double)x);
    SetAttribute(*nodes8.rbegin(), s_DimX, buf);
    swprintf(buf, L"%f", (double)y);
    SetAttribute(*nodes8.rbegin(), s_DimY, buf);
    swprintf(buf, L"%f", (double)z);
    SetAttribute(*nodes8.rbegin(), s_DimZ, buf);
}

// From
// src/Physics/0x005AD580_GraphicsStructures_PHYToXMLBuilder_SetShapePose.cpp
// FUNCTION: 0x005AD580
void GraphicsStructures::PHYToXMLBuilder::SetShapePose(void *param_1, void *param_2)
{
    static void *s_Position = (void *)L"Position";
    static void *s_Rotation = (void *)L"Rotation";
    SetAttribute(*nodes8.rbegin(), s_Position, FormatVec4(param_1));
    SetAttribute(*nodes8.rbegin(), s_Rotation, FormatVec4(param_2));
}

// From
// src/Physics/0x005AD630_GraphicsStructures_PHYToXMLBuilder_SetShapeCollisionMask.cpp
// FUNCTION: 0x005AD630
void GraphicsStructures::PHYToXMLBuilder::SetShapeCollisionMask(unsigned mask)
{
    static const wchar_t *s_GROUP_MASK_ALL = L"GROUP_MASK_ALL";
    static const wchar_t *s_GROUP_MASK_ITEMS = L"GROUP_MASK_ITEMS";
    static const wchar_t *s_GROUP_MASK_CREATURES = L"GROUP_MASK_CREATURES";
    static const wchar_t *s_GROUP_MASK_PLACEABLES = L"GROUP_MASK_PLACEABLES";
    static const wchar_t *s_GROUP_MASK_TRIGGERS = L"GROUP_MASK_TRIGGERS";
    static const wchar_t *s_GROUP_MASK_STATICGEOMETRY = L"GROUP_MASK_STATICGEOMETRY";
    static const wchar_t *s_GROUP_MASK_NONWALKABLE = L"GROUP_MASK_NONWALKABLE";
    static const wchar_t *s_GROUP_MASK_WALKABLE = L"GROUP_MASK_WALKABLE";
    static const wchar_t *s_GROUP_MASK_WATER = L"GROUP_MASK_WATER";
    static const wchar_t *s_GROUP_MASK_TERRAIN_WALL = L"GROUP_MASK_TERRAIN_WALL";
    if (mask == 0xffffffff)
    {
        NodeVec *p = (NodeVec *)&nodes8;
        unsigned last = p->f8;
        if (p->f4 > last)
            _invalid_parameter_noinfo();
        NodeVec *v = p;
        struct
        {
            unsigned a;
            unsigned b;
        } volatile tmp;
        tmp.b = last;
        if (last <= p->f4)
            _invalid_parameter_noinfo();
        p = (NodeVec *)(last - 4);
        if (!((unsigned)p < v->f8))
            _invalid_parameter_noinfo();
        SetAttribute(*(void **)p, (void *)s_GROUP_MASK_ALL, (void *)L"true");
    }
    if (mask & 1)
    {
        NodeVec *p = (NodeVec *)&nodes8;
        unsigned last = p->f8;
        if (p->f4 > last)
            _invalid_parameter_noinfo();
        NodeVec *v = p;
        struct
        {
            unsigned a;
            unsigned b;
        } volatile tmp;
        tmp.b = last;
        if (last <= p->f4)
            _invalid_parameter_noinfo();
        p = (NodeVec *)(last - 4);
        if (!((unsigned)p < v->f8))
            _invalid_parameter_noinfo();
        SetAttribute(*(void **)p, (void *)s_GROUP_MASK_ITEMS, (void *)L"true");
    }
    if (mask & 2)
    {
        NodeVec *p = (NodeVec *)&nodes8;
        unsigned last = p->f8;
        if (p->f4 > last)
            _invalid_parameter_noinfo();
        NodeVec *v = p;
        struct
        {
            unsigned a;
            unsigned b;
        } volatile tmp;
        tmp.b = last;
        if (last <= p->f4)
            _invalid_parameter_noinfo();
        p = (NodeVec *)(last - 4);
        if (!((unsigned)p < v->f8))
            _invalid_parameter_noinfo();
        SetAttribute(*(void **)p, (void *)s_GROUP_MASK_CREATURES, (void *)L"true");
    }
    if (mask & 4)
    {
        NodeVec *p = (NodeVec *)&nodes8;
        unsigned last = p->f8;
        if (p->f4 > last)
            _invalid_parameter_noinfo();
        NodeVec *v = p;
        struct
        {
            unsigned a;
            unsigned b;
        } volatile tmp;
        tmp.b = last;
        if (last <= p->f4)
            _invalid_parameter_noinfo();
        p = (NodeVec *)(last - 4);
        if (!((unsigned)p < v->f8))
            _invalid_parameter_noinfo();
        SetAttribute(*(void **)p, (void *)s_GROUP_MASK_PLACEABLES, (void *)L"true");
    }
    if (mask & 8)
    {
        NodeVec *p = (NodeVec *)&nodes8;
        unsigned last = p->f8;
        if (p->f4 > last)
            _invalid_parameter_noinfo();
        NodeVec *v = p;
        struct
        {
            unsigned a;
            unsigned b;
        } volatile tmp;
        tmp.b = last;
        if (last <= p->f4)
            _invalid_parameter_noinfo();
        p = (NodeVec *)(last - 4);
        if (!((unsigned)p < v->f8))
            _invalid_parameter_noinfo();
        SetAttribute(*(void **)p, (void *)s_GROUP_MASK_TRIGGERS, (void *)L"true");
    }
    if (mask & 0x20)
    {
        NodeVec *p = (NodeVec *)&nodes8;
        unsigned last = p->f8;
        if (p->f4 > last)
            _invalid_parameter_noinfo();
        NodeVec *v = p;
        struct
        {
            unsigned a;
            unsigned b;
        } volatile tmp;
        tmp.b = last;
        if (last <= p->f4)
            _invalid_parameter_noinfo();
        p = (NodeVec *)(last - 4);
        if (!((unsigned)p < v->f8))
            _invalid_parameter_noinfo();
        SetAttribute(*(void **)p, (void *)s_GROUP_MASK_STATICGEOMETRY, (void *)L"true");
    }
    if (mask & 0x1000000)
    {
        NodeVec *p = (NodeVec *)&nodes8;
        unsigned last = p->f8;
        if (p->f4 > last)
            _invalid_parameter_noinfo();
        NodeVec *v = p;
        struct
        {
            unsigned a;
            unsigned b;
        } volatile tmp;
        tmp.b = last;
        if (last <= p->f4)
            _invalid_parameter_noinfo();
        p = (NodeVec *)(last - 4);
        if (!((unsigned)p < v->f8))
            _invalid_parameter_noinfo();
        SetAttribute(*(void **)p, (void *)s_GROUP_MASK_NONWALKABLE, (void *)L"true");
    }
    if (mask & 0x2000000)
    {
        NodeVec *p = (NodeVec *)&nodes8;
        unsigned last = p->f8;
        if (p->f4 > last)
            _invalid_parameter_noinfo();
        NodeVec *v = p;
        struct
        {
            unsigned a;
            unsigned b;
        } volatile tmp;
        tmp.b = last;
        if (last <= p->f4)
            _invalid_parameter_noinfo();
        p = (NodeVec *)(last - 4);
        if (!((unsigned)p < v->f8))
            _invalid_parameter_noinfo();
        SetAttribute(*(void **)p, (void *)s_GROUP_MASK_WALKABLE, (void *)L"true");
    }
    if (mask & 0x100)
    {
        NodeVec *p = (NodeVec *)&nodes8;
        unsigned last = p->f8;
        if (p->f4 > last)
            _invalid_parameter_noinfo();
        NodeVec *v = p;
        struct
        {
            unsigned a;
            unsigned b;
        } volatile tmp;
        tmp.b = last;
        if (last <= p->f4)
            _invalid_parameter_noinfo();
        p = (NodeVec *)(last - 4);
        if (!((unsigned)p < v->f8))
            _invalid_parameter_noinfo();
        SetAttribute(*(void **)p, (void *)s_GROUP_MASK_WATER, (void *)L"true");
    }
    if (mask & 0x10000)
    {
        NodeVec *p = (NodeVec *)&nodes8;
        unsigned last = p->f8;
        if (p->f4 > last)
            _invalid_parameter_noinfo();
        NodeVec *v = p;
        struct
        {
            unsigned a;
            unsigned b;
        } volatile tmp;
        tmp.b = last;
        if (last <= p->f4)
            _invalid_parameter_noinfo();
        p = (NodeVec *)(last - 4);
        if (!((unsigned)p < v->f8))
            _invalid_parameter_noinfo();
        SetAttribute(*(void **)p, (void *)s_GROUP_MASK_TERRAIN_WALL, (void *)L"true");
    }
}

// From
// src/Physics/0x005AD940_GraphicsStructures_PHYToXMLBuilder_SetShapeCookedData.cpp
// FUNCTION: 0x005AD940
void GraphicsStructures::PHYToXMLBuilder::SetShapeCookedData(void *cookedStream)
{
    static void *s_VertexData = (void *)L"VertexData";
    static void *s_length = (void *)L"length";
    static void *s_IndexData = (void *)L"IndexData";
    Physics::PhysicsManager *pm = Physics::PhysicsManager::Get();
    unsigned nverts, ntris, vstride, tstride;
    const char *verts;
    const char *tris;
    unsigned char shortIndices;
    switch (shapeType)
    {
    case 4: {
        NxConvexMeshDesc d;
        NxConvexMesh *m = pm->CreateConvexMesh(cookedStream);
        m->saveToDesc(d);
        pm->ReleaseConvexMesh(m);
        vstride = d.pointStrideBytes;
        verts = (const char *)d.points;
        nverts = d.numVertices;
        tris = (const char *)d.triangles;
        tstride = d.triangleStrideBytes;
        shortIndices = (unsigned char)((d.flags >> 1) & 1);
        ntris = d.numTriangles;
        break;
    }
    case 5: {
        NxTriangleMeshDesc d;
        NxTriangleMesh *m = pm->CreateTriangleMesh(cookedStream);
        m->saveToDesc(d);
        pm->ReleaseTriangleMesh(m);
        vstride = d.pointStrideBytes;
        verts = (const char *)d.points;
        nverts = d.numVertices;
        tris = (const char *)d.triangles;
        tstride = d.triangleStrideBytes;
        shortIndices = (unsigned char)((d.flags >> 1) & 1);
        ntris = d.numTriangles;
        break;
    }
    case 6: {
        NxClothMeshDesc d;
        NxClothMesh *m = pm->CreateClothMesh(cookedStream);
        m->saveToDesc(d);
        pm->ReleaseClothMesh(m);
        vstride = d.pointStrideBytes;
        verts = (const char *)d.points;
        nverts = d.numVertices;
        tris = (const char *)d.triangles;
        tstride = d.triangleStrideBytes;
        shortIndices = (unsigned char)((d.flags >> 1) & 1);
        ntris = d.numTriangles;
        break;
    }
    default:
        return;
    }
    delete (CookedStream *)cookedStream;
    ECBase::ECString tmp;
    ECBase::ECString text;
    for (unsigned i = 0; i < nverts; ++i)
    {
        __declspec(align(64)) NxVec3 v(((const float *)verts)[0], ((const float *)verts)[1], ((const float *)verts)[2]);
        verts += vstride;
        ECBase::ECString::Format(&tmp, L"%f %f %f\n", (double)v.x, (double)v.y, (double)v.z);
        text.append(tmp);
    }
    IXMLDOMElement *element;
    CreateElement(obj4, *nodes8.rbegin(), s_VertexData, (void **)&element);
    wchar_t buf[512];
    swprintf(buf, L"%u", nverts);
    SetAttribute(element, s_length, buf);
    BSTR value = SysAllocString(text.c_str());
    element->put_text(value);
    SysFreeString(value);
    text.resize(0);
    if (shortIndices)
    {
        for (unsigned i = 0; i < ntris; ++i)
        {
            unsigned short a = ((const unsigned short *)tris)[0];
            unsigned short b = ((const unsigned short *)tris)[1];
            unsigned short c = ((const unsigned short *)tris)[2];
            tris += tstride;
            ECBase::ECString::Format(&tmp, L"%hu %hu %hu\n", a, b, c);
            text.append(tmp);
        }
    }
    else
    {
        for (unsigned i = 0; i < ntris; ++i)
        {
            unsigned a = ((const unsigned *)tris)[0];
            unsigned b = ((const unsigned *)tris)[1];
            unsigned c = ((const unsigned *)tris)[2];
            tris += tstride;
            ECBase::ECString::Format(&tmp, L"%u %u %u\n", a, b, c);
            text.append(tmp);
        }
    }
    CreateElement(obj4, *nodes8.rbegin(), s_IndexData, (void **)&element);
    value = SysAllocString(text.c_str());
    element->put_text(value);
    SysFreeString(value);
}

// From
// src/Physics/0x005ADE50_GraphicsStructures_PHYToXMLBuilder_SetJointType.cpp
// FUNCTION: 0x005ADE50
void GraphicsStructures::PHYToXMLBuilder::SetJointType(int type)
{
    static const wchar_t *s_Type = L"Type";
    const wchar_t *value;
    jointType = type;
    switch (type)
    {
    case 0:
        value = L"Cylindrical";
        break;
    case 1:
        value = L"6DOF";
        break;
    case 2:
        value = L"Distance";
        break;
    case 3:
        value = L"Fixed";
        break;
    case 4:
        value = L"PointInPlane";
        break;
    case 5:
        value = L"PointOnLine";
        break;
    case 7:
        value = L"Pulley";
        break;
    case 6:
        value = L"Prismatic";
        break;
    case 8:
        value = L"Revolute";
        break;
    case 9:
        value = L"Spherical";
        break;
    default:
        return;
    }
    SetAttribute(*nodes8.rbegin(), (void *)s_Type, (void *)value);
}

// From
// src/Physics/0x005ADF30_GraphicsStructures_PHYToXMLBuilder_SetJointTarget.cpp
// FUNCTION: 0x005ADF30
void GraphicsStructures::PHYToXMLBuilder::SetJointTarget(void *target)
{
    static void *s_Target = (void *)L"Target";
    SetAttribute(*nodes8.rbegin(), s_Target, target);
}

// From
// src/Physics/0x005ADF90_GraphicsStructures_PHYToXMLBuilder_SetJointLocalAnchors.cpp
// FUNCTION: 0x005ADF90
void GraphicsStructures::PHYToXMLBuilder::SetJointLocalAnchors(void *param_1, void *param_2)
{
    static void *s_LocalAnchor1 = (void *)L"LocalAnchor1";
    static void *s_LocalAnchor2 = (void *)L"LocalAnchor2";
    void *&e1 = *nodes8.rbegin();
    SetAttribute(e1, s_LocalAnchor1, FormatVec3(param_1));
    void *&e2 = *nodes8.rbegin();
    SetAttribute(e2, s_LocalAnchor2, FormatVec3(param_2));
}

// From
// src/Physics/0x005AE040_GraphicsStructures_PHYToXMLBuilder_SetJointLocalAxes.cpp
// FUNCTION: 0x005AE040
void GraphicsStructures::PHYToXMLBuilder::SetJointLocalAxes(void *a, void *b)
{
    static const wchar_t *s_LocalAxis1 = L"LocalAxis1";
    static const wchar_t *s_LocalAxis2 = L"LocalAxis2";
    struct Holder
    {
        void *dummy;
        void **volatile p;
    };
    Holder h;
    std::vector<void *>::iterator it = nodes8.end();
    h.p = it._Myptr;
    --it;
    SetAttribute(*it, (void *)s_LocalAxis1, FormatVec3(a));
    it = nodes8.end();
    --it;
    SetAttribute(*it, (void *)s_LocalAxis2, FormatVec3(b));
}

// From
// src/Physics/0x005AE0F0_GraphicsStructures_PHYToXMLBuilder_SetJointLocalNormals.cpp
// FUNCTION: 0x005AE0F0
void GraphicsStructures::PHYToXMLBuilder::SetJointLocalNormals(void *param_1, void *param_2)
{
    static void *s_LocalNormal1 = (void *)L"LocalNormal1";
    static void *s_LocalNormal2 = (void *)L"LocalNormal2";
    SetAttribute(*nodes8.rbegin(), s_LocalNormal1, FormatVec3(param_1));
    SetAttribute(*nodes8.rbegin(), s_LocalNormal2, FormatVec3(param_2));
}

// From
// src/Physics/0x005AE1A0_GraphicsStructures_PHYToXMLBuilder_SetJointCollisionEnabled.cpp
// FUNCTION: 0x005AE1A0
void GraphicsStructures::PHYToXMLBuilder::SetJointCollisionEnabled(bool enabled)
{
    static const wchar_t *s_CollisionEnabled = L"CollisionEnabled";
    wchar_t buf[16];
    swprintf(buf, enabled ? L"1" : L"0");
    GraphicsStructures::NodeVec *p = (GraphicsStructures::NodeVec *)&nodes8;
    unsigned last = p->f8;
    if (p->f4 > last)
    {
        _invalid_parameter_noinfo();
    }
    GraphicsStructures::NodeVec *v = p;
    struct
    {
        unsigned a;
        unsigned b;
    } volatile tmp;
    tmp.b = last;
    if (last <= p->f4)
    {
        _invalid_parameter_noinfo();
    }
    p = (GraphicsStructures::NodeVec *)(last - 4);
    if (!((unsigned)p < v->f8))
    {
        _invalid_parameter_noinfo();
    }
    SetAttribute(*(void **)p, (void *)s_CollisionEnabled, buf);
}

// From
// src/Physics/0x005AE230_GraphicsStructures_PHYToXMLBuilder_SetDistanceLimits.cpp
// FUNCTION: 0x005AE230
void GraphicsStructures::PHYToXMLBuilder::SetDistanceLimits(float a, float b)
{
    static wchar_t *s_MinDistance = (wchar_t *)L"MinDistance";
    static wchar_t *s_MaxDistance = (wchar_t *)L"MaxDistance";
    wchar_t buf[256];
    swprintf(buf, L"%f", (double)b);
    SetAttribute(*nodes8.rbegin(), s_MaxDistance, buf);
    swprintf(buf, L"%f", (double)a);
    SetAttribute(*nodes8.rbegin(), s_MinDistance, buf);
}

// From
// src/Physics/0x005AE330_GraphicsStructures_PHYToXMLBuilder_SetDistanceFlags.cpp
// FUNCTION: 0x005AE330
void GraphicsStructures::PHYToXMLBuilder::SetDistanceFlags(unsigned flags)
{
    static const wchar_t *s_DistanceFlags = L"DistanceFlags";
    wchar_t buf[256];
    swprintf(buf, L"%u", flags);
    GraphicsStructures::NodeVec *p = (GraphicsStructures::NodeVec *)&nodes8;
    unsigned last = p->f8;
    if (p->f4 > last)
    {
        _invalid_parameter_noinfo();
    }
    GraphicsStructures::NodeVec *v = p;
    struct
    {
        unsigned a;
        unsigned b;
    } volatile tmp;
    tmp.b = last;
    if (last <= p->f4)
    {
        _invalid_parameter_noinfo();
    }
    p = (GraphicsStructures::NodeVec *)(last - 4);
    if (!((unsigned)p < v->f8))
    {
        _invalid_parameter_noinfo();
    }
    SetAttribute(*(void **)p, (void *)s_DistanceFlags, buf);
}

// From
// src/Physics/0x005AE3D0_GraphicsStructures_PHYToXMLBuilder_SetDistanceSpring.cpp
// FUNCTION: 0x005AE3D0
void GraphicsStructures::PHYToXMLBuilder::SetDistanceSpring(const Math::Vector4f &param)
{
    static const wchar_t *s_Spring = L"Spring";
    GraphicsStructures::NodeVec *p = (GraphicsStructures::NodeVec *)&nodes8;
    unsigned last = p->f8;
    if (p->f4 > last)
    {
        _invalid_parameter_noinfo();
    }
    GraphicsStructures::NodeVec *v = p;
    struct
    {
        unsigned a;
        unsigned b;
    } volatile tmp;
    tmp.b = last;
    if (last <= p->f4)
    {
        _invalid_parameter_noinfo();
    }
    p = (GraphicsStructures::NodeVec *)(last - 4);
    if (!((unsigned)p < v->f8))
    {
        _invalid_parameter_noinfo();
    }
    void *value = FormatVec3((void *)&param);
    SetAttribute(*(void **)p, (void *)s_Spring, value);
}

// From
// src/Physics/0x005AE430_GraphicsStructures_PHYToXMLBuilder_SetRevoluteLimits.cpp
// FUNCTION: 0x005AE430
void GraphicsStructures::PHYToXMLBuilder::SetRevoluteLimits(float *a, float *b)
{
    static void *s_Limit = (void *)L"Limit";
    __declspec(align(64)) struct Aligned
    {
        void *s;
        void **end;
    } args;
    ECBase::ECString *str = &str20;
    ECBase::ECString::Format(str, (unsigned short *)L"%f %f %f %f %f %f", (double)a[0], (double)a[1], (double)a[2],
                             (double)b[0], (double)b[1], (double)b[2]);
    void *s = (void *)str->c_str();
    SetAttribute(*nodes8.rbegin(), s_Limit, s);
}

// From
// src/Physics/0x005AE4E0_GraphicsStructures_PHYToXMLBuilder_SetRevoluteSpring.cpp
// FUNCTION: 0x005AE4E0
void GraphicsStructures::PHYToXMLBuilder::SetRevoluteSpring(const Math::Vector4f &param)
{
    static const wchar_t *s_Spring = L"Spring";
    GraphicsStructures::NodeVec *p = (GraphicsStructures::NodeVec *)&nodes8;
    unsigned last = p->f8;
    if (p->f4 > last)
    {
        _invalid_parameter_noinfo();
    }
    GraphicsStructures::NodeVec *v = p;
    struct
    {
        unsigned a;
        unsigned b;
    } volatile tmp;
    tmp.b = last;
    if (last <= p->f4)
    {
        _invalid_parameter_noinfo();
    }
    p = (GraphicsStructures::NodeVec *)(last - 4);
    if (!((unsigned)p < v->f8))
    {
        _invalid_parameter_noinfo();
    }
    void *value = FormatVec3((void *)&param);
    SetAttribute(*(void **)p, (void *)s_Spring, value);
}

// From
// src/Physics/0x005AE540_GraphicsStructures_PHYToXMLBuilder_SetRevoluteMotor.cpp
// FUNCTION: 0x005AE540
void GraphicsStructures::PHYToXMLBuilder::SetRevoluteMotor(float velocityTarget, float maxForce, bool freeSpin)
{
    static const wchar_t *s_Motor = L"Motor";
    ECBase::ECString::Format(&str20, (unsigned short *)L"%f %f %d", (double)velocityTarget, (double)maxForce,
                             (int)freeSpin);
    SetAttribute(*nodes8.rbegin(), (void *)s_Motor, (void *)str20.c_str());
}

// From
// src/Physics/0x005AE5E0_GraphicsStructures_PHYToXMLBuilder_SetRevoluteFlags.cpp
// FUNCTION: 0x005AE5E0
void GraphicsStructures::PHYToXMLBuilder::SetRevoluteFlags(unsigned flags)
{
    static const wchar_t *s_RevoluteFlags = L"RevoluteFlags";
    wchar_t buf[64];
    swprintf(buf, L"%u", flags);
    GraphicsStructures::NodeVec *p = (GraphicsStructures::NodeVec *)&nodes8;
    unsigned last = p->f8;
    if (p->f4 > last)
    {
        _invalid_parameter_noinfo();
    }
    GraphicsStructures::NodeVec *v = p;
    struct
    {
        unsigned a;
        unsigned b;
    } volatile tmp;
    tmp.b = last;
    if (last <= p->f4)
    {
        _invalid_parameter_noinfo();
    }
    p = (GraphicsStructures::NodeVec *)(last - 4);
    if (!((unsigned)p < v->f8))
    {
        _invalid_parameter_noinfo();
    }
    SetAttribute(*(void **)p, (void *)s_RevoluteFlags, buf);
}

// From
// src/Physics/0x005AE680_GraphicsStructures_PHYToXMLBuilder_SetSphericalSwingAxis.cpp
// FUNCTION: 0x005AE680
void GraphicsStructures::PHYToXMLBuilder::SetSphericalSwingAxis(const Math::Vector4f &param)
{
    static const wchar_t *s_SwingAxis = L"SwingAxis";
    GraphicsStructures::NodeVec *p = (GraphicsStructures::NodeVec *)&nodes8;
    unsigned last = p->f8;
    if (p->f4 > last)
    {
        _invalid_parameter_noinfo();
    }
    GraphicsStructures::NodeVec *v = p;
    struct
    {
        unsigned a;
        unsigned b;
    } volatile tmp;
    tmp.b = last;
    if (last <= p->f4)
    {
        _invalid_parameter_noinfo();
    }
    p = (GraphicsStructures::NodeVec *)(last - 4);
    if (!((unsigned)p < v->f8))
    {
        _invalid_parameter_noinfo();
    }
    void *value = FormatVec3((void *)&param);
    SetAttribute(*(void **)p, (void *)s_SwingAxis, value);
}

// From
// src/Physics/0x005AE6E0_GraphicsStructures_PHYToXMLBuilder_SetSphericalTwistLimits.cpp
// FUNCTION: 0x005AE6E0
void GraphicsStructures::PHYToXMLBuilder::SetSphericalTwistLimits(float *a, float *b)
{
    static const wchar_t *s_TwistLimit = L"TwistLimit";
    ECBase::ECString *s = &str20;
    ECBase::ECString::Format(s, (unsigned short *)L"%f %f %f %f %f %f", (double)a[0], (double)a[1], (double)a[2],
                             (double)b[0], (double)b[1], (double)b[2]);
    void *value = (void *)s->c_str();
    NodeVec *p = (NodeVec *)&nodes8;
    __declspec(align(64)) unsigned last = p->f8;
    if (p->f4 > last)
        _invalid_parameter_noinfo();
    NodeVec *v = p;
    struct
    {
        unsigned a;
        unsigned b;
    } volatile tmp;
    tmp.b = last;
    if (last <= p->f4)
        _invalid_parameter_noinfo();
    p = (NodeVec *)(last - 4);
    if (!((unsigned)p < v->f8))
        _invalid_parameter_noinfo();
    SetAttribute(*(void **)p, (void *)s_TwistLimit, value);
}

// From
// src/Physics/0x005AE790_GraphicsStructures_PHYToXMLBuilder_SetSphericalSwingLimit.cpp
// FUNCTION: 0x005AE790
void GraphicsStructures::PHYToXMLBuilder::SetSphericalSwingLimit(const Math::Vector4f &param)
{
    static const wchar_t *s_SwingLimit = L"SwingLimit";
    GraphicsStructures::NodeVec *p = (GraphicsStructures::NodeVec *)&nodes8;
    unsigned last = p->f8;
    if (p->f4 > last)
    {
        _invalid_parameter_noinfo();
    }
    GraphicsStructures::NodeVec *v = p;
    struct
    {
        unsigned a;
        unsigned b;
    } volatile tmp;
    tmp.b = last;
    if (last <= p->f4)
    {
        _invalid_parameter_noinfo();
    }
    p = (GraphicsStructures::NodeVec *)(last - 4);
    if (!((unsigned)p < v->f8))
    {
        _invalid_parameter_noinfo();
    }
    void *value = FormatVec3((void *)&param);
    SetAttribute(*(void **)p, (void *)s_SwingLimit, value);
}

// From
// src/Physics/0x005AE7F0_GraphicsStructures_PHYToXMLBuilder_SetSphericalTwistSpring.cpp
// FUNCTION: 0x005AE7F0
void GraphicsStructures::PHYToXMLBuilder::SetSphericalTwistSpring(const Math::Vector4f &param)
{
    static const wchar_t *s_TwistSpring = L"TwistSpring";
    GraphicsStructures::NodeVec *p = (GraphicsStructures::NodeVec *)&nodes8;
    unsigned last = p->f8;
    if (p->f4 > last)
    {
        _invalid_parameter_noinfo();
    }
    GraphicsStructures::NodeVec *v = p;
    struct
    {
        unsigned a;
        unsigned b;
    } volatile tmp;
    tmp.b = last;
    if (last <= p->f4)
    {
        _invalid_parameter_noinfo();
    }
    p = (GraphicsStructures::NodeVec *)(last - 4);
    if (!((unsigned)p < v->f8))
    {
        _invalid_parameter_noinfo();
    }
    void *value = FormatVec3((void *)&param);
    SetAttribute(*(void **)p, (void *)s_TwistSpring, value);
}

// From
// src/Physics/0x005AE850_GraphicsStructures_PHYToXMLBuilder_SetSphericalSwingSpring.cpp
// FUNCTION: 0x005AE850
void GraphicsStructures::PHYToXMLBuilder::SetSphericalSwingSpring(const Math::Vector4f &param)
{
    static const wchar_t *s_SwingSpring = L"SwingSpring";
    GraphicsStructures::NodeVec *p = (GraphicsStructures::NodeVec *)&nodes8;
    unsigned last = p->f8;
    if (p->f4 > last)
    {
        _invalid_parameter_noinfo();
    }
    GraphicsStructures::NodeVec *v = p;
    struct
    {
        unsigned a;
        unsigned b;
    } volatile tmp;
    tmp.b = last;
    if (last <= p->f4)
    {
        _invalid_parameter_noinfo();
    }
    p = (GraphicsStructures::NodeVec *)(last - 4);
    if (!((unsigned)p < v->f8))
    {
        _invalid_parameter_noinfo();
    }
    void *value = FormatVec3((void *)&param);
    SetAttribute(*(void **)p, (void *)s_SwingSpring, value);
}

// From
// src/Physics/0x005AE8B0_GraphicsStructures_PHYToXMLBuilder_SetSphericalFlags.cpp
// FUNCTION: 0x005AE8B0
void GraphicsStructures::PHYToXMLBuilder::SetSphericalFlags(unsigned flags)
{
    static const wchar_t *s_SphereFlags = L"SphereFlags";
    wchar_t buf[32];
    swprintf(buf, L"%u", flags);
    GraphicsStructures::NodeVec *p = (GraphicsStructures::NodeVec *)&nodes8;
    unsigned last = p->f8;
    if (p->f4 > last)
    {
        _invalid_parameter_noinfo();
    }
    GraphicsStructures::NodeVec *v = p;
    struct
    {
        unsigned a;
        unsigned b;
    } volatile tmp;
    tmp.b = last;
    if (last <= p->f4)
    {
        _invalid_parameter_noinfo();
    }
    p = (GraphicsStructures::NodeVec *)(last - 4);
    if (!((unsigned)p < v->f8))
    {
        _invalid_parameter_noinfo();
    }
    SetAttribute(*(void **)p, (void *)s_SphereFlags, buf);
}

// From src/Physics/0x005AE970_GraphicsStructures_PHYToXMLBuilder_PushNode.cpp
// FUNCTION: 0x005AE970
void GraphicsStructures::PHYToXMLBuilder::PushNode(void *element)
{
    void *vt = *(void **)element;
    ((void(__stdcall *)(void *))((void **)vt)[1])(element);
    nodes8.push_back(element);
}

// From src/Physics/0x005AE990_GraphicsStructures_PHYToXMLBuilder_PopNode.cpp
// FUNCTION: 0x005AE990
int GraphicsStructures::PHYToXMLBuilder::PopNode()
{
    NodeVectorView *v = (NodeVectorView *)&nodes8;
    struct
    {
        unsigned a;
        unsigned b;
    } volatile tmp;
    unsigned last = v->last;
    if (v->second > last)
    {
        _invalid_parameter_noinfo();
    }
    tmp.b = last;
    if (last <= v->second)
    {
        _invalid_parameter_noinfo();
    }
    unsigned p = last - 4;
    if (p >= v->last)
    {
        _invalid_parameter_noinfo();
    }
    void *e = *(void **)p;
    typedef void(__stdcall * DelFn)(void *);
    DelFn f = (DelFn)((*(void ***)e)[2]);
    f(e);
    unsigned sec = v->second;
    int cnt;
    if (sec == 0)
    {
        cnt = 0;
    }
    else
    {
        cnt = (int)(v->last - sec) >> 2;
    }
    int n = cnt - 1;
    v->resize(n);
    return n;
}

// From
// src/Physics/0x005AEA10_GraphicsStructures_PHYToXMLBuilder_PHYToXMLBuilder.cpp
// FUNCTION: 0x005AEA10
GraphicsStructures::PHYToXMLBuilder::PHYToXMLBuilder() : nodes8(0), shapeType(-1), jointType(-1)
{
    CoCreateInstance(*(const IID *)&DAT_00B57F90, 0, 0x17, *(const IID *)&DAT_00B57FA0, (void **)&obj4);
    static void *s_PHY = (void *)L"PHY";
    void *out;
    CreateElement(obj4, 0, s_PHY, &out);
    void *element = out;
    PushNode(element);
    typedef void(__stdcall * Fn)(void *);
    Fn fn = (Fn)(*(void ***)element)[2];
    fn(element);
}

// From src/Physics/0x005AEAD0_GraphicsStructures_PHYToXMLBuilder_BeginNode.cpp
// FUNCTION: 0x005AEAD0
void GraphicsStructures::PHYToXMLBuilder::BeginNode(const ECBase::ECString &node)
{
    static void *s_Node = (void *)L"Node";
    static void *s_Name = (void *)L"Name";
    void *parent = *nodes8.rbegin();
    {
        IUnknown *element;
        CreateElement(obj4, parent, s_Node, (void **)&element);
        SetAttribute(element, s_Name, (void *)node.c_str());
        PushNode(element);
        element->Release();
    }
}

// From src/Physics/0x005AEB60_GraphicsStructures_PHYToXMLBuilder_EndNode.cpp
// FUNCTION: 0x005AEB60
void GraphicsStructures::PHYToXMLBuilder::EndNode()
{
    PopNode();
}

// From
// src/Physics/0x005AEB70_GraphicsStructures_PHYToXMLBuilder_BeginCollisionObject.cpp
// FUNCTION: 0x005AEB70
void GraphicsStructures::PHYToXMLBuilder::BeginCollisionObject()
{
    GraphicsStructures::NodeVec *p = (GraphicsStructures::NodeVec *)&nodes8;
    static const wchar_t *s_CollisionObject = L"CollisionObject";
    unsigned ebx = p->f8;
    if (p->f4 > ebx)
    {
        _invalid_parameter_noinfo();
    }
    GraphicsStructures::NodeVec *v = p;
    volatile unsigned local4 = ebx;
    if (ebx <= p->f4)
    {
        _invalid_parameter_noinfo();
    }
    p = (GraphicsStructures::NodeVec *)(ebx - 4);
    if (!((unsigned)p < v->f8))
    {
        _invalid_parameter_noinfo();
    }
    void *volatile local8;
    CreateElement(obj4, *(void **)p, (void *)s_CollisionObject, (void **)&local8);
    void *element = local8;
    PushNode(element);
    typedef void(__stdcall * Fn)(void *);
    void **vt = *(void ***)element;
    Fn fn = (Fn)vt[2];
    fn(element);
}

// From src/Physics/0x005AEBE0_GraphicsStructures_PHYToXMLBuilder_BeginShape.cpp
// FUNCTION: 0x005AEBE0
void GraphicsStructures::PHYToXMLBuilder::BeginShape()
{
    GraphicsStructures::NodeVec *p = (GraphicsStructures::NodeVec *)&nodes8;
    shapeType = -1;
    unsigned ebx = p->f8;
    if (p->f4 > ebx)
    {
        _invalid_parameter_noinfo();
    }
    GraphicsStructures::NodeVec *v = p;
    volatile unsigned local4 = ebx;
    if (ebx <= p->f4)
    {
        _invalid_parameter_noinfo();
    }
    p = (GraphicsStructures::NodeVec *)(ebx - 4);
    if (!((unsigned)p < v->f8))
    {
        _invalid_parameter_noinfo();
    }
    static void *s_Shape = (void *)L"Shape";
    void *local8;
    CreateElement(obj4, *(void **)p, s_Shape, &local8);
    void *element = local8;
    PushNode(element);
    typedef void(__stdcall * Fn)(void *);
    void **vt = *(void ***)element;
    Fn fn = (Fn)vt[2];
    fn(element);
}

// From src/Physics/0x005AEC60_GraphicsStructures_PHYToXMLBuilder_EndShape.cpp
// FUNCTION: 0x005AEC60
void GraphicsStructures::PHYToXMLBuilder::AddShape()
{
    shapeType = -1;
    PopNode();
}

// From src/Physics/0x005AEC70_GraphicsStructures_PHYToXMLBuilder_BeginJoint.cpp
// FUNCTION: 0x005AEC70
void GraphicsStructures::PHYToXMLBuilder::BeginJoint()
{
    GraphicsStructures::NodeVec *p = (GraphicsStructures::NodeVec *)&nodes8;
    jointType = -1;
    unsigned ebx = p->f8;
    if (p->f4 > ebx)
    {
        _invalid_parameter_noinfo();
    }
    GraphicsStructures::NodeVec *v = p;
    volatile unsigned local4 = ebx;
    if (ebx <= p->f4)
    {
        _invalid_parameter_noinfo();
    }
    p = (GraphicsStructures::NodeVec *)(ebx - 4);
    if (!((unsigned)p < v->f8))
    {
        _invalid_parameter_noinfo();
    }
    static void *s_Joint = (void *)L"Joint";
    void *local8;
    CreateElement(obj4, *(void **)p, s_Joint, &local8);
    void *element = local8;
    PushNode(element);
    typedef void(__stdcall * Fn)(void *);
    void **vt = *(void ***)element;
    Fn fn = (Fn)vt[2];
    fn(element);
}

// From src/Physics/0x005AECF0_GraphicsStructures_PHYToXMLBuilder_EndJoint.cpp
// FUNCTION: 0x005AECF0
void GraphicsStructures::PHYToXMLBuilder::AddJoint()
{
    jointType = -1;
    PopNode();
}

// From
// src/Physics/0x005AED00_GraphicsStructures_PHYToXMLBuilder_GetBlueprint.cpp
// FUNCTION: 0x005AED00
Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> GraphicsStructures::PHYToXMLBuilder::
    GetBlueprint()
{
    return Multithreading::SynchSafePointer<ObjectBlueprint>(0);
}

// From
// src/Physics/0x005ACDC0_GraphicsStructures_PHYToXMLBuilder_CreateElement.cpp
// FUNCTION: 0x005ACDC0
bool GraphicsStructures::PHYToXMLBuilder::CreateElement(void *document, void *parent, void *name, void **outElement)
{
    BSTR bstr = SysAllocString((const OLECHAR *)name);
    int(__stdcall * create)(void *, BSTR, void **) = (int(__stdcall *)(void *, BSTR, void **))(*(void ***)document)[47];
    name = 0;
    int hr = create(document, bstr, (void **)&name);
    SysFreeString(bstr);
    if (hr < 0)
    {
        return false;
    }
    if (parent != 0)
    {
        hr = ((int(__stdcall *)(void *, void *, void *))(*(void ***)parent)[21])(parent, name, 0);
    }
    else
    {
        hr = ((int(__stdcall *)(void *, void *))(*(void ***)document)[46])(document, name);
    }
    if (hr >= 0)
    {
        *outElement = name;
        return true;
    }
    ((int(__stdcall *)(void *))(*(void ***)name)[2])(name);
    return false;
}

// From
// src/Physics/0x005ACE50_GraphicsStructures_PHYToXMLBuilder_SetAttribute.cpp
// FUNCTION: 0x005ACE50
bool GraphicsStructures::PHYToXMLBuilder::SetAttribute(void *element, void *name, void *value)
{
    BSTR bstrValue = SysAllocString((const OLECHAR *)value);
    BSTR bstrName = SysAllocString((const OLECHAR *)name);
    PHYVariant v;
    v.vt = 8;
    v.bstrVal = bstrValue;
    int hr = ((PHYSetAttrFn)(*(void ***)element)[45])(element, bstrName, v);
    SysFreeString(bstrName);
    SysFreeString(bstrValue);
    return hr >= 0;
}

// From src/Physics/0x005ACEF0_GraphicsStructures_PHYToXMLBuilder_FormatVec3.cpp
// FUNCTION: 0x005ACEF0
void *GraphicsStructures::PHYToXMLBuilder::FormatVec3(void *v)
{
    ECBase::ECString *s = &str20;
    float *p = (float *)v;
    ECBase::ECString::Format(s, (unsigned short *)L"%f %f %f", (double)p[0], (double)p[1], (double)p[2]);
    return (void *)s->c_str();
}

// From src/Physics/0x005ACF30_GraphicsStructures_PHYToXMLBuilder_FormatVec4.cpp
// FUNCTION: 0x005ACF30
void *GraphicsStructures::PHYToXMLBuilder::FormatVec4(void *v)
{
    ECBase::ECString *s = &str20;
    float *p = (float *)v;
    ECBase::ECString::Format(s, (unsigned short *)L"%f %f %f %f", (double)p[0], (double)p[1], (double)p[2],
                             (double)p[3]);
    return (void *)s->c_str();
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GraphicsStructures::PHYToXMLBuilder::SetD6SwingLimits(float *,float *)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GraphicsStructures::PHYToXMLBuilder::SetD6SwingMotion(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GraphicsStructures::PHYToXMLBuilder::SetD6TwistLimits(float *,float *)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GraphicsStructures::PHYToXMLBuilder::SetPulleyPoints(__m128 const *,__m128 const *)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GraphicsStructures::PHYToXMLBuilder::SetSphericalProjectionMode(float,int)
{}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GraphicsStructures::PHYToXMLBuilder::BeginRoot(void *)
{}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GraphicsStructures::PHYToXMLBuilder::SetCollisionObjectCollisionGroup(unsigned int)
{}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GraphicsStructures::PHYToXMLBuilder::SetCollisionObjectDensity(float)
{}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GraphicsStructures::PHYToXMLBuilder::SetCollisionObjectVolume(float)
{}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GraphicsStructures::PHYToXMLBuilder::SetD6DriveAngularVelocity(Math::Vector4f const &)
{}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GraphicsStructures::PHYToXMLBuilder::SetD6DriveLinearVelocity(Math::Vector4f const &)
{}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GraphicsStructures::PHYToXMLBuilder::SetD6DriveOrientation(Quaternion const &)
{}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GraphicsStructures::PHYToXMLBuilder::SetD6DrivePosition(Math::Vector4f const &)
{}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GraphicsStructures::PHYToXMLBuilder::SetD6Flags(int)
{}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GraphicsStructures::PHYToXMLBuilder::SetD6GearRatio(float)
{}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GraphicsStructures::PHYToXMLBuilder::SetD6LinearLimit(Math::Vector4f const &)
{}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GraphicsStructures::PHYToXMLBuilder::SetD6TwistMotionOrDistanceFlags(unsigned int)
{}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GraphicsStructures::PHYToXMLBuilder::SetJointMaxForce(float)
{}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GraphicsStructures::PHYToXMLBuilder::SetJointMaxTorque(float)
{}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GraphicsStructures::PHYToXMLBuilder::SetObjectVolume(float)
{}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GraphicsStructures::PHYToXMLBuilder::SetPulleyDistance(float)
{}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GraphicsStructures::PHYToXMLBuilder::SetPulleyFlags(unsigned int)
{}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GraphicsStructures::PHYToXMLBuilder::SetPulleyRatio(float)
{}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GraphicsStructures::PHYToXMLBuilder::SetPulleyStiffness(float)
{}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GraphicsStructures::PHYToXMLBuilder::SetShapeCollisionGroup(unsigned int)
{}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GraphicsStructures::PHYToXMLBuilder::SetShapeMeshHeightFieldAxis(int)
{}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GraphicsStructures::PHYToXMLBuilder::SetShapeMeshHeightFieldExtent(float)
{}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GraphicsStructures::PHYToXMLBuilder::SetShapePhysicsMaterialName(void *)
{}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GraphicsStructures::PHYToXMLBuilder::SetShapeVolume(float)
{}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GraphicsStructures::PHYToXMLBuilder::SetSphericalJointSpring(Math::Vector4f const &)
{}

// the exe folds this trivial body with Stub::NoOp_12 (0x0048D0A0)
void GraphicsStructures::PHYToXMLBuilder::SetD6LinearMotion(int,int,int)
{}

// the exe folds this trivial body with Stub::NoOp_12 (0x0048D0A0)
void GraphicsStructures::PHYToXMLBuilder::SetD6Projection(unsigned int,float,float)
{}

// the exe folds this trivial body with Stub::NoOp_12 (0x0048D0A0)
void GraphicsStructures::PHYToXMLBuilder::SetPulleyMotor(float,float,bool)
{}

// the exe folds this trivial body with Stub::NoOp_12 (0x0048D0A0)
void GraphicsStructures::PHYToXMLBuilder::SetRevoluteProjection(int,float,float)
{}

// the exe folds this trivial body with bytes c21400cccccc (0x0041CB20)
void GraphicsStructures::PHYToXMLBuilder::SetD6Drive(unsigned int,unsigned int,float,float,float)
{}
