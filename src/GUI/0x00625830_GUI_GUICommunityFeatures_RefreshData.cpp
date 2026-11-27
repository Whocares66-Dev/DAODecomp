#include "GUI/GUICommunityFeatures.h"
#include "GUI/GUIScreenshotInfo.h"
#include "ECBase/ECList.h"
#include "ECFileAccess/DirectoryEntry.h"
#include "ECFileAccess/Aliases.h"
#include "CClientOptions.h"

extern CClientOptions* g_ClientOptions;

namespace ECFileAccess {
bool __cdecl FindFiles(const ECBase::ECString& path, const ECBase::ECString& pattern, ECBase::ECList<DirectoryEntry>& files, bool sort);
}

template<> ECBase::ECList<ECFileAccess::DirectoryEntry>::ECList();
template<> ECBase::ECList<ECFileAccess::DirectoryEntry>::~ECList();

template<> inline __declspec(noinline) std::list<ECFileAccess::DirectoryEntry>::size_type
std::list<ECFileAccess::DirectoryEntry>::size() const
{
    return _Mysize;
}

template<> inline __declspec(noinline) std::pair<std::list<ECFileAccess::DirectoryEntry>::iterator, bool>::pair()
    : first(), second()
{
}

template<> inline __declspec(noinline) ECFileAccess::DirectoryEntry*
ECBase::ECList<ECFileAccess::DirectoryEntry>::front(Cursor* cursor)
{
    cursor->first = begin();
    cursor->second = (cursor->first != end());
    return cursor->second ? &*cursor->first : &unkC;
}

template<> inline __declspec(noinline) ECFileAccess::DirectoryEntry*
ECBase::ECList<ECFileAccess::DirectoryEntry>::GetNext(Cursor* cursor)
{
    if (cursor->second) {
        ++cursor->first;
        cursor->second = (cursor->first != end());
    }
    return cursor->second ? &*cursor->first : &unkC;
}

// FUNCTION: 0x00625830
void GUI::GUICommunityFeatures::RefreshData()
{
    ClearScreenshots();
    ECBase::ECList<ECFileAccess::DirectoryEntry> lists[3];
    for (unsigned int i = 0; i < 3; ++i) {
        const wchar_t* folder = ScreenshotFolderOf(i);
        ECFileAccess::FindFiles(
            ECFileAccess::Aliases::Get()->Find(static_cast<const ECBase::ECString&>(folder)),
            L"*.jpg",
            lists[i],
            true);
        attr118 += (int)lists[i].size();
    }
    ECBase::ECDynArray<GUIScreenshotInfo*>* arr = attr128.GetValueAddress();
    arr->ReserveIfAboveSize(attr118.Get());
    ECBase::ECList<ECFileAccess::DirectoryEntry>::Cursor it;
    for (unsigned int i = 0; i < 3; ++i) {
        ECBase::ECString dir = ECFileAccess::Aliases::Get()->Find(static_cast<const ECBase::ECString&>(ScreenshotFolderOf(i)));
        lists[i].front(&it);
        while (it.second) {
            ECFileAccess::DirectoryEntry& entry = it.second ? *it.first : lists[i].unkC;
            GUIScreenshotInfo* info = new GUIScreenshotInfo();
            if (info != 0) {
                info->a58.Set(dir + entry.name);
                info->attr1b8.Set(false);
                info->a1d8.Set(false);
                info->a1c8.Set(true);
                info->unk1E8 = (int)i;
                arr->push_back(info);
            }
            lists[i].GetNext(&it);
        }
    }
    ApplyFilter(g_ClientOptions->screenshotFilterOption.Get());
}
