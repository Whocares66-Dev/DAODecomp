#pragma once
// Animation::RandomWaveController<T>: drives *target between random values (a
// light's flicker); 0x30 bytes for float. vftable 0x00B267C8: the scalar
// deleting destructor (0x008155D0) and Update (0x008156E0). Constructor
// 0x008155F0. The members are declared here and defined with the instantiation,
// in the file of the function that matches.
#include "Animation/ProceduralController.h"
namespace Animation
{
extern unsigned int g_randomWaveSeed;

template <class T> class RandomWaveController : public ProceduralController
{
  public:
    RandomWaveController(T *target, T *base, T variation, T period,
                         T periodDelta); // 0x008155F0
    virtual ~RandomWaveController()
    {
    }
    virtual void Update(double delta); // 0x008156E0

    T *target;     // +0x4
    T base;        // +0x8
    T variation;   // +0xC
    T period;      // +0x10
    T periodDelta; // +0x14
    T fromValue;   // +0x18
    T toValue;     // +0x1C
    double length; // +0x20
    double time;   // +0x28
};

} // namespace Animation
typedef char RandomWaveController_float_size[sizeof(Animation::RandomWaveController<float>) == 0x30 ? 1 : -1];
