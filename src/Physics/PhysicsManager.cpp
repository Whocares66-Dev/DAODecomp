// The original translation unit of the object 0x00818680..0x00819770 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#ifndef WIN32
#define WIN32
#endif
#include "Physics/PhysicsManager.h"
#pragma include_alias(                                                                                                 \
    "NxMat34.h",                                                                                                       \
    "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h")
#pragma push_macro("min")
#pragma push_macro("max")
#undef min
#undef max
#include <NxPhysics.h>
#include <PhysXLoader.h>
#include <NxCooking.h>
#include <NxRemoteDebugger.h>
#pragma pop_macro("max")
#pragma pop_macro("min")
#include "Physics/MemoryStream.h"
#include "Physics/PhysicsAllocator.h"
#include "Physics/PhysicsWorld.h"
#include "Physics/PhysicsScene.h"
#include "Physics/MeshShapePrototype.h"
#include "Physics/ConvexShapePrototype.h"
#include "EC/ITimer.h"
#include "ECBase/ECString.h"
#include "ECMemory/Pools.h"
#include "Math/Vector3f.h"
#include "Console/Console.h"
#include "GeodesicSphere.h"
#include <math.h>
#include <xmmintrin.h>

namespace Console
{
void Print(const ECBase::ECString &text, int channel, float seconds);

}

namespace Physics
{
GeodesicSphere *GetGeodesicSphere();

int __cdecl ToNxPlatform(int *platform);

} // namespace Physics

#include <stddef.h>
#include <new>

// 0x004136A0 ECMemory::ReallocateOrAllocate: cdecl, two stack arguments (ptr,
// size).

namespace ECMemory
{
void *__cdecl ReallocateOrAllocate(void *ptr, unsigned int size);

}

#include "Physics/ErrorStream.h"

bool g_physicsReportErrors = true;

// FUNCTION: 0x00818680
bool Physics::PhysicsManager::Lock(bool wait)
{
    if (wait == true)
    {
        return mutex.Lock(-1);
    }
    return mutex.Lock(0);
}

// FUNCTION: 0x008186B0
bool Physics::PhysicsManager::Unlock()
{
    return mutex.Unlock();
}

// FUNCTION: 0x008186C0
void Physics::PhysicsManager::ReleaseTriangleMesh(NxTriangleMesh *mesh)
{
    sdk->releaseTriangleMesh(*mesh);
}

// FUNCTION: 0x008186D0
void Physics::PhysicsManager::ReleaseConvexMesh(NxConvexMesh *mesh)
{
    sdk->releaseConvexMesh(*mesh);
}

// FUNCTION: 0x008186E0
void Physics::PhysicsManager::ReleaseClothMesh(NxClothMesh *mesh)
{
    sdk->releaseClothMesh(*mesh);
}

// FUNCTION: 0x008186F0
void Physics::PhysicsManager::ConnectRemoteDebugger()
{
    NxFoundationSDK *foundation = NxGetFoundationSDK();
    NxRemoteDebugger *debugger = foundation->getRemoteDebugger();
    debugger->connect("localhost", 0x1531, -1);
}

// FUNCTION: 0x00818720
void Physics::PhysicsManager::GetMemoryFootprint(int *total, int *other)
{
    *total = 0;
    *other = 0;
    unsigned int a = 0;
    unsigned int b = 0;
    ECMemory::Statistics((int *)&a, (int *)&b, 0, 7);
    float f = (float)a;
    int r = (int)(f * 0.8f);
    *total = r;
}

// Folded with GUI::ScaleformMemoryAllocator::Alloc (0x00510F10).
void *Physics::PhysicsAllocator::malloc(NxU32 size)
{
    return ::operator new(size);
}

// Folded with FMODMemoryAllocCallback (0x0052D6C0).
void *Physics::PhysicsAllocator::malloc(NxU32 size, NxMemoryType type)
{
    return ::operator new(size);
}

// Folded with GUI::ScaleformDebugMemoryAllocator::Alloc (0x00510F50).
void *Physics::PhysicsAllocator::mallocDEBUG(NxU32 size, const char *fileName, int line, const char *className,
                                             NxMemoryType type)
{
    return ::operator new(size);
}

// Folded with GUI::ScaleformMemoryAllocator::Free (0x00510F00).
void Physics::PhysicsAllocator::free(void *memory)
{
    ::operator delete(memory);
}

// The base's inline virtuals, emitted with its vftable (PhysicsAllocator's
// constructor stores it first).
// FUNCTION: 0x00818770 NxUserAllocator::mallocDEBUG
// FUNCTION: 0x00818790 NxUserAllocator::malloc

// FUNCTION: 0x008187E0
GeodesicSphere *Physics::GetGeodesicSphere()
{
    static GeodesicSphere s_sphere(2);
    return &s_sphere;
}

// FUNCTION: 0x00818870
void Physics::ErrorStream::reportError(NxErrorCode code, const char *message, const char *file, int line)
{
    if (g_physicsReportErrors != 0)
    {
        ECBase::ECString msg(L"");
        msg.append(file);
        msg.append(L" (");
        msg.append(static_cast<long>(line));
        msg.append(L") :");
        switch (code)
        {
        case NXE_INVALID_PARAMETER:
            msg.append(L"Invalid Parameter");
            break;
        case NXE_INVALID_OPERATION:
            msg.append(L"Invalid Operation");
            break;
        case NXE_OUT_OF_MEMORY:
            msg.append(L"Out of Memory");
            break;
        case NXE_INTERNAL_ERROR:
            msg.append(L"Internal Error");
            break;
        default:
            msg.append(L"Unknown Error");
            break;
        case NXE_ASSERTION:
            msg.append(L"Assertion");
            break;
        case NXE_DB_INFO:
            msg.append(L"DB Info");
            break;
        case NXE_DB_WARNING:
            msg.append(L"DB Warning");
            break;
        case NXE_DB_PRINT:
            msg.append(L"DB Print");
            break;
        }
        msg.append(L": ");
        msg.append(message);
    }
}

// FUNCTION: 0x00818AE0
NxAssertResponse Physics::ErrorStream::reportAssertViolation(const char *message, const char *file, int line)
{
    if (g_physicsReportErrors != 0)
    {
        ECBase::ECString msg(L"access violation : ");
        msg.append(message);
        msg.append(L"(");
        msg.append(file);
        msg.append(L" line ");
        msg.append(static_cast<long>(line));
        msg.append(L")");
    }
    return NX_AR_CONTINUE;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void Physics::ErrorStream::print(char const *)
{
}

// FUNCTION: 0x00818C00
Physics::PhysicsManager::~PhysicsManager()
{
    delete timer;
    void *vertices = debug8C;
    ::operator delete(vertices);
    ::operator delete(debug90);
}

// FUNCTION: 0x00818C90
bool Physics::PhysicsManager::IsDebugVisualizationEnabled()
{
    return debugVisualization;
}

// FUNCTION: 0x00818CA0
void Physics::PhysicsManager::SetDebugRenderOrigin(const __m128 *origin)
{
    *reinterpret_cast<__m128 *>(&debugRenderOrigin) = *origin;
}

// FUNCTION: 0x00818CC0
bool Physics::PhysicsManager::Shutdown()
{
    initialized = false;
    if (sdk != 0)
    {
        sdk->release();
        NxCloseCooking();
    }
    shutDown = true;
    return shutDown;
}

// FUNCTION: 0x00818CF0
Physics::PhysicsWorld *Physics::PhysicsManager::CreateWorld()
{
    return new PhysicsWorld(sdk);
}

// FUNCTION: 0x00818D60
NxTriangleMesh *Physics::PhysicsManager::CreateTriangleMesh(void *stream)
{
    return sdk->createTriangleMesh(static_cast<MemoryStream *>(stream)->MakeReadStream());
}

// FUNCTION: 0x00818DC0
NxConvexMesh *Physics::PhysicsManager::CreateConvexMesh(void *stream)
{
    return sdk->createConvexMesh(static_cast<MemoryStream *>(stream)->MakeReadStream());
}

// FUNCTION: 0x00818E20
NxClothMesh *Physics::PhysicsManager::CreateClothMesh(void *streamHolder)
{
    NxStream *s = static_cast<MemoryStream *>(streamHolder)->buffer.p;
    return sdk->createClothMesh(*s);
}

// FUNCTION: 0x00818E40
void Physics::PhysicsManager::EnableDebugVisualization(float value)
{
    Lock(true);
    sdk->setParameter(NX_VISUALIZATION_SCALE, 1.0f);
    sdk->setParameter((NxParameter)0x27, 1.0f);
    Unlock();
    debugScale = value;
    debugVisualization = true;
}

// FUNCTION: 0x00818E90
void Physics::PhysicsManager::DisableDebugVisualization()
{
    Lock(true);
    sdk->setParameter(NX_VISUALIZATION_SCALE, 0.0f);
    sdk->setParameter((NxParameter)0x27, 0.0f);
    Unlock();
    debugVisualization = false;
    ::operator delete(debug8C);
    ::operator delete(debug90);
    debug8C = 0;
    debug90 = 0;
    debug88 = 0;
}

// FUNCTION: 0x00818F10
unsigned int Physics::PhysicsManager::GetNbScenes()
{
    return sdk->getNbScenes();
}

// FUNCTION: 0x00818F20
void Physics::PhysicsManager::GetDebugRenderable(int index, unsigned int *count, Vector3f **vertices,
                                                 unsigned int **colors)
{
    const NxDebugRenderable *data = sdk->getScene(index)->getDebugRenderable();
    if (data == 0)
    {
        *count = 0;
        return;
    }
    *count = data->getNbLines();
    if (debug88 < *count)
    {
        delete[] debug8C;
        delete[] debug90;
        debug8C = new Vector3f[*count * 2];
        debug90 = new unsigned int[*count];
        debug88 = *count;
    }
    *vertices = debug8C;
    *colors = debug90;
    unsigned int selected = 0;
    const NxDebugLine *lines = data->getLines();
    for (unsigned int i = 0; i < *count; ++i)
    {
        const NxDebugLine &line = lines[i];
        if (debugScale == -1.0f ||
            (fabs(line.p0.x - debugRenderOrigin.x) < debugScale && fabs(line.p0.y - debugRenderOrigin.y) < debugScale))
        {
            debug8C[selected * 2].x = line.p0.x;
            debug8C[selected * 2].y = line.p0.y;
            debug8C[selected * 2].z = line.p0.z;
            Vector3f *outputX = debug8C;
            outputX[selected * 2 + 1].x = line.p1.x;
            Vector3f *outputY = debug8C;
            outputY[selected * 2 + 1].y = line.p1.y;
            Vector3f *outputZ = debug8C;
            outputZ[selected * 2 + 1].z = line.p1.z;
            debug90[selected++] = line.color;
        }
    }
    *count = selected;
    if (selected > 400000)
    {
        Console::Console::Get();
        Console::Print(L"Excessive amounts of physics trying to be rendered - game "
                       L"may become very slow.",
                       5, 10.0f);
        Console::Console::Get();
        Console::Print(L"The external physics visualization tool may be required.", 6, 10.0f);
        if (*count > 500000)
        {
            Console::Console::Get();
            Console::Print(L"Some physics geometry is skipped.", 7, 10.0f);
            *count = 500000;
        }
    }
}

// FUNCTION: 0x00819250
int Physics::PhysicsManager::GetSceneIndex(PhysicsScene *scene)
{
    unsigned int i = 0;
    unsigned int n = sdk->getNbScenes();
    if (n > 0)
    {
        do
        {
            NxScene *id = scene->nxScene;
            if (id == sdk->getScene(i))
            {
                return i;
            }
            ++i;
            n = sdk->getNbScenes();
        } while (i < n);
    }
    return -1;
}

// From src/Physics/0x008192B0_Physics_PhysicsAllocator_mallocDEBUG.cpp
// FUNCTION: 0x008192B0
void *Physics::PhysicsAllocator::mallocDEBUG(size_t size, const char *file, int line)
{
    return ::operator new(size);
}

// From src/Physics/0x008192C0_Physics_PhysicsAllocator_realloc.cpp
// FUNCTION: 0x008192C0
void *Physics::PhysicsAllocator::realloc(void *memory, unsigned int size)
{
    return ECMemory::ReallocateOrAllocate(memory, size);
}

// Taking the address emits the out-of-line copy of the inline singleton getter.
// FUNCTION: 0x008192E0 Physics::PhysicsAllocator::Get
Physics::PhysicsAllocator *(*GetPhysicsAllocator)() = &Physics::PhysicsAllocator::Get;

// FUNCTION: 0x00819310
Physics::PhysicsManager::PhysicsManager()
    : mutex(true, 7), foundationSdk(0), sdk(0), shutDown(false), initialized(false), debugVisualization(false),
      debugScale(-1.0f), debug88(0), debug8C(0), debug90(0)
{
    timer = new EC::ITimer();
    timer->Update(0.0f);
}

// FUNCTION: 0x00819420
bool Physics::PhysicsManager::Initialize(bool buildSphere, bool lockAfter)
{
    if (initialized == true)
        return true;
    NxSDKCreateError result;
    NxPhysicsSDKDesc desc;
    desc.flags = 1;
    sdk = NxCreatePhysicsSDK(NX_PHYSICS_SDK_VERSION, PhysicsAllocator::Get(), &errorStream, desc, &result);
    if (sdk != 0)
    {
        sdk->setParameter((NxParameter)1, 0.05f);
        sdk->setParameter((NxParameter)0x27, 1.0f);
        sdk->setParameter((NxParameter)0x43, 1.0f);
        foundationSdk = NxGetFoundationSDK();
        if (buildSphere)
            ConnectRemoteDebugger();
        if (foundationSdk != 0)
        {
            if (NxInitCooking(PhysicsAllocator::Get(), &outputStream) == true)
            {
                if (lockAfter)
                    GetGeodesicSphere();
                initialized = true;
                return true;
            }
        }
    }
    return false;
}

// FUNCTION: 0x00819550
Physics::PhysicsManager *Physics::PhysicsManager::Get()
{
    static Physics::PhysicsManager s_instance;
    return &s_instance;
}

// FUNCTION: 0x008195C0
bool Physics::PhysicsManager::CookTriangleMesh(void *src, void *owner)
{
    MeshShapePrototype *proto = static_cast<MeshShapePrototype *>(src);
    NxTriangleMeshDesc d;
    d.numVertices = proto->vertexCount;
    d.numTriangles = proto->triangleCount;
    d.pointStrideBytes = proto->vertexStrideBytes;
    d.triangleStrideBytes = proto->indexSizeBytes * 3;
    d.points = proto->vertices;
    d.triangles = proto->triangleIndices;
    d.flags = proto->meshFlags;
    int platform = proto->heightFieldVerticalAxis;
    d.heightFieldVerticalAxis = (NxHeightFieldAxis)Physics::ToNxPlatform(&platform);
    d.heightFieldVerticalExtent = proto->heightFieldVerticalExtent;
    NxStream *stream = static_cast<MemoryStream *>(owner)->buffer.p;
    if (NxCookTriangleMesh(d, *stream))
        return true;
    return false;
}

// FUNCTION: 0x00819680
bool Physics::PhysicsManager::CookConvexMesh(void *src, void *owner)
{
    ConvexShapePrototype *proto = static_cast<ConvexShapePrototype *>(src);
    NxConvexMeshDesc d;
    d.numVertices = proto->field_0xE0;
    d.numTriangles = proto->field_0xE4;
    d.pointStrideBytes = proto->field_0xE8;
    d.triangleStrideBytes = proto->field_0xEC * 3;
    d.points = proto->field_0xF4;
    d.triangles = proto->field_0xF8;
    d.flags = proto->field_0xF0;
    NxStream *stream = static_cast<MemoryStream *>(owner)->buffer.p;
    if (NxCookConvexMesh(d, *stream))
        return true;
    return false;
}

// FUNCTION: 0x008196F0
bool Physics::PhysicsManager::CookClothMesh(void *src, void *owner)
{
    int *s = static_cast<int *>(src);
    NxClothMeshDesc d;
    d.numVertices = s[1];
    d.numTriangles = s[2];
    d.pointStrideBytes = s[3];
    d.triangleStrideBytes = s[4] * 3;
    d.points = reinterpret_cast<const void *>(s[5]);
    d.triangles = reinterpret_cast<const void *>(s[6]);
    d.flags = s[7];
    d.vertexMassStrideBytes = s[8];
    d.vertexFlagStrideBytes = s[9];
    d.vertexMasses = reinterpret_cast<const void *>(s[10]);
    d.vertexFlags = reinterpret_cast<const void *>(s[11]);
    d.weldingDistance = *reinterpret_cast<float *>(&s[13]);
    NxStream *stream = static_cast<MemoryStream *>(owner)->buffer.p;
    if (NxCookClothMesh(d, *stream))
        return true;
    return false;
}

// folded in the exe with 0x004431A0
EC::ITimer *Physics::PhysicsManager::GetTimer()
{
    return timer;
}
