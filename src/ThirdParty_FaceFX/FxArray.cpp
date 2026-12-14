// ConstructAtFxBone is kept apart from FxBone.cpp so VC8 calls the constructor at 0x00A148D0.
#include "OC3Ent/Face/FxBone.h"
#include <new>

namespace OC3Ent
{
namespace Face
{

// FUNCTION: 0x00A14BB0
void ConstructAtFxBone(FxBone *bone)
{
    new (bone) FxBone;
}

} // namespace Face
} // namespace OC3Ent
