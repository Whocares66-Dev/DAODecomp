#include "GraphicsStructures/SpeedTreeLibrary.h"
#include "CSpeedTreeRT.h"
#include <sstream>
#include <string.h>
#include "GraphicsStructures/SpeedTreeModel.h"
#include "ECBase/ECString.h"
#include <vector>

extern ECBase::ECString g_emptyString;

typedef std::basic_stringstream<char, std::char_traits<char>, std::allocator<char> > SS;
template <> SS::basic_stringstream(std::ios_base::openmode mode);
template <> SS::~basic_stringstream();
template <> std::ostream &std::operator<< <std::char_traits<char> >(std::ostream &stream, const char *text);

template <> ECBase::ECDynArray<Math::Float4>::ECDynArray(unsigned int count);

template <> ECBase::ECDynArray<float>::ECDynArray(unsigned int count);

template <> ECBase::ECDynArray<GraphicsStructures::SpeedTreeModel *>::ECDynArray(unsigned int count);
template <> void ECBase::ECDynArray<GraphicsStructures::SpeedTreeModel *>::Clear(bool release);
template <>
void std::vector<GraphicsStructures::SpeedTreeModel *>::push_back(GraphicsStructures::SpeedTreeModel *const &value);

template <> void std::vector<Math::Float4>::resize(unsigned int n);

template <> void std::vector<float>::resize(unsigned int n);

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
      field204(0)
{
    flags = 1;
    CSpeedTreeRT::SetTextureFlip(true);
    windPhases.resize(5);
    field204.resize(0x78);
    field218 = 0;
    for (unsigned int i = 0; i < 5; ++i)
    {
        unk160[i] = 0.0f;
        ((Math::VectorUA4f *)&unk174[i])
            ->Math::VectorUA4f::VectorUA4f((const void *)&Math::VectorUA4f(0.0f, 0.0f, 0.0f, 0.0f));
        leafAngles[i].resize(0x14);
        windMatrices[i].resize(0x1c);
        windPhases[i] = (float)((float)i * (double)0.2f);
        for (unsigned int j = 0; j < 7; ++j)
        {
            ((Math::VectorUA4f *)&windMatrices[i][j * 4 + 0])
                ->Math::VectorUA4f::VectorUA4f((const void *)&Math::VectorUA4f(1.0f, 0.0f, 0.0f, 0.0f));
            ((Math::VectorUA4f *)&windMatrices[i][j * 4 + 1])
                ->Math::VectorUA4f::VectorUA4f((const void *)&Math::VectorUA4f(0.0f, 1.0f, 0.0f, 0.0f));
            ((Math::VectorUA4f *)&windMatrices[i][j * 4 + 2])
                ->Math::VectorUA4f::VectorUA4f((const void *)&Math::VectorUA4f(0.0f, 0.0f, 1.0f, 0.0f));
            ((Math::VectorUA4f *)&windMatrices[i][j * 4 + 3])
                ->Math::VectorUA4f::VectorUA4f((const void *)&Math::VectorUA4f(0.0f, 0.0f, 0.0f, 1.0f));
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
    float *w = (float *)windSettings;
    ECBase::ECDynArray<float> *rock = rockAngles;
    CSpeedWind *wind = winds;
    int i = 5;
    do
    {
        wind->Load(ss.str().c_str(), len);
        ((ECBase::ECDynArray<Math::Float4> *)(rock - 5))->resize(0x1c);
        rock->resize(0x14);
        (rock + 5)->resize(0x14);
        wind->SetWindStrengthAndDirection(w[4], w[0], w[1], w[2]);
        float f1 = (w[7] > w[8]) ? w[7] : w[8];
        float f2 = (w[5] > w[6]) ? w[5] : w[6];
        wind->SetGusting(w[5], f2, w[9], w[7], f1);
        ++rock;
        ++wind;
        i = i - 1;
    } while (i != 0);
    {
        extraWind.Load(ss.str().c_str(), len);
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
