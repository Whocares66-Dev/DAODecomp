// FxArray<T> members still kept apart from their objects:
// - ConstructAtFxBone 0x00A14BB0 (FxBone's object): defined in FxBone.cpp, VC8 inlines FxBone::FxBone() into it
//   (the exe calls 0x00A148D0 there, while FUN_00A149D0 in the same object inlines it), wherever the definition
//   sits and also as a function template instance.
// - the hash-bucket appends folded with FxArray<FxUnknown_00A09060::Entry>::PushBack (0x00A15D40): defined in
//   FxCompiledFaceGraph.cpp / FxFaceGraph.cpp they change the hashes' Insert (0x00A16010 keeps esi = 0 across the
//   append), which then no longer fold.
#include "PCH/FaceFXPCH.h"
#include "OC3Ent/Face/FxArchive.h"
#include "OC3Ent/Face/FxBone.h"
#include "OC3Ent/Face/FxCompiledFaceGraph.h"
#include "OC3Ent/Face/FxFaceGraph.h"
#include "OC3Ent/Face/FxUnknown_00A09060.h"
#include <new>
#include <intrin.h>

namespace OC3Ent
{
namespace Face
{

// FUNCTION: 0x00A14BB0
void ConstructAtFxBone(FxBone *bone)
{
    new (bone) FxBone;
}

// Folded with FxArray<FxUnknown_00A09060::Entry>::PushBack at 0x00A15D40.
void FxCompiledHashBucket::PushBack(const FxCompiledHashEntry &entry)
{
    PushBackHashEntry(*reinterpret_cast<FxArray<FxUnknown_00A09060::Entry> *>(this),
                      *reinterpret_cast<const FxUnknown_00A09060::Entry *>(&entry));
}

// Folded with FxArray<FxUnknown_00A09060::Entry>::PushBack at 0x00A15D40.
template <> __declspec(noalias) void FxArray<FxFaceGraphNodeHashEntry>::PushBack(const FxFaceGraphNodeHashEntry &entry)
{
    PushBackHashEntry(*reinterpret_cast<FxArray<FxUnknown_00A09060::Entry> *>(this),
                      *reinterpret_cast<const FxUnknown_00A09060::Entry *>(&entry));
}

} // namespace Face
} // namespace OC3Ent
