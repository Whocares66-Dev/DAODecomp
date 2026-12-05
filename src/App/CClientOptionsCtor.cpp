#include "PCH/AppPCH.h"
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <shlobj.h>
#ifdef CreateDirectory
#undef CreateDirectory
#endif
#include "CClientOptions.h"

#include "ECLog.h"
#include "EngineServices.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"

namespace ECBase
{
template <>
__forceinline void ECDynArrayResizeDefault(
    std::vector<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup> > &v, unsigned int n)
{
    v.resize(n);
}
} // namespace ECBase

namespace ECFileAccess
{
bool __cdecl CreateDirectory(const ECBase::ECString &path, bool recursive);
}

template __declspec(noinline) void std::vector<SmartData::SmartObject *>::resize(size_type n);
template __declspec(noinline) void std::vector<ECBase::ECDynArray<ECBase::ECString> >::resize(size_type n);

template <class T, class V>
static __forceinline void RegisterOption(CClientOptions *options, unsigned int group, SmartData::Attribute<T> &option,
                                         V value, const char *name)
{
    *option.GetValueAddress() = value;
    options->tabs[group]->AddNamedMember(name, &option);
    options->v874[group].push_back(name);
}

static __forceinline void RegisterStringOption(CClientOptions *options, unsigned int group,
                                               SmartData::Attribute<ECBase::ECString> &option, const wchar_t *value,
                                               const char *name)
{
    option.GetValueAddress()->Assign(value);
    options->tabs[group]->AddNamedMember(name, &option);
    options->v874[group].push_back(name);
}

static __forceinline const wchar_t &PathCharacter(const ECBase::ECString &path, unsigned index)
{
    return index <= path.size() ? path[index] : path[path.size()];
}

static __forceinline void RegisterGroupTab(CClientOptions &options, int group)
{
    options.tabs[group] = new SmartData::SmartObject();
    options.AddNamedMember(CClientOptions::s_groupNames[group], options.tabs[group]);
}

template <>
inline __declspec(noinline) SmartData::Attribute<int>::Attribute(const int &value) throw() : InternalStorage<int>(value)
{
}

template <>
inline __declspec(noinline) SmartData::Attribute<bool>::Attribute(const bool &value) throw()
    : InternalStorage<bool>(value)
{
}

template <> inline __declspec(noinline) bool *SmartData::Attribute<bool>::GetValueAddress()
{
    return &value;
}

template <> inline __declspec(noinline) int *SmartData::Attribute<int>::GetValueAddress()
{
    return &value;
}

template <>
inline __declspec(noinline) SmartData::Attribute<float>::Attribute(const float &value) throw()
    : InternalStorage<float>(value)
{
}

// FUNCTION: 0x005E7D80 std::vector<ECBase::ECDynArray<ECBase::ECString>>::resize
