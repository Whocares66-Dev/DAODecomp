#include "PCH/PhysicsPCH.h"
#include "GraphicsStructures/PHYTypes.h"
#include "GraphicsStructures/PHYToXMLBuilder.h"
#include "Physics/PhysicsManager.h"
#include "Physics/MemoryStream.h"
#ifndef WIN32
#define WIN32
#endif
#include <NxConvexMesh.h>
#include <NxTriangleMesh.h>
#include <cloth/NxClothMesh.h>
#include <NxConvexMeshDesc.h>
#include <NxTriangleMeshDesc.h>
#include <cloth/NxClothMeshDesc.h>
#include <stddef.h>
#include <string.h>
#include "Multithreading/SynchSafePointer.h"
#include "Quaternion.h"

extern template void ECBase::PoolString::resize(ECBase::PoolString::size_type);

// The VC8 SDK's IID_PPV_ARGS helper needs an inline instantiation under /Ob1.
template inline void **IID_PPV_ARGS_Helper(IXMLDOMDocument **);

// PopNode calls the out-of-line single-argument resize at 0x005AE960.
template __declspec(noinline) void std::vector<IXMLDOMElement *>::resize(size_type);

// FUNCTION: 0x005ACD50
void GraphicsStructures::PHYToXMLBuilder::GetXml(ECBase::ECString *outWString)
{
    BSTR local;
    HRESULT hr = xmlDocument->get_xml(&local);
    if (SUCCEEDED(hr))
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

// FUNCTION: 0x005ACDC0
bool GraphicsStructures::PHYToXMLBuilder::CreateElement(IXMLDOMDocument *document, IXMLDOMNode *parent,
                                                        const wchar_t *name, IXMLDOMElement **outElement)
{
    BSTR bstr = SysAllocString(name);
    IXMLDOMElement *elem = 0;
    HRESULT hr = document->createElement(bstr, &elem);
    SysFreeString(bstr);
    if (FAILED(hr))
    {
        return false;
    }
    if (parent != 0)
    {
        hr = parent->appendChild(elem, 0);
    }
    else
    {
        hr = document->putref_documentElement(elem);
    }
    if (SUCCEEDED(hr))
    {
        *outElement = elem;
        return true;
    }
    elem->Release();
    return false;
}

// FUNCTION: 0x005ACE50
bool GraphicsStructures::PHYToXMLBuilder::SetAttribute(IXMLDOMElement *element, const wchar_t *name,
                                                       const wchar_t *value)
{
    BSTR bstrValue = SysAllocString(value);
    BSTR bstrName = SysAllocString(name);
    VARIANT v;
    v.vt = VT_BSTR;
    v.bstrVal = bstrValue;
    HRESULT hr = element->setAttribute(bstrName, v);
    SysFreeString(bstrName);
    SysFreeString(bstrValue);
    return SUCCEEDED(hr);
}

// The inline destructor of the builder interface: its out-of-line copy is
// emitted with the PHYBuilder vftable that the constructor builds.
// FUNCTION: 0x005ACEC0 GraphicsStructures::PHYBuilder::~PHYBuilder
// FUNCTION: 0x005ACED0 GraphicsStructures::PHYBuilder::`scalar deleting destructor'

// FUNCTION: 0x005ACEF0
const wchar_t *GraphicsStructures::PHYToXMLBuilder::FormatVec3(const float *p)
{
    ECBase::ECString::Format(&buffer, L"%f %f %f", p[0], p[1], p[2]);
    return buffer.c_str();
}

// FUNCTION: 0x005ACF30
const wchar_t *GraphicsStructures::PHYToXMLBuilder::FormatVec4(const float *p)
{
    ECBase::ECString::Format(&buffer, L"%f %f %f %f", p[0], p[1], p[2], p[3]);
    return buffer.c_str();
}

// FUNCTION: 0x005ACF80
GraphicsStructures::PHYToXMLBuilder::~PHYToXMLBuilder()
{
    xmlDocument->Release();
    xmlDocument = 0;
}

// FUNCTION: 0x005AD000
void GraphicsStructures::PHYToXMLBuilder::SetCollisionObjectType(int type)
{
    static wchar_t *s_Static = L"Static";
    static wchar_t *s_Dynamic = L"Dynamic";
    static wchar_t *s_Kinematic = L"Kinematic";
    switch (type)
    {
    case 0:
        SetAttribute(*nodes.rbegin(), s_Dynamic, L"true");
        break;
    case 1:
        SetAttribute(*nodes.rbegin(), s_Kinematic, L"true");
        break;
    case 2:
        SetAttribute(*nodes.rbegin(), s_Static, L"true");
        break;
    }
}

// FUNCTION: 0x005AD110
void GraphicsStructures::PHYToXMLBuilder::SetShapeName(const wchar_t *wideName)
{
    static const wchar_t *s_Name = L"Name";
    SetAttribute(*nodes.rbegin(), s_Name, wideName);
}

// FUNCTION: 0x005AD170
void GraphicsStructures::PHYToXMLBuilder::SetShapeType(int shape)
{
    static const wchar_t *s_Type = L"Type";
    const wchar_t *value = 0;
    shapeType = shape;
    switch (shape)
    {
    case kBoxShape:
        value = L"Box";
        break;
    case kCapsuleShape:
        value = L"Capsule";
        break;
    case kConvexShape:
        value = L"Convex";
        break;
    case kMeshShape:
        value = L"Mesh";
        break;
    case kSphereShape:
        value = L"Sphere";
        break;
    }
    SetAttribute(*nodes.rbegin(), s_Type, value);
}

// FUNCTION: 0x005AD220
void GraphicsStructures::PHYToXMLBuilder::SetShapeAllowEmitterSpawn(bool allow)
{
    static const wchar_t *s_AllowEmitterSpawn = L"AllowEmitterSpawn";
    const wchar_t *value = allow ? L"true" : L"false";
    SetAttribute(*nodes.rbegin(), s_AllowEmitterSpawn, value);
}

// FUNCTION: 0x005AD290
void GraphicsStructures::PHYToXMLBuilder::SetShapeFadeable(bool fadeable)
{
    static const wchar_t *s_Fadeable = L"Fadeable";
    const wchar_t *str = fadeable ? L"true" : L"false";
    SetAttribute(*nodes.rbegin(), s_Fadeable, str);
}

// FUNCTION: 0x005AD300
void GraphicsStructures::PHYToXMLBuilder::SetShapeRadius(float radius)
{
    static const wchar_t *s_Radius = L"Radius";
    ECBase::ECString::Format(&buffer, L"%f", radius);
    SetAttribute(*nodes.rbegin(), s_Radius, buffer.c_str());
}

// FUNCTION: 0x005AD390
void GraphicsStructures::PHYToXMLBuilder::SetShapeHeight(float height)
{
    wchar_t buf[256];
    static const wchar_t *s_Height = L"Height";
    swprintf(buf, L"%f", height);
    SetAttribute(*nodes.rbegin(), s_Height, buf);
}

// FUNCTION: 0x005AD430
void GraphicsStructures::PHYToXMLBuilder::SetShapeBoxDimensions(float x, float y, float z)
{
    static const wchar_t *s_DimX = L"DimX";
    static const wchar_t *s_DimY = L"DimY";
    static const wchar_t *s_DimZ = L"DimZ";
    wchar_t buf[256];
    swprintf(buf, L"%f", x);
    SetAttribute(*nodes.rbegin(), s_DimX, buf);
    swprintf(buf, L"%f", y);
    SetAttribute(*nodes.rbegin(), s_DimY, buf);
    swprintf(buf, L"%f", z);
    SetAttribute(*nodes.rbegin(), s_DimZ, buf);
}

// FUNCTION: 0x005AD580
void GraphicsStructures::PHYToXMLBuilder::SetShapePose(const Math::Vector4f *position, const Quaternion *rotation)
{
    static const wchar_t *s_Position = L"Position";
    static const wchar_t *s_Rotation = L"Rotation";
    SetAttribute(*nodes.rbegin(), s_Position, FormatVec4(&position->x));
    SetAttribute(*nodes.rbegin(), s_Rotation, FormatVec4(&rotation->x));
}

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
        SetAttribute(*nodes.rbegin(), s_GROUP_MASK_ALL, L"true");
    }
    if (mask & 1)
    {
        SetAttribute(*nodes.rbegin(), s_GROUP_MASK_ITEMS, L"true");
    }
    if (mask & 2)
    {
        SetAttribute(*nodes.rbegin(), s_GROUP_MASK_CREATURES, L"true");
    }
    if (mask & 4)
    {
        SetAttribute(*nodes.rbegin(), s_GROUP_MASK_PLACEABLES, L"true");
    }
    if (mask & 8)
    {
        SetAttribute(*nodes.rbegin(), s_GROUP_MASK_TRIGGERS, L"true");
    }
    if (mask & 0x20)
    {
        SetAttribute(*nodes.rbegin(), s_GROUP_MASK_STATICGEOMETRY, L"true");
    }
    if (mask & 0x1000000)
    {
        SetAttribute(*nodes.rbegin(), s_GROUP_MASK_NONWALKABLE, L"true");
    }
    if (mask & 0x2000000)
    {
        SetAttribute(*nodes.rbegin(), s_GROUP_MASK_WALKABLE, L"true");
    }
    if (mask & 0x100)
    {
        SetAttribute(*nodes.rbegin(), s_GROUP_MASK_WATER, L"true");
    }
    if (mask & 0x10000)
    {
        SetAttribute(*nodes.rbegin(), s_GROUP_MASK_TERRAIN_WALL, L"true");
    }
}

// Mesh descriptors specify byte strides, including for 16-bit triangle indices.
template <class T> static inline T ReadTriangleIndex(const char *data, unsigned int index)
{
    T value;
    memcpy(&value, data + index * sizeof(T), sizeof(value));
    return value;
}

// FUNCTION: 0x005AD940
void GraphicsStructures::PHYToXMLBuilder::SetShapeCookedData(Physics::MemoryStream *cookedStream)
{
    static const wchar_t *s_VertexData = L"VertexData";
    static const wchar_t *s_length = L"length";
    static const wchar_t *s_IndexData = L"IndexData";
    Physics::PhysicsManager *manager = Physics::PhysicsManager::Get();
    unsigned vertexCount, triangleCount, vertexStride, triangleStride;
    const void *vertices;
    const void *triangles;
    bool shortIndices;
    switch (shapeType)
    {
    case kConvexShape: {
        NxConvexMeshDesc desc;
        NxConvexMesh *mesh = manager->CreateConvexMesh(cookedStream);
        mesh->saveToDesc(desc);
        manager->ReleaseConvexMesh(mesh);
        vertexStride = desc.pointStrideBytes;
        vertices = desc.points;
        vertexCount = desc.numVertices;
        triangles = desc.triangles;
        triangleStride = desc.triangleStrideBytes;
        shortIndices = (desc.flags & NX_CF_16_BIT_INDICES) != 0;
        triangleCount = desc.numTriangles;
        break;
    }
    case kMeshShape: {
        NxTriangleMeshDesc desc;
        NxTriangleMesh *mesh = manager->CreateTriangleMesh(cookedStream);
        mesh->saveToDesc(desc);
        manager->ReleaseTriangleMesh(mesh);
        vertexStride = desc.pointStrideBytes;
        vertices = desc.points;
        vertexCount = desc.numVertices;
        triangles = desc.triangles;
        triangleStride = desc.triangleStrideBytes;
        shortIndices = (desc.flags & NX_MF_16_BIT_INDICES) != 0;
        triangleCount = desc.numTriangles;
        break;
    }
    case kClothShape: {
        NxClothMeshDesc desc;
        NxClothMesh *mesh = manager->CreateClothMesh(cookedStream);
        mesh->saveToDesc(desc);
        manager->ReleaseClothMesh(mesh);
        vertexStride = desc.pointStrideBytes;
        vertices = desc.points;
        vertexCount = desc.numVertices;
        triangles = desc.triangles;
        triangleStride = desc.triangleStrideBytes;
        shortIndices = (desc.flags & NX_MF_16_BIT_INDICES) != 0;
        triangleCount = desc.numTriangles;
        break;
    }
    default:
        return;
    }
    delete cookedStream;
    ECBase::ECString tmp;
    ECBase::ECString text;
    for (unsigned i = 0; i < vertexCount; ++i)
    {
        const NxVec3 *point = static_cast<const NxVec3 *>(vertices);
        __declspec(align(64)) NxVec3 v(point->x, point->y, point->z);
        vertices = static_cast<const char *>(vertices) + vertexStride;
        ECBase::ECString::Format(&tmp, L"%f %f %f\n", v.x, v.y, v.z);
        text.append(tmp);
    }
    IXMLDOMElement *element;
    CreateElement(xmlDocument, *nodes.rbegin(), s_VertexData, &element);
    wchar_t buf[512];
    swprintf(buf, L"%u", vertexCount);
    SetAttribute(element, s_length, buf);
    BSTR value = SysAllocString(text.c_str());
    element->put_text(value);
    SysFreeString(value);
    text.resize(0);
    if (shortIndices)
    {
        for (unsigned i = 0; i < triangleCount; ++i)
        {
            const char *indices = static_cast<const char *>(triangles);
            NxU16 a = ReadTriangleIndex<NxU16>(indices, 0);
            NxU16 b = ReadTriangleIndex<NxU16>(indices, 1);
            NxU16 c = ReadTriangleIndex<NxU16>(indices, 2);
            triangles = indices + triangleStride;
            ECBase::ECString::Format(&tmp, L"%hu %hu %hu\n", a, b, c);
            text.append(tmp);
        }
    }
    else
    {
        for (unsigned i = 0; i < triangleCount; ++i)
        {
            const char *indices = static_cast<const char *>(triangles);
            NxU32 a = ReadTriangleIndex<NxU32>(indices, 0);
            NxU32 b = ReadTriangleIndex<NxU32>(indices, 1);
            NxU32 c = ReadTriangleIndex<NxU32>(indices, 2);
            triangles = indices + triangleStride;
            ECBase::ECString::Format(&tmp, L"%u %u %u\n", a, b, c);
            text.append(tmp);
        }
    }
    CreateElement(xmlDocument, *nodes.rbegin(), s_IndexData, &element);
    value = SysAllocString(text.c_str());
    element->put_text(value);
    SysFreeString(value);
}

// FUNCTION: 0x005ADE50
void GraphicsStructures::PHYToXMLBuilder::SetJointType(int type)
{
    static const wchar_t *s_Type = L"Type";
    const wchar_t *value;
    jointType = type;
    switch (type)
    {
    case kCylindricalJoint:
        value = L"Cylindrical";
        break;
    case kD6Joint:
        value = L"6DOF";
        break;
    case kDistanceJoint:
        value = L"Distance";
        break;
    case kFixedJoint:
        value = L"Fixed";
        break;
    case kPointInPlaneJoint:
        value = L"PointInPlane";
        break;
    case kPointOnLineJoint:
        value = L"PointOnLine";
        break;
    case kPulleyJoint:
        value = L"Pulley";
        break;
    case kPrismaticJoint:
        value = L"Prismatic";
        break;
    case kRevoluteJoint:
        value = L"Revolute";
        break;
    case kSphericalJoint:
        value = L"Spherical";
        break;
    default:
        return;
    }
    SetAttribute(*nodes.rbegin(), s_Type, value);
}

// FUNCTION: 0x005ADF30
void GraphicsStructures::PHYToXMLBuilder::SetJointTarget(const wchar_t *wideTarget)
{
    static const wchar_t *s_Target = L"Target";
    SetAttribute(*nodes.rbegin(), s_Target, wideTarget);
}

// FUNCTION: 0x005ADF90
void GraphicsStructures::PHYToXMLBuilder::SetJointLocalAnchors(const Vector3f *anchor1, const Vector3f *anchor2)
{
    static const wchar_t *s_LocalAnchor1 = L"LocalAnchor1";
    static const wchar_t *s_LocalAnchor2 = L"LocalAnchor2";
    SetAttribute(*nodes.rbegin(), s_LocalAnchor1, FormatVec3(&anchor1->x));
    SetAttribute(*nodes.rbegin(), s_LocalAnchor2, FormatVec3(&anchor2->x));
}

// FUNCTION: 0x005AE040
void GraphicsStructures::PHYToXMLBuilder::SetJointLocalAxes(const Vector3f *axis1, const Vector3f *axis2)
{
    static const wchar_t *s_LocalAxis1 = L"LocalAxis1";
    static const wchar_t *s_LocalAxis2 = L"LocalAxis2";
    SetAttribute(*nodes.rbegin(), s_LocalAxis1, FormatVec3(&axis1->x));
    SetAttribute(*nodes.rbegin(), s_LocalAxis2, FormatVec3(&axis2->x));
}

// FUNCTION: 0x005AE0F0
void GraphicsStructures::PHYToXMLBuilder::SetJointLocalNormals(const Vector3f *normal1, const Vector3f *normal2)
{
    static const wchar_t *s_LocalNormal1 = L"LocalNormal1";
    static const wchar_t *s_LocalNormal2 = L"LocalNormal2";
    SetAttribute(*nodes.rbegin(), s_LocalNormal1, FormatVec3(&normal1->x));
    SetAttribute(*nodes.rbegin(), s_LocalNormal2, FormatVec3(&normal2->x));
}

// FUNCTION: 0x005AE1A0
void GraphicsStructures::PHYToXMLBuilder::SetJointCollisionEnabled(bool enabled)
{
    static const wchar_t *s_CollisionEnabled = L"CollisionEnabled";
    wchar_t buf[16];
    swprintf(buf, enabled ? L"1" : L"0");
    SetAttribute(*nodes.rbegin(), s_CollisionEnabled, buf);
}

// FUNCTION: 0x005AE230
void GraphicsStructures::PHYToXMLBuilder::SetDistanceLimits(float minDistance, float maxDistance)
{
    static const wchar_t *s_MinDistance = L"MinDistance";
    static const wchar_t *s_MaxDistance = L"MaxDistance";
    wchar_t buf[256];
    swprintf(buf, L"%f", maxDistance);
    SetAttribute(*nodes.rbegin(), s_MaxDistance, buf);
    swprintf(buf, L"%f", minDistance);
    SetAttribute(*nodes.rbegin(), s_MinDistance, buf);
}

// FUNCTION: 0x005AE330
void GraphicsStructures::PHYToXMLBuilder::SetDistanceFlags(unsigned flags)
{
    static const wchar_t *s_DistanceFlags = L"DistanceFlags";
    wchar_t buf[256];
    swprintf(buf, L"%u", flags);
    SetAttribute(*nodes.rbegin(), s_DistanceFlags, buf);
}

// FUNCTION: 0x005AE3D0
void GraphicsStructures::PHYToXMLBuilder::SetDistanceSpring(const Math::Vector4f &param)
{
    static const wchar_t *s_Spring = L"Spring";
    SetAttribute(*nodes.rbegin(), s_Spring, FormatVec3(&param.x));
}

// FUNCTION: 0x005AE430
void GraphicsStructures::PHYToXMLBuilder::SetRevoluteLimits(const Vector3f *low, const Vector3f *high)
{
    static const wchar_t *s_Limit = L"Limit";
    ECBase::ECString::Format(&buffer, L"%f %f %f %f %f %f", low->x, low->y, low->z, high->x, high->y, high->z);
    SetAttribute(*nodes.rbegin(), s_Limit, buffer.c_str());
}

// FUNCTION: 0x005AE4E0
void GraphicsStructures::PHYToXMLBuilder::SetRevoluteSpring(const Math::Vector4f &param)
{
    static const wchar_t *s_Spring = L"Spring";
    SetAttribute(*nodes.rbegin(), s_Spring, FormatVec3(&param.x));
}

// FUNCTION: 0x005AE540
void GraphicsStructures::PHYToXMLBuilder::SetRevoluteMotor(float velocityTarget, float maxForce, bool freeSpin)
{
    static const wchar_t *s_Motor = L"Motor";
    ECBase::ECString::Format(&buffer, L"%f %f %d", velocityTarget, maxForce, freeSpin);
    SetAttribute(*nodes.rbegin(), s_Motor, buffer.c_str());
}

// FUNCTION: 0x005AE5E0
void GraphicsStructures::PHYToXMLBuilder::SetRevoluteFlags(unsigned flags)
{
    static const wchar_t *s_RevoluteFlags = L"RevoluteFlags";
    wchar_t buf[64];
    swprintf(buf, L"%u", flags);
    SetAttribute(*nodes.rbegin(), s_RevoluteFlags, buf);
}

// FUNCTION: 0x005AE680
void GraphicsStructures::PHYToXMLBuilder::SetSphericalSwingAxis(const Math::Vector4f &param)
{
    static const wchar_t *s_SwingAxis = L"SwingAxis";
    SetAttribute(*nodes.rbegin(), s_SwingAxis, FormatVec3(&param.x));
}

// FUNCTION: 0x005AE6E0
void GraphicsStructures::PHYToXMLBuilder::SetSphericalTwistLimits(const Vector3f *low, const Vector3f *high)
{
    static const wchar_t *s_TwistLimit = L"TwistLimit";
    ECBase::ECString::Format(&buffer, L"%f %f %f %f %f %f", low->x, low->y, low->z, high->x, high->y, high->z);
    SetAttribute(*nodes.rbegin(), s_TwistLimit, buffer.c_str());
}

// FUNCTION: 0x005AE790
void GraphicsStructures::PHYToXMLBuilder::SetSphericalSwingLimit(const Math::Vector4f &param)
{
    static const wchar_t *s_SwingLimit = L"SwingLimit";
    SetAttribute(*nodes.rbegin(), s_SwingLimit, FormatVec3(&param.x));
}

// FUNCTION: 0x005AE7F0
void GraphicsStructures::PHYToXMLBuilder::SetSphericalTwistSpring(const Math::Vector4f &param)
{
    static const wchar_t *s_TwistSpring = L"TwistSpring";
    SetAttribute(*nodes.rbegin(), s_TwistSpring, FormatVec3(&param.x));
}

// FUNCTION: 0x005AE850
void GraphicsStructures::PHYToXMLBuilder::SetSphericalSwingSpring(const Math::Vector4f &param)
{
    static const wchar_t *s_SwingSpring = L"SwingSpring";
    SetAttribute(*nodes.rbegin(), s_SwingSpring, FormatVec3(&param.x));
}

// FUNCTION: 0x005AE8B0
void GraphicsStructures::PHYToXMLBuilder::SetSphericalFlags(unsigned flags)
{
    static const wchar_t *s_SphereFlags = L"SphereFlags";
    wchar_t buf[32];
    swprintf(buf, L"%u", flags);
    SetAttribute(*nodes.rbegin(), s_SphereFlags, buf);
}

// FUNCTION: 0x005AE940 GraphicsStructures::PHYToXMLBuilder::`scalar deleting destructor'
// FUNCTION: 0x005AE960 std::vector<IXMLDOMElement *>::resize

// FUNCTION: 0x005AE970
void GraphicsStructures::PHYToXMLBuilder::PushNode(IXMLDOMElement *element)
{
    element->AddRef();
    nodes.push_back(element);
}

// FUNCTION: 0x005AE990
int GraphicsStructures::PHYToXMLBuilder::PopNode()
{
    (*nodes.rbegin())->Release();
    int n = nodes.size() - 1;
    nodes.resize(n);
    return n;
}

// FUNCTION: 0x005AEA10
GraphicsStructures::PHYToXMLBuilder::PHYToXMLBuilder() : nodes(0), shapeType(kNoShape), jointType(kNoJoint)
{
    CoCreateInstance(__uuidof(DOMDocument), 0, CLSCTX_ALL, IID_PPV_ARGS(&xmlDocument));
    static const wchar_t *s_PHY = L"PHY";
    IXMLDOMElement *element;
    CreateElement(xmlDocument, 0, s_PHY, &element);
    PushNode(element);
    element->Release();
}

// FUNCTION: 0x005AEAD0
void GraphicsStructures::PHYToXMLBuilder::BeginNode(const ECBase::ECString &node)
{
    static const wchar_t *s_Node = L"Node";
    static const wchar_t *s_Name = L"Name";
    IXMLDOMElement *element;
    CreateElement(xmlDocument, *nodes.rbegin(), s_Node, &element);
    SetAttribute(element, s_Name, node.c_str());
    PushNode(element);
    element->Release();
}

// FUNCTION: 0x005AEB60
void GraphicsStructures::PHYToXMLBuilder::EndNode()
{
    PopNode();
}

// FUNCTION: 0x005AEB70
void GraphicsStructures::PHYToXMLBuilder::BeginCollisionObject()
{
    static const wchar_t *s_CollisionObject = L"CollisionObject";
    IXMLDOMElement *element;
    CreateElement(xmlDocument, *nodes.rbegin(), s_CollisionObject, &element);
    PushNode(element);
    element->Release();
}

// FUNCTION: 0x005AEBE0
void GraphicsStructures::PHYToXMLBuilder::BeginShape()
{
    shapeType = kNoShape;
    static const wchar_t *s_Shape = L"Shape";
    IXMLDOMElement *element;
    CreateElement(xmlDocument, *nodes.rbegin(), s_Shape, &element);
    PushNode(element);
    element->Release();
}

// FUNCTION: 0x005AEC60
void GraphicsStructures::PHYToXMLBuilder::AddShape()
{
    shapeType = kNoShape;
    PopNode();
}

// FUNCTION: 0x005AEC70
void GraphicsStructures::PHYToXMLBuilder::BeginJoint()
{
    jointType = kNoJoint;
    static const wchar_t *s_Joint = L"Joint";
    IXMLDOMElement *element;
    CreateElement(xmlDocument, *nodes.rbegin(), s_Joint, &element);
    PushNode(element);
    element->Release();
}

// FUNCTION: 0x005AECF0
void GraphicsStructures::PHYToXMLBuilder::AddJoint()
{
    jointType = kNoJoint;
    PopNode();
}

// FUNCTION: 0x005AED00
Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> GraphicsStructures::PHYToXMLBuilder::
    GetBlueprint()
{
    return Multithreading::SynchSafePointer<ObjectBlueprint>(0);
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GraphicsStructures::PHYToXMLBuilder::SetD6SwingLimits(const Math::Vector4f &, const Math::Vector4f &)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GraphicsStructures::PHYToXMLBuilder::SetD6SwingMotion(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GraphicsStructures::PHYToXMLBuilder::SetD6TwistLimits(const Math::Vector4f &, const Math::Vector4f &)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GraphicsStructures::PHYToXMLBuilder::SetPulleyPoints(const Vector3f *, const Vector3f *)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void GraphicsStructures::PHYToXMLBuilder::SetSphericalProjectionMode(float, int)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GraphicsStructures::PHYToXMLBuilder::BeginRoot(const wchar_t *wideName)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GraphicsStructures::PHYToXMLBuilder::SetCollisionObjectCollisionGroup(unsigned int)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GraphicsStructures::PHYToXMLBuilder::SetCollisionObjectDensity(float)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GraphicsStructures::PHYToXMLBuilder::SetCollisionObjectVolume(float)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GraphicsStructures::PHYToXMLBuilder::SetD6DriveAngularVelocity(Math::Vector4f const &)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GraphicsStructures::PHYToXMLBuilder::SetD6DriveLinearVelocity(Math::Vector4f const &)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GraphicsStructures::PHYToXMLBuilder::SetD6DriveOrientation(Quaternion const &)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GraphicsStructures::PHYToXMLBuilder::SetD6DrivePosition(Math::Vector4f const &)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GraphicsStructures::PHYToXMLBuilder::SetD6Flags(int)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GraphicsStructures::PHYToXMLBuilder::SetD6GearRatio(float)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GraphicsStructures::PHYToXMLBuilder::SetD6LinearLimit(Math::Vector4f const &)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GraphicsStructures::PHYToXMLBuilder::SetD6TwistMotionOrDistanceFlags(unsigned int)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GraphicsStructures::PHYToXMLBuilder::SetJointMaxForce(float)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GraphicsStructures::PHYToXMLBuilder::SetJointMaxTorque(float)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GraphicsStructures::PHYToXMLBuilder::SetObjectVolume(float)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GraphicsStructures::PHYToXMLBuilder::SetPulleyDistance(float)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GraphicsStructures::PHYToXMLBuilder::SetPulleyFlags(unsigned int)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GraphicsStructures::PHYToXMLBuilder::SetPulleyRatio(float)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GraphicsStructures::PHYToXMLBuilder::SetPulleyStiffness(float)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GraphicsStructures::PHYToXMLBuilder::SetShapeCollisionGroup(unsigned int)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GraphicsStructures::PHYToXMLBuilder::SetShapeMeshHeightFieldAxis(int)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GraphicsStructures::PHYToXMLBuilder::SetShapeMeshHeightFieldExtent(float)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GraphicsStructures::PHYToXMLBuilder::SetShapePhysicsMaterialName(const wchar_t *wideName)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GraphicsStructures::PHYToXMLBuilder::SetShapeVolume(float)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GraphicsStructures::PHYToXMLBuilder::SetSphericalJointSpring(Math::Vector4f const &)
{
}

// the exe folds this trivial body with Stub::NoOp_12 (0x0048D0A0)
void GraphicsStructures::PHYToXMLBuilder::SetD6LinearMotion(int, int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_12 (0x0048D0A0)
void GraphicsStructures::PHYToXMLBuilder::SetD6Projection(unsigned int, float, float)
{
}

// the exe folds this trivial body with Stub::NoOp_12 (0x0048D0A0)
void GraphicsStructures::PHYToXMLBuilder::SetPulleyMotor(float, float, bool)
{
}

// the exe folds this trivial body with Stub::NoOp_12 (0x0048D0A0)
void GraphicsStructures::PHYToXMLBuilder::SetRevoluteProjection(int, float, float)
{
}

// the exe folds this trivial body with bytes c21400cccccc (0x0041CB20)
void GraphicsStructures::PHYToXMLBuilder::SetD6Drive(unsigned int, unsigned int, float, float, float)
{
}

namespace GraphicsStructures
{
namespace PHYXMLUnusedNames
{
// Unreferenced XML attribute name pointers emitted in the original PHYToXMLBuilder TU
// (GOG .data 0x00BF9394, 0x00BF9398, 0x00BF93D0, 0x00BF93E8, 0x00BF93EC, 0x00BF93F4; 24 B .data
// and restores L"GROUP_MASK_CONTROLLERS" at .rdata 0x00AFDD50). External linkage keeps VC8 /O2
// from discarding them.
const wchar_t *s_Density = L"Density";
const wchar_t *s_Volume = L"Volume";
const wchar_t *s_GROUP_MASK_NONE = L"GROUP_MASK_NONE";
const wchar_t *s_GROUP_MASK_CONTROLLERS = L"GROUP_MASK_CONTROLLERS";
const wchar_t *s_GROUP_MASK_EFFECTS = L"GROUP_MASK_EFFECTS";
const wchar_t *s_GROUP_MASK_WAYPOINTS = L"GROUP_MASK_WAYPOINTS";
} // namespace PHYXMLUnusedNames
} // namespace GraphicsStructures
