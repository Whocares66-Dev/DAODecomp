#include "GraphicsStructures/SpeedTreeLibrary.h"
#include "CSpeedTreeRT.h"
#include <sstream>
#include <string.h>
#include "GraphicsStructures/SpeedTreeModel.h"
#include "ECBase/ECString.h"
#include <vector>
#include <math.h>
#include "Math/Matrix4x4f.h"
#include "Math/Vector3.h"
#include "GraphicsStructures/Mesh.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Graphics/GraphicsDriver.h"
#include "D3DDriver/D3DVertexStreamDriver.h"
#include "Renderer/VertexStreamList.h"

extern ECBase::ECString g_emptyString;

typedef std::basic_stringstream<char, std::char_traits<char>, std::allocator<char> > SS;
template <> SS::basic_stringstream(std::ios_base::openmode mode);
template <> SS::~basic_stringstream();
template <> std::ostream &std::operator<< <std::char_traits<char> >(std::ostream &stream, const char *text);

template <> ECBase::ECDynArray<Math::Float4>::ECDynArray(unsigned int count);
template <> ECBase::ECDynArray<Math::VectorUA4f>::ECDynArray(unsigned int count);

template <> ECBase::ECDynArray<float>::ECDynArray(unsigned int count);

template <> ECBase::ECDynArray<GraphicsStructures::SpeedTreeModel *>::ECDynArray(unsigned int count);
template <> void ECBase::ECDynArray<GraphicsStructures::SpeedTreeModel *>::Clear(bool release);
template <>
void std::vector<GraphicsStructures::SpeedTreeModel *>::push_back(GraphicsStructures::SpeedTreeModel *const &value);

template <> void std::vector<Math::Float4>::resize(unsigned int n);
template <> void std::vector<Math::VectorUA4f>::resize(unsigned int n);

template <> void std::vector<float>::resize(unsigned int n);

template <> void std::vector<GraphicsStructures::SpeedTreeModel *>::_Tidy() throw();
template <> __forceinline ECBase::ECDynArray<GraphicsStructures::SpeedTreeModel *>::~ECDynArray()
{
}

template <> ECBase::ECDynArray<Renderer::VertexStreamEntry>::ECDynArray(unsigned int);
template <> void std::vector<Renderer::VertexStreamEntry>::push_back(const Renderer::VertexStreamEntry &);
template <> void std::vector<Renderer::VertexStreamEntry>::_Tidy() throw();
template <> __forceinline ECBase::ECDynArray<Renderer::VertexStreamEntry>::~ECDynArray()
{
}

template <class T> static __forceinline T *VectorData(std::vector<T> &values)
{
    if (!values.empty())
        return &*values.begin();
    return 0;
}

// FUNCTION: 0x0052BF90
bool GraphicsStructures::SpeedTreeLibrary::IsAcceptingTrees() const
{
    return acceptingTrees;
}

// FUNCTION: 0x0052ED90
void GraphicsStructures::SpeedTreeLibrary::UpdateWinds(float dt)
{
    static bool s_windsEnabled = true;
    if (!s_windsEnabled)
        return;
    field1C += dt;
    for (unsigned i = 0; i < 5; i++)
    {
        CSpeedWind *wind = &winds[i];
        Vector3 camera, direction;
        CSpeedTreeRT::GetCamera(&camera.x, &direction.x);
        float *windOffset = &windPhases[i];
        wind->Advance(*windOffset + field1C, true, false, direction.x, direction.y, direction.z);
        int n = wind->GetNumWindMatrices();
        for (int j = 0; j < n; j++)
        {
            Math::Matrix4x4f m;
            m = wind->GetWindMatrix(j);
            windMatrices[i][j * 4].Math::VectorUA4f::VectorUA4f(static_cast<const void *>(&Math::VectorUA4f(&m.row0)));
            windMatrices[i][j * 4 + 1].Math::VectorUA4f::VectorUA4f(
                static_cast<const void *>(&Math::VectorUA4f(&m.row1)));
            windMatrices[i][j * 4 + 2].Math::VectorUA4f::VectorUA4f(
                static_cast<const void *>(&Math::VectorUA4f(&m.row2)));
            const void *row3 = &m.row3;
            windMatrices[i][j * 4 + 3].Math::VectorUA4f::VectorUA4f((const void *)&Math::VectorUA4f(row3));
        }
        for (unsigned j = n; j < 7; j++)
        {
            windMatrices[i][j * 4].Math::VectorUA4f::VectorUA4f((const void *)&Math::VectorUA4f(1, 0, 0, 0));
            windMatrices[i][j * 4 + 1].Math::VectorUA4f::VectorUA4f((const void *)&Math::VectorUA4f(0, 1, 0, 0));
            windMatrices[i][j * 4 + 2].Math::VectorUA4f::VectorUA4f((const void *)&Math::VectorUA4f(0, 0, 1, 0));
            windMatrices[i][j * 4 + 3].Math::VectorUA4f::VectorUA4f((const void *)&Math::VectorUA4f(0, 0, 0, 1));
        }
        wind->GetNumLeafAngleMatrices();
        wind->GetRockAngles(&rockAngles[i][0]);
        wind->GetRustleAngles(&rustleAngles[i][0]);
        int count = wind->GetNumLeafAngleMatrices();
        for (int j = count; j < 20; j++)
        {
            rustleAngles[i][j] = 0.0;
            rockAngles[i][j] = 0.0;
        }
        windSwayTime[i] += (float)pow(wind->GetFinalStrength(), 1.0f) * 40.0 * dt;
        float t = windSwayTime[i];
        reinterpret_cast<Math::VectorUA4f &>(windSway[i])
            .Math::VectorUA4f::VectorUA4f((const void *)&Math::VectorUA4f(
                cos((float)(t * 0.05000000074505806)) * (sin((float)(t * 0.07500000298023224)) * 0.001500000013038516),
                cos((float)(t * 0.10000000149011612)) * 0.001500000013038516, 0, 0));
        count = wind->GetNumLeafAngleMatrices();
        float *out = &leafAngles[i][0].x;
        for (int j = 0; j < count; j++)
        {
            *out++ = rockAngles[i][j] * 0.017453279346227646;
            *out = rustleAngles[i][j] * 0.017453279346227646;
            out += 3;
        }
        memset(out, 0, 0x50 - count);
    }
}

// FUNCTION: 0x00532E60
GraphicsStructures::SpeedTreeModel *GraphicsStructures::SpeedTreeLibrary::FindModelByName(const ECBase::ECString &name)
{
    unsigned count = models.size();
    SpeedTreeModel **base = VectorData(models);
    for (unsigned i = 0; i < count; ++i)
    {
        ECBase::ECString *modelName = &base[i]->name;
        if (modelName->EqualsNoCase(const_cast<ECBase::ECString *>(&name)))
            return base[i];
    }
    return 0;
}

// FUNCTION: 0x005352A0
GraphicsStructures::SpeedTreeLibrary::~SpeedTreeLibrary()
{
    unsigned count = models.size();
    for (unsigned i = 0; i < count; ++i)
    {
        SpeedTreeModel *model = models[i];
        if (model)
            ::delete model;
    }
    models.Clear(false);
}

// FUNCTION: 0x005365C0
GraphicsStructures::SpeedTreeLibrary::SpeedTreeLibrary()
    : field1C(0.0f), windPhases(0), branchMesh(0), frondMesh(0), leafCardMesh(0), leafMeshMesh(0), models(0),
      billboardTexCoords(0)
{
    flags = 1;
    CSpeedTreeRT::SetTextureFlip(true);
    windPhases.resize(5);
    billboardTexCoords.resize(0x78);
    billboardTexCoordCount = 0;
    for (unsigned int i = 0; i < 5; ++i)
    {
        windSwayTime[i] = 0.0f;
        reinterpret_cast<Math::VectorUA4f &>(windSway[i])
            .Math::VectorUA4f::VectorUA4f((const void *)&Math::VectorUA4f(0.0f, 0.0f, 0.0f, 0.0f));
        leafAngles[i].resize(0x14);
        windMatrices[i].resize(0x1c);
        windPhases[i] = (float)((float)i * (double)0.2f);
        for (unsigned int j = 0; j < 7; ++j)
        {
            windMatrices[i][j * 4 + 0].Math::VectorUA4f::VectorUA4f(
                (const void *)&Math::VectorUA4f(1.0f, 0.0f, 0.0f, 0.0f));
            windMatrices[i][j * 4 + 1].Math::VectorUA4f::VectorUA4f(
                (const void *)&Math::VectorUA4f(0.0f, 1.0f, 0.0f, 0.0f));
            windMatrices[i][j * 4 + 2].Math::VectorUA4f::VectorUA4f(
                (const void *)&Math::VectorUA4f(0.0f, 0.0f, 1.0f, 0.0f));
            windMatrices[i][j * 4 + 3].Math::VectorUA4f::VectorUA4f(
                (const void *)&Math::VectorUA4f(0.0f, 0.0f, 0.0f, 1.0f));
        }
    }
}

// FUNCTION: 0x005369C0
void GraphicsStructures::SpeedTreeLibrary::LoadWinds(void *windSettings)
{
    SS ss(std::ios::in | std::ios::out);
    std::operator<<(
        std::operator<<(
            std::operator<<(
                std::operator<<(
                    std::operator<<(
                        std::operator<<(
                            std::operator<<(
                                std::operator<<(
                                    std::operator<<(
                                        std::operator<<(std::operator<<(std::operator<<(ss, "NumWindMatricesAndLeafAn"
                                                                                            "gles 6 8 \n"),
                                                                        "WindResponseAndLimit 0.4 "
                                                                        "0.01\n"),
                                                        "MaxBendAngle 35\n"),
                                        "BranchExponent 2\n"),
                                    "LeafExponent 2\n"),
                                "GustStrengthMinMax 0.25 1\n"),
                            "GustDurationMinMax 2 5\n"),
                        "GustFrequency 0.00166667\n"),
                    "BranchOscillationX_LaLsHaHs 0.3 3 6 3\n"),
                "BranchOscillationY_LaLsHaHs 0.1 4 8 4\n"),
            "LeafRocking_LaLsHaHs 1 2 2 10\n"),
        "LeafRustling_LaLsHaHs 3 1 2 20\n");
    int len = (int)strlen(ss.str().c_str());
    const WindSettings &settings = *static_cast<const WindSettings *>(windSettings);
    int i = 0;
    do
    {
        CSpeedWind *wind = &winds[i];
        wind->Load(const_cast<char *>(ss.str().c_str()), len);
        windMatrices[i].resize(0x1c);
        rustleAngles[i].resize(0x14);
        rockAngles[i].resize(0x14);
        wind->SetWindStrengthAndDirection(settings.strength, settings.direction.x, settings.direction.y,
                                          settings.direction.z);
        float maxDuration =
            (settings.gustDurationMin > settings.gustDurationMax) ? settings.gustDurationMin : settings.gustDurationMax;
        float maxStrength =
            (settings.gustStrengthMin > settings.gustStrengthMax) ? settings.gustStrengthMin : settings.gustStrengthMax;
        wind->SetGusting(settings.gustStrengthMin, maxStrength, settings.gustFrequency, settings.gustDurationMin,
                         maxDuration);
        ++i;
    } while (i != 5);
    {
        extraWind.Load(const_cast<char *>(ss.str().c_str()), len);
    }
    extraWind.SetGusting(0.5f, 0.8f, 0.8f, 0.3f, 0.6f);
    extraWind.SetWindStrengthAndDirection(0.8f, 1.0f, 0.0f, 0.0f);
}

__forceinline bool GraphicsStructures::SpeedTreeLibrary::AddModel(SpeedTreeModel *model, SpeedTreeModel *handle,
                                                                  ECBase::ECString &sptName, float size,
                                                                  float sizeVariance)
{
    if (model->LoadTree(sptName, winds, size, sizeVariance))
    {
        models.push_back(handle);
        return true;
    }
    ::delete model;
    return false;
}

// FUNCTION: 0x00536D30
bool GraphicsStructures::SpeedTreeLibrary::AddTree(ECBase::ECString &sptName, float size, float sizeVariance)
{
    static unsigned int s_nextModelId;
    int len = sptName.size();
    if (len != 0)
    {
        if (!(sptName == g_emptyString))
        {
            if (FindModelByName(sptName) == 0 && (flags & 1))
            {
                SpeedTreeModel *model = new SpeedTreeModel(s_nextModelId, this);
                s_nextModelId++;
                return AddModel(model, model, sptName, size, sizeVariance);
            }
        }
    }
    return false;
}

// FUNCTION: 0x00531AC0
void GraphicsStructures::SpeedTreeLibrary::DeleteTransientData(ECBase::ECDynArray<SpeedTreeModel *> &trees)
{
    const unsigned int count = trees.InlineSize();
    for (unsigned int i = 0; i < count; ++i)
        (*trees.GetOrDefault(i))->DeleteTransientData();
}

// FUNCTION: 0x00531B20
GraphicsStructures::SpeedTreeModel *GraphicsStructures::SpeedTreeLibrary::GetModel(unsigned int index)
{
    if (index >= models.InlineSize())
        return 0;
    return *models.GetOrDefault(index);
}

// Defined before their callers in this unit: BuildSharedMesh and FinishLoading
// keep the model in ecx across the calls only when these bodies are seen.
namespace GraphicsStructures
{
// FUNCTION: 0x0052C400
unsigned int SpeedTreeModel::GetVertexStride(int kind)
{
    switch (kind)
    {
    case 4:
        return leafCardGeometry.vertexSize;
    case 1:
        return branchGeometry.vertexSize;
    case 2:
        return frondGeometry.vertexSize;
    case 8:
        return leafMeshGeometry.vertexSize;
    case 0x100:
        return billboardGeometry.vertexSize;
    }
    return 0;
}
} // namespace GraphicsStructures

namespace GraphicsStructures
{
// FUNCTION: 0x0052C460
unsigned int SpeedTreeModel::GetVertexCount(int kind)
{
    switch (kind)
    {
    case 1:
        return branchGeometry.vertexCount;
    case 2:
        return frondGeometry.vertexCount;
    case 4:
        return leafCardGeometry.vertexCount;
    case 8:
        return leafMeshGeometry.vertexCount;
    case 0x100:
        return billboardGeometry.vertexCount;
    }
    return 0;
}
} // namespace GraphicsStructures


// The literal converts to a temporary before the mesh is read, as the exe does.
static __forceinline void AssignMeshName(GraphicsStructures::Mesh *target, const ECBase::ECString &name)
{
    target->name = name;
}

// FUNCTION: 0x00537150
Multithreading::SynchSafePointer<GraphicsStructures::Mesh> GraphicsStructures::SpeedTreeLibrary::BuildSharedMesh(
    unsigned int kind, unsigned int vertexCount, unsigned int stride, ECBase::ECDynArray<SpeedTreeModel *> *trees)
{
    using namespace Multithreading;

    if (vertexCount == 0)
    {
        SynchSafePointer<Mesh> empty(0);
        return empty;
    }
    Graphics::GraphicsDriver *driver = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    SynchSafePointer<Mesh> mesh(new Mesh((int)driver));
    void *buffer = operator new(vertexCount * stride);
    unsigned int count = trees->size();
    SpeedTreeModel **begin = VectorData(*trees);
    unsigned int baseVertex = 0;
    for (unsigned int i = 0; i < count; ++i)
    {
        begin[i]->FillVertexBuffer((char *)buffer + baseVertex * stride, kind);
        baseVertex += begin[i]->GetVertexCount(kind);
    }
    mesh.Get()->indexFormat = 1;
    mesh.Get()->version = 1;
    mesh.Get()->driver = driver;
    AssignMeshName(mesh.Get(), L"SpeedTreeMesh");
    mesh.Get()->SetDeviceBuffer0(driver->CreateVertexStream(buffer, vertexCount * stride, 2, 1, 0, 0));
    Mesh *targetMesh = mesh.Get();
    // the cast keeps the temporary's lifetime to its full expression: its slot
    // is the early return's, as in the exe
    const Renderer::VertexStreamEntry &binding = static_cast<const Renderer::VertexStreamEntry &>(
        Renderer::VertexStreamEntry(targetMesh->deviceBuffer0, stride));
    ECBase::ECDynArray<Renderer::VertexStreamEntry> bindings(0);
    bindings.push_back(binding);
    baseVertex = 0;
    for (unsigned int i = 0; i < count; ++i)
    {
        begin[i]->BuildIndexBuffers(&bindings, baseVertex, kind);
        baseVertex += begin[i]->GetVertexCount(kind);
        begin[i]->ReleaseGeometry(kind);
    }
    operator delete(buffer);
    return mesh;
}

// FUNCTION: 0x00537400
bool GraphicsStructures::SpeedTreeLibrary::FinishLoading()
{
    if (flags & 1)
    {
        CSpeedTreeRT::EWindMethod wind[3];
        CSpeedTreeRT::ELightingMethod lighting[3];
        lighting[0] = (CSpeedTreeRT::ELightingMethod)0;
        lighting[2] = (CSpeedTreeRT::ELightingMethod)0;
        lighting[1] = (CSpeedTreeRT::ELightingMethod)0;
        wind[0] = (CSpeedTreeRT::EWindMethod)0;
        wind[2] = (CSpeedTreeRT::EWindMethod)0;
        wind[1] = (CSpeedTreeRT::EWindMethod)0;
        ECBase::ECDynArray<SpeedTreeModel *> ids(0);
        unsigned int total;
        SpeedTreeModel **it;
        unsigned int stride = 0;
        unsigned int c1 = 0, c2 = 0, c3 = 0, c4 = 0;
        unsigned int s1 = 0, s2 = 0, s3 = 0, s4 = 0;
        total = models.size();
        it = VectorData(models);
        for (unsigned int i = 0; i < total; ++i)
        {
            SpeedTreeModel *m = it[i];
            SpeedTreeModel *target = m;
            if (m)
            {
                if (m->Compute(lighting, wind))
                {
                    c1 += m->GetVertexCount(1);
                    c2 += m->GetVertexCount(2);
                    c3 += m->GetVertexCount(4);
                    c4 += m->GetVertexCount(8);
                    if (stride < m->GetVertexStride(1))
                        stride = m->GetVertexStride(1);
                    if (s1 < m->GetVertexStride(2))
                        s1 = m->GetVertexStride(2);
                    if (s2 < m->GetVertexStride(4))
                        s2 = m->GetVertexStride(4);
                    if (s3 < m->GetVertexStride(8))
                        s3 = m->GetVertexStride(8);
                    if (s4 < m->GetVertexStride(0x100))
                        s4 = m->GetVertexStride(0x100);
                    m->AppendBillboardTexCoords(this);
                    ids.push_back(target);
                }
                else
                {
                    m->SetEnabled(false);
                }
            }
        }
        branchMesh = BuildSharedMesh(1, c1, stride, &ids);
        frondMesh = BuildSharedMesh(2, c2, s1, &ids);
        leafCardMesh = BuildSharedMesh(4, c3, s2, &ids);
        leafMeshMesh = BuildSharedMesh(8, c4, s3, &ids);
        DeleteTransientData(ids);
        flags &= ~1u;
    }
    return true;
}
