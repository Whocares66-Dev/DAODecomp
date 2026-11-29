#include "SaveLoadProxy.h"
#include "SaveFileInfo.h"
#include "SaveGame.h"
#include "DefaultSet.h"
#include "ECBase/ECList.h"
#include "ECFileAccess/DirectoryEntry.h"
#include "ECFileAccess/FileAccess.h"
#include "Gff4/ImageView.h"
#include "Gff4/StructReader.h"

extern unsigned int DAT_00AF0444;
extern unsigned int DAT_00AF0458;

__forceinline ECFileAccess::DirectoryEntry::DirectoryEntry() : unk20(0), unk28(0), unk2C(false)
{
}

template <> ECFileAccess::DirectoryEntry &std::list<ECFileAccess::DirectoryEntry>::front();
template <> void std::list<ECFileAccess::DirectoryEntry>::clear();
template <>
inline __declspec(noinline) std::pair<std::list<ECFileAccess::DirectoryEntry>::iterator, bool>::pair()
    : first(), second()
{
}
template <>
inline __declspec(noinline) ECFileAccess::DirectoryEntry *ECBase::ECList<ECFileAccess::DirectoryEntry>::front(
    Cursor *cursor)
{
    cursor->first = begin();
    cursor->second = (cursor->first != end());
    return cursor->second ? &*cursor->first : &unkC;
}
template <>
inline __declspec(noinline) ECFileAccess::DirectoryEntry *ECBase::ECList<ECFileAccess::DirectoryEntry>::GetNext(
    Cursor *cursor)
{
    if (cursor->second)
    {
        ++cursor->first;
        cursor->second = (cursor->first != end());
    }
    return cursor->second ? &*cursor->first : &unkC;
}

namespace ECFileAccess
{
bool __cdecl FindFiles(const ECBase::ECString &path, const ECBase::ECString &pattern,
                       ECBase::ECList<DirectoryEntry> &files, bool sort);
}

static __forceinline SaveFileInfo *&AtIndex(ECBase::ECDynArray<SaveFileInfo *> &arr, unsigned int n)
{
    if (arr.RawFirst() != 0 && n < arr.size())
        return arr.ElementAt(n);
    return ECBase::ECDynArray<SaveFileInfo *>::s_default;
}

// FUNCTION: 0x006CE7A0
template <> void DefaultSet<int>::Insert(const int *value)
{
    set.insert(*value);
}

// FUNCTION: 0x006CD760
template <> bool DefaultSet<int>::Contains(const int *key)
{
    return set.find(*key) != set.end();
}

// FUNCTION: 0x006D0A50
void SaveLoadProxy::GatherSaves(int kind, int *outSlot)
{
    int maxSlot;
    switch (kind)
    {
    case 0:
        maxSlot = 501;
        break;
    case 1:
        maxSlot = 5;
        break;
    case 2:
    case 3:
        maxSlot = 2;
        break;
    default:
        return;
    }

    ECBase::ECString prefix = SaveGame::SlotPrefix(kind);
    unsigned int prefixLen = prefix.length();
    DefaultSet<int> usedSlots(0);
    int first = 0;
    usedSlots.Insert(&first);

    ECBase::ECString folder = SaveGame::CharacterSavesFolder(currentHeroDir.GetValueAddress()) + L"\\";
    ECBase::ECString subFolder;
    ECBase::ECList<ECFileAccess::DirectoryEntry> dirs((ECFileAccess::DirectoryEntry()));
    ECBase::ECList<ECFileAccess::DirectoryEntry> files((ECFileAccess::DirectoryEntry()));
    ECFileAccess::FindFiles(folder, prefix + L"*", dirs, true);

    ECBase::ECList<ECFileAccess::DirectoryEntry>::Cursor it;
    dirs.front(&it);
    while (it.second)
    {
        ECFileAccess::DirectoryEntry &dirEntry = it.second ? *it.first : dirs.unkC;
        if (dirEntry.unk2C)
        {
            files.clear();
            ECBase::ECString::Format(&subFolder, L"%ls%ls", folder.c_str(), dirEntry.name.c_str());
            ECFileAccess::FindFiles(subFolder, L"*.das", files, true);
            ECFileAccess::DirectoryEntry &fileEntry = files.front();
            if (!fileEntry.unk2C && fileEntry.unk28 > 0)
            {
                ECBase::ECString slotStr = dirEntry.name.CheckedSubstring(prefixLen, (unsigned)-1);
                int slotNum = slotStr.WideToLongSigned();
                usedSlots.Insert(&slotNum);

                unsigned int metaSize = 0;
                void *metaData = 0;
                ECFileAccess::FileAccess metaFile(subFolder + L"\\" + fileEntry.name + L".met", DAT_00AF0444,
                                                  DAT_00AF0458, 2);
                if (metaFile.handle != INVALID_HANDLE_VALUE)
                {
                    metaSize = metaFile.Size();
                    metaData = ::operator new(metaSize);
                    if (metaFile.Read(metaData, 1, metaSize) != metaSize)
                    {
                        ::operator delete(metaData);
                        metaData = 0;
                        metaSize = 0;
                    }
                }
                Gff4::ImageView view(metaData, metaSize);
                Gff4::StructReader reader(0, 0, 0);
                if (view.IsValid())
                {
                    reader = view.GetRootStructReader();
                }
                ECBase::ECString screenshot = ScreenshotPath(currentHeroDir.GetValueAddress(), slotNum, kind, true);
                AddSaveFileInfo(slotNum, kind, fileEntry.name, fileEntry.unk20, reader, screenshot);
                ::operator delete(metaData);
            }
        }
        dirs.GetNext(&it);
    }

    bool foundSlot = false;
    for (int i = 1; i < maxSlot; ++i)
    {
        if (!usedSlots.Contains(&i))
        {
            *outSlot = i;
            foundSlot = true;
            break;
        }
    }

    if ((kind == 1 || kind == 2 || kind == 3) && !foundSlot)
    {
        ECBase::ECDynArray<SaveFileInfo *> &saves = *saveFileList.GetValueAddress();
        unsigned int count = saves.InlineSize();
        if (count != 0)
        {
            int idx = (int)count - 1;
            while (AtIndex(saves, idx)->saveType.Get() != kind || AtIndex(saves, idx)->slot.Get() <= 0)
            {
                --idx;
            }
            *outSlot = AtIndex(saves, idx)->slot.Get();
        }
    }
}
