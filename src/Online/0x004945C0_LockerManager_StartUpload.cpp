#include "LockerManager.h"
#include "DirectoryEntry.h"
#include "Multithreading/ScopedLock.h"
#include "CClientExoApp.h"
#include "IGUISystem.h"
#include "GUI/DragonAgeGUISystem.h"
#include "GUI/GUICommunityFeatures.h"
#include "PopupData.h"
#include "LocString.h"
#include "ECFileAccess/FileAccess.h"
#include "ECFileAccess/Aliases.h"
#include "DirtySDK/LockerApi.h"
#include <string.h>

extern unsigned int DAT_00AF0444;
extern unsigned int DAT_00AF0458;

static __forceinline void ReplaceAllStrings(ECBase::ECString& s, const ECBase::ECString& from, const ECBase::ECString& to)
{
    s.ReplaceAll((ECBase::ECString*)&from, (ECBase::ECString*)&to);
}

static __forceinline bool NotEqualString(ECBase::ECString& lhs, const ECBase::ECString& rhs)
{
    return lhs != (ECBase::ECString*)&rhs;
}

// FUNCTION: 0x004945C0
bool LockerManager::StartUpload()
{
    if ((unsigned int)++unk2930 < (unsigned int)unk292c) {
        return false;
    }
    unk2930 = 0;

    LockerUploadRequest req;
    {
        Multithreading::ScopedLock lock(&mutex2964, true);
        if (list2904.InlineSize() == 0) {
            unk0 = 0;
            return false;
        }
        req = *(LockerUploadRequest*)list2904.At(0);
    }

    if (unk0 != 0 || !flag29b4 || fileAccess28f8 != 0) {
        return false;
    }

    if (unk20 == 0) {
        if (req.unk66 == 0) {
            GUI::DragonAgeGUISystem* gui = (GUI::DragonAgeGUISystem*)g_clientExoApp->guiSystem;
            if (gui != 0) {
                ECBase::ECString msg(*LocString(0x5fe91).GetText());
                PopupData popup;
                popup.first.AssignText(msg);
                *(unsigned char*)&popup.pad138 = 0;
                popup.locs28[0].SetStringId(0x4f76b);
                popup.slots[0].Assign(L"GUI.DialogBoxClosed");
                gui->ShowPopup(&popup);
            }
        }
        {
            Multithreading::ScopedLock lock(&mutex2964, true);
            list2904.RemoveAt(0);
        }
        unk0 = 0;
        return false;
    }

    unk0 = 4;
    if (unk28fc != 0) {
        ::operator delete((void*)unk28fc);
        unk28fc = 0;
    }

    ECBase::ECString game(L"Dragonage: Origins");
    ECBase::ECString fileName(req.name8);
    ECBase::ECString dirPath(req.name24);
    ECBase::ECString category((long)req.unk60, (const wchar_t*)0);
    ECBase::ECString ext;
    int overwrite = req.unk64;
    unk28ec = 0;
    unk28f4 = 0;
    unk28e8 = 0;

    DirectoryEntry entry;
    strncpy(entry.unk100, game.ToNarrow().c_str(), 0x40);
    ReplaceAllStrings(fileName, L"/", L"\\");

    if (dirPath.size() == 0) {
        if (fileName.size() != 0) {
            int pos = (int)fileName.find_last_of(L"\\", (unsigned int)-1);
            if (pos >= 0) {
                dirPath = fileName.Left(pos);
                fileName = fileName.Right(fileName.size() - pos - 1);
            }
        }
    } else if (fileName.size() == 0) {
        int pos = (int)dirPath.find_last_of(L"\\", (unsigned int)-1);
        if (pos >= 0) {
            fileName = dirPath.Right(dirPath.size() - pos - 1);
            dirPath = dirPath.Left(pos);
        }
    }

    if (overwrite != 0) {
        DirectoryEntry existing = GetDirectoryEntry(&fileName);
        ECBase::ECString existingId(existing.unk150);
        if (existingId.size() != 0) {
            strncpy(entry.unk150, existing.unk150, 0x14);
            strncpy(entry.unk100, existing.unk100, 0x40);
            strncpy(entry.unk140, existing.unk140, 0x10);
            entry.unk178 = existing.unk178;
            entry.unk184 = existing.unk184;
            entry.unk188 = existing.unk188;
        } else {
            overwrite = 0;
        }
    }
    if (overwrite == 0) {
        memset(entry.unk150, 0, 0x14);
        entry.unk184 = 7;
    }

    if (req.unk5C == -1) {
        int dot = (int)fileName.find_last_of(L".", (unsigned int)-1);
        if (dot >= 0) {
            ext = fileName.Right(fileName.size() - dot - 1);
        }
    } else {
        int typeCopy = req.unk5C;
        ext = ECFileAccess::Aliases::Get()->GetExtensionForType(&typeCopy);
    }

    strncpy(entry.unk0, fileName.ToNarrow().c_str(), 0x80);
    strncpy(entry.unk80, req.name40.ToNarrow().c_str(), 0x80);
    strncpy(entry.unk140, category.ToNarrow().c_str(), 0x10);

    entry.unk178 = req.unk65 != 0 ? 0x10001 : 0x10002;

    if (req.unk0 != 0 && req.unk4 > 0) {
        unk28f0 = req.unk4;
        entry.unk17c = req.unk4;
        unk28fc = req.unk0;
        entry.unk180 = req.unk4 + 100;
    } else {
        ECBase::ECString fullPath;
        if (NotEqualString(fileName.Right(4), L"." + ext)) {
            fullPath = dirPath + "\\" + fileName + L"." + ext;
        } else {
            fullPath = dirPath + "\\" + fileName;
        }

        fileAccess28f8 = new ECFileAccess::FileAccess(ECFileAccess::Aliases::Get()->Path(fullPath), DAT_00AF0444, DAT_00AF0458, 2);
        if (fileAccess28f8 != 0 && fileAccess28f8->handle != (void*)-1 && fileAccess28f8->Size() > 0) {
            unsigned int sz = fileAccess28f8->Size();
            unk28f0 = sz;
            entry.unk17c = sz;
            entry.unk180 = sz + 100;
            unk28fc = (int)::operator new(fileAccess28f8->Size());
            if (fileAccess28f8->Read((void*)unk28fc, fileAccess28f8->Size(), 1) != fileAccess28f8->Size()) {
                if (req.unk66 == 0) {
                    GUI::DragonAgeGUISystem* gui = (GUI::DragonAgeGUISystem*)g_clientExoApp->guiSystem;
                    if (gui != 0) {
                        ECBase::ECString msg(*LocString(0x5fe92).GetText());
                        PopupData popup;
                        popup.first.AssignText(msg);
                        *(unsigned char*)&popup.pad138 = 0;
                        popup.locs28[0].SetStringId(0x4f76b);
                        popup.slots[0].Assign(L"GUI.DialogBoxClosed");
                        gui->ShowPopup(&popup);
                    }
                }
                if (unk28fc != 0) {
                    ::operator delete((void*)unk28fc);
                    unk28fc = 0;
                }
                if (fileAccess28f8 != 0) {
                    delete fileAccess28f8;
                    fileAccess28f8 = 0;
                }
                {
                    Multithreading::ScopedLock lock(&mutex2964, true);
                    list2904.RemoveAt(0);
                }
                unk0 = 0;
                return false;
            }
            if (fileAccess28f8 != 0) {
                delete fileAccess28f8;
                fileAccess28f8 = 0;
            }
        } else {
            if (req.unk66 == 0) {
                GUI::DragonAgeGUISystem* gui = (GUI::DragonAgeGUISystem*)g_clientExoApp->guiSystem;
                if (gui != 0) {
                    ECBase::ECString msg(*LocString(0x5fe93).GetText());
                    PopupData popup;
                    popup.first.AssignText(msg);
                    *(unsigned char*)&popup.pad138 = 0;
                    popup.locs28[0].SetStringId(0x4f76b);
                    popup.slots[0].Assign(L"GUI.DialogBoxClosed");
                    gui->ShowPopup(&popup);
                }
            }
            if (unk28fc != 0) {
                ::operator delete((void*)unk28fc);
                unk28fc = 0;
            }
            if (fileAccess28f8 != 0) {
                delete fileAccess28f8;
                fileAccess28f8 = 0;
            }
            ClearQueues();
            unk0 = 0;
            return false;
        }
    }

    ReadChunk(&unk20, 0);
    IGUISystem* gui = g_clientExoApp->guiSystem;
    if (gui != 0) {
        GUI::GUICommunityFeatures* cf = (GUI::GUICommunityFeatures*)gui->Scene(0x38);
        if (cf != 0) {
            cf->field178 = req.name8;
        }
    }
    unk28f4 = GetTickCount();
    DirtySDK::LockerApiStartUpload((DirtySDK::LockerApiRef*)unk20, &entry, (int)pad_0024, overwrite, 0);
    return true;
}
