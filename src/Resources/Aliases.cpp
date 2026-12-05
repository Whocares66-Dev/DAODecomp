// The original translation unit of the object 0x004C9E30..0x004CAA00 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/ResourcesPCH.h"
#include "ECFileAccess/Aliases.h"
#include <memory>

extern ECBase::ECString g_emptyString;

static __forceinline bool ResolveAlias(ECFileAccess::AliasNode *node, const ECBase::ECString &prefix,
                                       ECBase::ECString &result)
{
    for (; node; node = node->next)
    {
        if (node->entry.first == prefix)
        {
            result = node->entry.second;
            return true;
        }
    }
    return false;
}

#include "ECFileAccess/FileAccess.h"
#include "ECFileAccess/DirectoryEntry.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECList.h"
#include <wchar.h>
#undef RemoveDirectory
#undef DeleteFile
#undef CopyFile
#include "EngineServices.h"

template __declspec(noinline) std::pair<std::list<ECFileAccess::DirectoryEntry>::iterator, bool>::pair();

template __declspec(noinline) void std::list<ECFileAccess::DirectoryEntry>::push_back(
    const ECFileAccess::DirectoryEntry &);

__forceinline ECFileAccess::DirectoryEntry::DirectoryEntry() : lastWriteTime(0), fileSize(0), isDirectory(0)
{
}

extern EngineServices *g_services;

__declspec(noinline) ECFileAccess::Aliases *__fastcall GetServiceAliases(EngineServices *services);

namespace ECFileAccess
{
bool __stdcall FindLanguageEntry(const ECBase::ECString *path, void *unused, ECBase::ECString *wanted,
                                 ECBase::ECDynArray<ECBase::ECString> *fallbacks, ECBase::ECString *out);

bool DeleteFile(const ECBase::ECString &path) throw();

bool RemoveDirectory(const ECBase::ECString *path);

bool CopyFile(const ECBase::ECString &source, const ECBase::ECString &destination, bool failIfExists);

bool CreateDirectory(const ECBase::ECString &path, bool recursive);

bool FindFiles(const ECBase::ECString &path, const ECBase::ECString &pattern, ECBase::ECList<DirectoryEntry> &files,
               bool sort);

bool FindAllFiles(const ECBase::ECString *path, ECBase::ECList<DirectoryEntry> *files, bool sort);

bool DeleteTree(const ECBase::ECString &path, bool a, bool b, bool c, bool d);

} // namespace ECFileAccess

static __forceinline const wchar_t &LastPathCharacter(const ECBase::ECString &path)
{
    unsigned int length = path.size();
    unsigned int index = length - 1;
    if (index <= length)
    {
        return path.c_str()[index];
    }
    return path.c_str()[length];
}

#include "SaveGame.h"
#include "Gff4/BlockRef.h"
#include "LocString.h"
#include "CClientOptions.h"
#include "CCParty.h"
#include "Eclipse/GroupedInputMappings.h"
#include <windows.h>
#include "C2DASource.h"
#include <string.h>
#include <stdarg.h>
#include <xstring>
#include "CRules.h"
#include "GUI/GUISystem.h"
#include "CClientExoApp.h"
#include "GUI/ScaleformManager.h"
#include "GuiMovie.h"
#include "gfx/GFxPlayer.h"
#include "GUI/HighlightInfo.h"
#include "ECResMan/ResMan.h"
#include "Game/ScriptConstants.h"
#include "Gff4/FieldIds.h"
#include "GUI/TournamentScoreboardEntry.h"
#include "EclipseGame.h"
#include "GUI/DragonAgeGUISystem.h"
#include "LockerUploadRequest.h"
#include "OnlineFeatures.h"
#include "PopupData.h"

extern const unsigned int g_crc32Table[256];

extern CClientOptions *g_ClientOptions;

extern GUI::ScaleformManager *g_scaleformManager;

namespace CharGen
{
extern wchar_t *s_rimNames[2];

extern unsigned s_rimCount;

void ReleaseRims();

} // namespace CharGen

#include "ECMemory/ECMemory.h"
#include "ECMemory/Pools.h"
#include <new>
#include "ScriptVariableNames.h"
#include "ClampedUnitFloat.h"
#include "Rect.h"

// FUNCTION: 0x004C9E30
ECBase::ECString ECFileAccess::Aliases::GetExtensionForType(int *type)
{
    enum ResourceType
    {
        ResType_None = -1,
        ResType_RES = 0,
        ResType_BMP = 1,
        ResType_MVE = 2,
        ResType_TGA = 3,
        ResType_WAV = 4,
        ResType_WFX = 5,
        ResType_PLT = 6,
        ResType_INI = 7,
        ResType_MP3 = 8,
        ResType_MPG = 9,
        ResType_TXT = 10,
        ResType_WMA = 11,
        ResType_WMV = 12,
        ResType_XMV = 13,
        ResType_LOG = 14,
        ResType_PLH = 2000,
        ResType_TEX = 2001,
        ResType_MDL = 2002,
        ResType_THG = 2003,
        ResType_FNT = 2005,
        ResType_LUA = 2007,
        ResType_SLT = 2008,
        ResType_NSS = 2009,
        ResType_NCS = 2010,
        ResType_MOD = 2011,
        ResType_ARE = 2012,
        ResType_SET = 2013,
        ResType_IFO = 2014,
        ResType_WOK = 2016,
        ResType_2DA = 2017,
        ResType_TLK = 2018,
        ResType_TXI = 2022,
        ResType_GIT = 2023,
        ResType_BTI = 2024,
        ResType_UTI = 2025,
        ResType_BTC = 2026,
        ResType_UTC = 2027,
        ResType_PCK = 2028,
        ResType_DLG = 2029,
        ResType_ITP = 2030,
        ResType_BTT = 2031,
        ResType_UTT = 2032,
        ResType_DDS = 2033,
        ResType_BTS = 2034,
        ResType_UTS = 2035,
        ResType_LTR = 2036,
        ResType_GFF = 2037,
        ResType_FAC = 2038,
        ResType_BTE = 2039,
        ResType_UTE = 2040,
        ResType_BTD = 2041,
        ResType_UTD = 2042,
        ResType_BTP = 2043,
        ResType_UTP = 2044,
        ResType_DFT = 2045,
        ResType_GIC = 2046,
        ResType_GUI = 2047,
        ResType_CSS = 2048,
        ResType_CCS = 2049,
        ResType_BTM = 2050,
        ResType_UTM = 2051,
        ResType_DWK = 2052,
        ResType_PWK = 2053,
        ResType_BTG = 2054,
        ResType_UTG = 2055,
        ResType_JRL = 2056,
        ResType_SAV = 2057,
        ResType_UTW = 2058,
        ResType_4PC = 2059,
        ResType_SSF = 2060,
        ResType_HAK = 2061,
        ResType_NWM = 2062,
        ResType_BIK = 2063,
        ResType_NDB = 2064,
        ResType_PTM = 2065,
        ResType_PTT = 2066,
        ResType_BAK = 2067,
        ResType_LST = 2068,
        ResType_TPC = 2069,
        ResType_MDX = 2070,
        ResType_TXB = 2071,
        ResType_VIS = 2072,
        ResType_MAP = 2073,
        ResType_FX = 2100,
        ResType_XML = 2101,
        ResType_MML = 2102,
        ResType_LYT = 3000,
        ResType_CUT = 3001,
        ResType_RIM = 3002,
        ResType_PTH = 3003,
        ResType_BWM = 3005,
        ResType_RSV = 3009,
        ResType_SIG = 3010,
        ResType_XBX = 3011,
        ResType_APL = 3012,
        ResType_LIP = 3028,
        ResType_ALS = 3029,
        ResType_XLS = 3300,
        ResType_SVR = 3301,
        ResType_FXO = 3302,
        ResType_PNG = 3303,
        ResType_ART = 3304,
        ResType_JPG = 3305,
        ResType_IDS = 9996,
        ResType_ERF = 9997,
        ResType_BIF = 9998,
        ResType_KEY = 9999
    };

    ECBase::ECString result;
    switch (*type)
    {
    case ResType_None:
        result.Assign(L"");
        break;
    case ResType_RES:
        result.Assign(L"res");
        break;
    case ResType_BMP:
        result.Assign(L"bmp");
        break;
    case ResType_MVE:
        result.Assign(L"mve");
        break;
    case ResType_TGA:
        result.Assign(L"tga");
        break;
    case ResType_WAV:
        result.Assign(L"wav");
        break;
    case ResType_WFX:
        result.Assign(L"wfx");
        break;
    case ResType_PLT:
        result.Assign(L"plt");
        break;
    case ResType_INI:
        result.Assign(L"ini");
        break;
    case ResType_MP3:
        result.Assign(L"mp3");
        break;
    case ResType_MPG:
        result.Assign(L"mpg");
        break;
    case ResType_TXT:
        result.Assign(L"txt");
        break;
    case ResType_WMA:
        result.Assign(L"wma");
        break;
    case ResType_WMV:
        result.Assign(L"wmv");
        break;
    case ResType_XMV:
        result.Assign(L"xmv");
        break;
    case ResType_LOG:
        result.Assign(L"log");
        break;
    case ResType_PLH:
        result.Assign(L"plh");
        break;
    case ResType_TEX:
        result.Assign(L"tex");
        break;
    case ResType_MDL:
        result.Assign(L"mdl");
        break;
    case ResType_THG:
        result.Assign(L"thg");
        break;
    case ResType_FNT:
        result.Assign(L"fnt");
        break;
    case ResType_LUA:
        result.Assign(L"lua");
        break;
    case ResType_SLT:
        result.Assign(L"slt");
        break;
    case ResType_NSS:
        result.Assign(L"nss");
        break;
    case ResType_NCS:
        result.Assign(L"ncs");
        break;
    case ResType_MOD:
        result.Assign(L"mod");
        break;
    case ResType_ARE:
        result.Assign(L"are");
        break;
    case ResType_SET:
        result.Assign(L"set");
        break;
    case ResType_IFO:
        result.Assign(L"ifo");
        break;
    case ResType_WOK:
        result.Assign(L"wok");
        break;
    case ResType_2DA:
        result.Assign(L"2da");
        break;
    case ResType_TLK:
        result.Assign(L"tlk");
        break;
    case ResType_TXI:
        result.Assign(L"txi");
        break;
    case ResType_GIT:
        result.Assign(L"git");
        break;
    case ResType_BTI:
        result.Assign(L"bti");
        break;
    case ResType_UTI:
        result.Assign(L"uti");
        break;
    case ResType_BTC:
        result.Assign(L"btc");
        break;
    case ResType_UTC:
        result.Assign(L"utc");
        break;
    case ResType_PCK:
        result.Assign(L"pck");
        break;
    case ResType_DLG:
        result.Assign(L"dlg");
        break;
    case ResType_ITP:
        result.Assign(L"itp");
        break;
    case ResType_BTT:
        result.Assign(L"btt");
        break;
    case ResType_UTT:
        result.Assign(L"utt");
        break;
    case ResType_DDS:
        result.Assign(L"dds");
        break;
    case ResType_BTS:
        result.Assign(L"bts");
        break;
    case ResType_UTS:
        result.Assign(L"uts");
        break;
    case ResType_LTR:
        result.Assign(L"ltr");
        break;
    case ResType_GFF:
        result.Assign(L"gff");
        break;
    case ResType_FAC:
        result.Assign(L"fac");
        break;
    case ResType_BTE:
        result.Assign(L"bte");
        break;
    case ResType_UTE:
        result.Assign(L"ute");
        break;
    case ResType_BTD:
        result.Assign(L"btd");
        break;
    case ResType_UTD:
        result.Assign(L"utd");
        break;
    case ResType_BTP:
        result.Assign(L"btp");
        break;
    case ResType_UTP:
        result.Assign(L"utp");
        break;
    case ResType_DFT:
        result.Assign(L"dft");
        break;
    case ResType_GIC:
        result.Assign(L"gic");
        break;
    case ResType_GUI:
        result.Assign(L"gui");
        break;
    case ResType_CSS:
        result.Assign(L"css");
        break;
    case ResType_CCS:
        result.Assign(L"ccs");
        break;
    case ResType_BTM:
        result.Assign(L"btm");
        break;
    case ResType_UTM:
        result.Assign(L"utm");
        break;
    case ResType_DWK:
        result.Assign(L"dwk");
        break;
    case ResType_PWK:
        result.Assign(L"pwk");
        break;
    case ResType_BTG:
        result.Assign(L"btg");
        break;
    case ResType_UTG:
        result.Assign(L"utg");
        break;
    case ResType_JRL:
        result.Assign(L"jrl");
        break;
    case ResType_SAV:
        result.Assign(L"sav");
        break;
    case ResType_UTW:
        result.Assign(L"utw");
        break;
    case ResType_4PC:
        result.Assign(L"4pc");
        break;
    case ResType_SSF:
        result.Assign(L"ssf");
        break;
    case ResType_NDB:
        result.Assign(L"ndb");
        break;
    case ResType_PTM:
        result.Assign(L"ptm");
        break;
    case ResType_PTT:
        result.Assign(L"ptt");
        break;
    case ResType_BAK:
        result.Assign(L"bak");
        break;
    case ResType_LST:
        result.Assign(L"lst");
        break;
    case ResType_TPC:
        result.Assign(L"tpc");
        break;
    case ResType_MAP:
        result.Assign(L"map");
        break;
    case ResType_HAK:
        result.Assign(L"hak");
        break;
    case ResType_NWM:
        result.Assign(L"nwm");
        break;
    case ResType_BIK:
        result.Assign(L"bik");
        break;
    case ResType_FX:
        result.Assign(L"fx");
        break;
    case ResType_XML:
        result.Assign(L"xml");
        break;
    case ResType_MML:
        result.Assign(L"mml");
        break;
    case ResType_VIS:
        result.Assign(L"vis");
        break;
    case ResType_TXB:
        result.Assign(L"txb");
        break;
    case ResType_MDX:
        result.Assign(L"mdx");
        break;
    case ResType_LYT:
        result.Assign(L"lyt");
        break;
    case ResType_CUT:
        result.Assign(L"cut");
        break;
    case ResType_APL:
        result.Assign(L"apl");
        break;
    case ResType_ALS:
        result.Assign(L"als");
        break;
    case ResType_RIM:
        result.Assign(L"rim");
        break;
    case ResType_PTH:
        result.Assign(L"pth");
        break;
    case ResType_LIP:
        result.Assign(L"lip");
        break;
    case ResType_BWM:
        result.Assign(L"bwm");
        break;
    case ResType_RSV:
        result.Assign(L"rsv");
        break;
    case ResType_SIG:
        result.Assign(L"sig");
        break;
    case ResType_XBX:
        result.Assign(L"xbx");
        break;
    case ResType_XLS:
        result.Assign(L"xls");
        break;
    case ResType_SVR:
        result.Assign(L"svr");
        break;
    case ResType_FXO:
        result.Assign(L"fxo");
        break;
    case ResType_PNG:
        result.Assign(L"png");
        break;
    case ResType_ART:
        result.Assign(L"art");
        break;
    case ResType_JPG:
        result.Assign(L"jpg");
        break;
    case ResType_IDS:
        result.Assign(L"ids");
        break;
    case ResType_KEY:
        result.Assign(L"key");
        break;
    case ResType_BIF:
        result.Assign(L"bif");
        break;
    case ResType_ERF:
        result.Assign(L"erf");
        break;
    default:
        result.Assign(L"");
        break;
    }
    return result;
}

// FUNCTION: 0x004CA590
void ECFileAccess::Aliases::Clear()
{
    for (AliasNode *node = head; node != 0; node = head)
    {
        head = node->next;
        std::auto_ptr<ECFileAccess::AliasNode> guard(node);
    }
    head = 0;
}

// FUNCTION: 0x004CA610
ECFileAccess::Aliases::~Aliases()
{
    Clear();
}

// FUNCTION: 0x004CA620
bool ECFileAccess::Aliases::Add(void *name, void *path)
{
    bool result = false;
    if (static_cast<ECBase::ECString *>(name)->size() > 0)
    {
        AliasNode *cur = head;
        AliasNode *prev = 0;
        bool found = false;
        if (cur != 0)
        {
            do
            {
                if (found)
                {
                    goto done;
                }
                if (cur->entry.first == *static_cast<ECBase::ECString *>(name))
                {
                    found = true;
                }
                else
                {
                    if (cur->entry.first > *static_cast<ECBase::ECString *>(name))
                    {
                        break;
                    }
                    prev = cur;
                    cur = cur->next;
                }
            } while (cur != 0);
            if (found)
            {
                goto done;
            }
        }
        AliasNode *node = new AliasNode;
        node->entry.first = *static_cast<ECBase::ECString *>(name);
        node->entry.second = *static_cast<ECBase::ECString *>(path);
        node->next = cur;
        if (prev != 0)
        {
            prev->next = node;
        }
        else
        {
            head = node;
        }
        result = true;
    }
done:
    return result;
}

// FUNCTION: 0x004CA710
bool ECFileAccess::Aliases::Remove(void *name)
{
    bool result = false;
    const ECBase::ECString &alias = *static_cast<const ECBase::ECString *>(name);
    if (alias.size() > 0)
    {
        AliasNode *prev = 0;
        AliasNode *node = head;
        while (node != 0)
        {
            if (node->entry.first == alias)
            {
                if (prev != 0)
                {
                    prev->next = node->next;
                }
                else
                {
                    head = node->next;
                }
                delete node;
                result = true;
                break;
            }
            prev = node;
            node = node->next;
        }
    }
    return result;
}

// FUNCTION: 0x004CA780
ECBase::ECString ECFileAccess::Aliases::Path(const ECBase::ECString &name)
{
    ECBase::ECString result;
    if (name.size() > 0)
    {
        int colon = name.find(L':', 0);
        if (colon >= 0)
        {
            AliasNode *node = head;
            ECBase::ECString prefix = name.CheckedSubstring(0, colon);
            if (!node || !ResolveAlias(node, prefix, result))
            {
                result = prefix;
                result.append(L":");
            }
            name.CheckedSubstring(colon + 1, name.size()).ToLowerAscii(prefix);
            result.append(prefix);
        }
        else
        {
            result = name;
        }
    }
    return result;
}

// FUNCTION: 0x004CA8D0
const ECBase::ECString &ECFileAccess::Aliases::Find(const ECBase::ECString &name)
{
    if (name.size() > 0)
    {
        for (AliasNode *node = head; node != 0; node = node->next)
        {
            if (node->entry.first == name)
            {
                return node->entry.second;
            }
        }
    }
    return g_emptyString;
}

// From src/Core/ECString.cpp (formerly ECBase::ECString::HasExtensionOfThree)
// FUNCTION: 0x004CA910
int ECFileAccess::Aliases::HasExtensionOfThree(const ECBase::ECString *name)
{
    if (name->GetLength() > 4)
    {
        unsigned idx = name->GetLength() - 4;
        if (name->CharAt(idx) == L'.')
            return 1;
    }
    return 0;
}

// folded in the exe with Stub::ClearDword_0x0 (0x00451780)
ECFileAccess::Aliases::Aliases()
{
    head = 0;
}

// FUNCTION: 0x004CA960
unsigned int Crc32(const unsigned char *data, unsigned int len)
{
    unsigned int crc = 0xffffffff;
    unsigned int i = 0;
    unsigned int n = len;
    if (n > 0)
    {
        do
        {
            unsigned int low = crc & 0xff;
            unsigned int idx = data[i] ^ low;
            crc = (crc >> 8) ^ g_crc32Table[idx];
            i = i + 1;
        } while (i < n);
    }
    return ~crc;
}

// FUNCTION: 0x004CA9A0
unsigned int Crc32Wide(const void *data, int length)
{
    unsigned int crc = 0xFFFFFFFFu;
    unsigned int n = (unsigned int)(length * 2);
    if (n != 0)
    {
        const unsigned char *p = (const unsigned char *)data + 1;
        unsigned int count = ((n - 1) >> 1) + 1;
        do
        {
            crc = (crc >> 8) ^ g_crc32Table[(crc & 0xFF) ^ p[-1]];
            crc = (crc >> 8) ^ g_crc32Table[(crc & 0xFF) ^ p[0]];
            p += 2;
            --count;
        } while (count != 0);
    }
    return ~crc;
}
