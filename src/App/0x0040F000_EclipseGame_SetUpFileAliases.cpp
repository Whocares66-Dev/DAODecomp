#include <shlobj.h>
#include <direct.h>
#ifdef CreateDirectory
#undef CreateDirectory
#endif

#include "EclipseGame.h"
#include "CClientOptions.h"
#include "ECLog.h"
#include "Language.h"
#include "EngineServices.h"
#include "ECFileAccess/Aliases.h"
#include "ECFileAccess/DirectoryEntry.h"
#include "ECBase/ECList.h"

extern CClientOptions* g_ClientOptions;

bool __cdecl ReturnFalse();

namespace ECFileAccess {
bool __cdecl CreateDirectory(const ECBase::ECString& pathRef, bool recursive);
bool __cdecl FindAllFiles(const ECBase::ECString* path, ECBase::ECList<DirectoryEntry>* files, void* unused);
}

__forceinline ECFileAccess::DirectoryEntry::DirectoryEntry() : unk20(0), unk28(0), unk2C(0) {}

template<> void std::vector<ECBase::ECString>::push_back(const ECBase::ECString& _Val);
template<> std::vector<ECBase::ECString>::~vector();

static __forceinline bool AddAlias(const ECBase::ECString& name, const ECBase::ECString& path)
{
    return ECFileAccess::Aliases::Get()->Add((void*)&name, (void*)&path);
}

static __forceinline const wchar_t& CharAtClamped(const ECBase::ECString& s, unsigned int idx)
{
    if (idx <= s.length())
        return s[idx];
    return s[s.length()];
}

// FUNCTION: 0x0040F000
void EclipseGame::SetUpFileAliases()
{
    ECBase::ECString userDir;
    ECBase::ECString voLang;
    ECBase::ECString unusedStr;

    userDir.Assign(L".\\");
    if (strD4.size() == 0) {
        wchar_t folderPath[MAX_PATH];
        if (SHGetFolderPathW(0, CSIDL_PERSONAL, 0, 0, folderPath) == S_OK) {
            userDir.Assign(folderPath);
            if (CharAtClamped(userDir, userDir.size() - 1) != L'\\') {
                userDir.append(L"\\");
            }
        }
    } else {
        if (CharAtClamped(strD4, strD4.size() - 1) != L'\\') {
            strD4.append(L"\\");
        }
        if (ECFileAccess::CreateDirectory(strD4, true)) {
            userDir = strD4;
        }
    }

    str20.Assign(L".\\");
    wchar_t cwdBuf[MAX_PATH];
    if (_wgetcwd(cwdBuf, MAX_PATH) != 0) {
        ECBase::ECString cwdStr(cwdBuf);
        ECBase::ECString modPath = cwdStr + L"\\modules";
        ECBase::ECList<ECFileAccess::DirectoryEntry> files((ECFileAccess::DirectoryEntry()));
        if (!ECFileAccess::FindAllFiles(&modPath, &files, 0)) {
            int pos = (int)cwdStr.rfind(L'\\');
            if (pos >= 0) {
                cwdStr = cwdStr.Left(pos + 1);
                modPath = cwdStr + L"modules";
                if (ECFileAccess::FindAllFiles(&modPath, &files, 0)) {
                    str20 = cwdStr;
                }
            }
        }
    }

    ECBase::ECString installedCode = ReadInstalledCode();
    ECBase::ECString localeName = CodeToLocaleName(installedCode);

    bool bothEmpty = false;
    if (*g_ClientOptions->attr118.GetValueAddress() == L"" &&
        *g_ClientOptions->attr140.GetValueAddress() == L"") {
        bothEmpty = true;
    }

    userDir = userDir + L"BioWare\\Dragon Age\\";

    if (voLanguage == "") {
        ECBase::ECString voDir = str20 + L"packages\\core\\audio\\vo";
        ECBase::ECString wantedVo(*g_ClientOptions->attr140.GetValueAddress());
        ECBase::ECDynArray<ECBase::ECString> voFallbacks(0);
        if (localeName.size() != 0) {
            voFallbacks.push_back(localeName);
        }
        voFallbacks.push_back(L"en-us");
        if (!FindLanguageEntry(voDir, L"VO Language", wantedVo, voFallbacks, voLang)) {
            if (voLang.size() != 0) {
                g_ClientOptions->attr140.Set(voLang);
                g_ClientOptions->SaveToDragonAgeIni();
            } else if (!ReturnFalse() && EngineServices::Get() != 0) {
                ECLog::Log((ECLog*)EngineServices::GetLog(), L".\\ECWinApp.cpp", 0x88d, 0,
                           L"Could not find a valid folder for the VO language setting %s (as specified in DragonAge.ini) in path %s",
                           g_ClientOptions->attr140.GetValueAddress()->c_str(), voDir.c_str());
            }
        }
    } else {
        voLang = voLanguage;
    }

    ECBase::ECString foundTlk;
    ECBase::ECString tlkDir = str20 + L"packages\\core\\data\\talktables";
    ECBase::ECString wantedTlk = (L"core_" + *g_ClientOptions->attr118.GetValueAddress()) + L".tlk";
    ECBase::ECDynArray<ECBase::ECString> tlkFallbacks(0);
    if (localeName.size() != 0) {
        tlkFallbacks.push_back((L"core_" + localeName) + L".tlk");
    }
    tlkFallbacks.push_back(L"core_en-us.tlk");
    if (!FindLanguageEntry(tlkDir, L"Locale Language (Talk Tables)", wantedTlk, tlkFallbacks, foundTlk)) {
        if (foundTlk.size() != 0) {
            foundTlk = foundTlk.CheckedSubstring(5, -1);
            foundTlk = foundTlk.CheckedSubstring(0, foundTlk.find_first_of(L"_.", 0));
            g_ClientOptions->attr118.Set(foundTlk);
            g_ClientOptions->SaveToDragonAgeIni();
        } else if (!ReturnFalse() && EngineServices::Get() != 0) {
            ECLog::Log((ECLog*)EngineServices::GetLog(), L".\\ECWinApp.cpp", 0x8b3, 0,
                       L"Could not find a valid file for the Locale language (Talk Tables) setting %s (as specified in DragonAge.ini) in path %s",
                       g_ClientOptions->attr118.GetValueAddress()->c_str(), tlkDir.c_str());
        }
    }

    if (bothEmpty) {
        CClientOptions* opts = g_ClientOptions;
        if (*opts->attr118.GetValueAddress() != opts->attr140.GetValueAddress()) {
            g_ClientOptions->attr78.Set(1);
        }
    }

    ECFileAccess::CreateDirectory(userDir + L"packages\\core\\override", true);
    ECFileAccess::CreateDirectory(userDir + L"packages\\core\\data", true);
    ECFileAccess::CreateDirectory(userDir + L"AddIns", true);
    ECFileAccess::CreateDirectory(userDir + L"Offers", true);

    AddAlias(L"OPTIONS", userDir + L"Settings\\");
    AddAlias(L"PLAYERS", userDir + L"Characters\\");
    AddAlias(L"LOGS", userDir + L"Logs\\");
    AddAlias(L"SCREENSHOTS_USER", userDir + L"Screenshots\\User\\");
    AddAlias(L"SCREENSHOTS_ACHIEVEMENT", userDir + L"Screenshots\\Achievements\\");
    AddAlias(L"SCREENSHOTS_STORY", userDir + L"Screenshots\\Story\\");
    AddAlias(L"SEEDEDCHARACTERS", userDir + L"Pre-release Characters\\");
    AddAlias(L"BUILD_ADDINS", str20 + L"AddIns\\");
    AddAlias(L"ADDINS", userDir + L"AddIns\\");
    AddAlias(L"BUILD_OFFERS", str20 + L"Offers\\");
    AddAlias(L"OFFERS", userDir + L"Offers\\");
    AddAlias(L"WRITE_OVERRIDE", userDir + L"packages\\core\\override\\");
    AddAlias(L"WRITE_PATCH", userDir + L"packages\\core\\patch\\");
    AddAlias(L"WRITE_LOCALE", userDir + L"packages\\core\\locale\\");
    AddAlias(L"WRITE_DATA", userDir + L"packages\\core\\data\\");
    AddAlias(L"WRITE_MODULES", userDir + L"modules\\");
    AddAlias(L"PACKAGES", str20 + L"packages\\");
    AddAlias(L"OVERRIDE", str20 + L"packages\\core\\override\\");
    AddAlias(L"PATCH", str20 + L"packages\\core\\patch\\");
    AddAlias(L"LOCALE", str20 + L"packages\\core\\locale\\");
    AddAlias(L"DATA", str20 + L"packages\\core\\data\\");
    AddAlias(L"TOOLSET", str20 + L"packages\\core\\toolset\\");
    AddAlias(L"MODULES", str20 + L"modules\\");
    AddAlias(L"CURSORS", str20 + L"packages\\core\\data\\cursors\\");
    AddAlias(L"ENV", str20 + L"packages\\core\\env\\");
    AddAlias(L"AUDIO_SOUND", str20 + L"packages\\core\\audio\\sound\\");
    AddAlias(L"AUDIO_VO", ((str20 + L"packages\\core\\audio\\vo\\") + voLang) + L"\\");
    AddAlias(L"CAMP_OVERRIDE", L"\\override\\");
    AddAlias(L"CAMP_TOOLSET", L"\\toolset\\");
    AddAlias(L"CAMP_DATA", L"\\data\\");
    AddAlias(L"CAMP_LOCALE", L"\\locale\\");
    AddAlias(L"CAMP_PATCH", L"\\patch\\");
    AddAlias(L"CAMP_AUDIO_SOUND", L"\\audio\\sound\\");
    AddAlias(L"CAMP_AUDIO_VO", (L"\\audio\\vo\\" + voLang) + L"\\");
    AddAlias(L"CHARACTERS", L"\\override\\");
    AddAlias(L"CAMP_ENV", L"\\env\\");
    AddAlias(L"ADDINS_ENV", L"\\core\\env\\");
}
