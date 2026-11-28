#ifndef WIN32
#define WIN32
#endif
#pragma include_alias(                                                                                                 \
    "NXU_helper.h",                                                                                                    \
    "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/Tools/NxuStream2/NXU_helper.h")
#include "NXU_helper.h"

// Default virtual callback on NXU_userNotify: returns true to execute the scene
// instance.
namespace
{
struct NXU_userNotifyInstantiator : public NXU_userNotify
{
    NXU_userNotifyInstantiator()
    {
    }
};
} // namespace

// FUNCTION: 0x00821570 NXU_userNotify::NXU_preNotifySceneInstance
void Instantiate_NXU_userNotify()
{
    NXU_userNotifyInstantiator dummy;
    (void)dummy;
}
