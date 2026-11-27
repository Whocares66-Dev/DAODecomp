#include "ECBase/ECDynArray.h"
#include "ScriptVariableTable.h"
struct CreatureTreeEntry;
struct PooledVfx;

template <>
std::vector<ScriptVariable>::vector(const std::vector<ScriptVariable> &);
template <>
__forceinline ECBase::ECDynArray<ScriptVariable>::ECDynArray(
    const ECBase::ECDynArray<ScriptVariable> &other)
    : std::vector<ScriptVariable>(other) {}

template <>
std::vector<CreatureTreeEntry>::vector(const std::vector<CreatureTreeEntry> &);
template <>
__forceinline ECBase::ECDynArray<CreatureTreeEntry>::ECDynArray(
    const ECBase::ECDynArray<CreatureTreeEntry> &other)
    : std::vector<CreatureTreeEntry>(other) {}

template <> std::vector<PooledVfx>::vector(const std::vector<PooledVfx> &);
template <>
__forceinline ECBase::ECDynArray<PooledVfx>::ECDynArray(
    const ECBase::ECDynArray<PooledVfx> &other)
    : std::vector<PooledVfx>(other) {}

#include "CCArea.h"

template <>
std::vector<CCArea::StageEntry>::vector(
    const std::vector<CCArea::StageEntry> &);
template <>
__forceinline ECBase::ECDynArray<CCArea::StageEntry>::ECDynArray(
    const ECBase::ECDynArray<CCArea::StageEntry> &other)
    : std::vector<CCArea::StageEntry>(other) {}

// FUNCTION: 0x0068C1E0 CCArea::CCArea
CCArea *CopyArea(const CCArea &source) { return new CCArea(source); }
