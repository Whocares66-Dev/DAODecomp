#include "GraphicsStructures/SpeedTreeLibrary.h"
#include <sstream>
#include <string.h>

template<> void std::vector<Math::Float4>::resize(unsigned int n);
template<> void std::vector<float>::resize(unsigned int n);

typedef std::basic_stringstream<char, std::char_traits<char>, std::allocator<char> > SS;

// FUNCTION: 0x005369C0
void GraphicsStructures::SpeedTreeLibrary::LoadWinds(void* windSettings)
{
    SS ss(std::ios::in | std::ios::out);
    std::operator<<(std::operator<<(std::operator<<(std::operator<<(std::operator<<(std::operator<<(
        std::operator<<(std::operator<<(std::operator<<(std::operator<<(std::operator<<(std::operator<<(
        ss, "NumWindMatricesAndLeafAngles 6 8 \n"),
        "WindResponseAndLimit 0.4 0.01\n"),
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
    float* w = (float*)windSettings;
    ECBase::ECDynArray<float>* rock = rockAngles;
    CSpeedWind* wind = winds;
    int i = 5;
    do {
        wind->Load(ss.str().c_str(), len);
        ((ECBase::ECDynArray<Math::Float4>*)(rock - 5))->resize(0x1c);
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
