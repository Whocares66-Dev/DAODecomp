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

// FUNCTION: 0x004C9E30
ECBase::ECString ECFileAccess::Aliases::GetExtensionForType(int *type)
{
    ECBase::ECString result;
    switch (*type)
    {
    case -1:
        result.Assign(L"");
        break;
    case 0:
        result.Assign(L"res");
        break;
    case 1:
        result.Assign(L"bmp");
        break;
    case 2:
        result.Assign(L"mve");
        break;
    case 3:
        result.Assign(L"tga");
        break;
    case 4:
        result.Assign(L"wav");
        break;
    case 5:
        result.Assign(L"wfx");
        break;
    case 6:
        result.Assign(L"plt");
        break;
    case 7:
        result.Assign(L"ini");
        break;
    case 8:
        result.Assign(L"mp3");
        break;
    case 9:
        result.Assign(L"mpg");
        break;
    case 10:
        result.Assign(L"txt");
        break;
    case 0xb:
        result.Assign(L"wma");
        break;
    case 0xc:
        result.Assign(L"wmv");
        break;
    case 0xd:
        result.Assign(L"xmv");
        break;
    case 0xe:
        result.Assign(L"log");
        break;
    case 2000:
        result.Assign(L"plh");
        break;
    case 0x7d1:
        result.Assign(L"tex");
        break;
    case 0x7d2:
        result.Assign(L"mdl");
        break;
    case 0x7d3:
        result.Assign(L"thg");
        break;
    case 0x7d5:
        result.Assign(L"fnt");
        break;
    case 0x7d7:
        result.Assign(L"lua");
        break;
    case 0x7d8:
        result.Assign(L"slt");
        break;
    case 0x7d9:
        result.Assign(L"nss");
        break;
    case 0x7da:
        result.Assign(L"ncs");
        break;
    case 0x7db:
        result.Assign(L"mod");
        break;
    case 0x7dc:
        result.Assign(L"are");
        break;
    case 0x7dd:
        result.Assign(L"set");
        break;
    case 0x7de:
        result.Assign(L"ifo");
        break;
    case 0x7e0:
        result.Assign(L"wok");
        break;
    case 0x7e1:
        result.Assign(L"2da");
        break;
    case 0x7e2:
        result.Assign(L"tlk");
        break;
    case 0x7e6:
        result.Assign(L"txi");
        break;
    case 0x7e7:
        result.Assign(L"git");
        break;
    case 0x7e8:
        result.Assign(L"bti");
        break;
    case 0x7e9:
        result.Assign(L"uti");
        break;
    case 0x7ea:
        result.Assign(L"btc");
        break;
    case 0x7eb:
        result.Assign(L"utc");
        break;
    case 0x7ec:
        result.Assign(L"pck");
        break;
    case 0x7ed:
        result.Assign(L"dlg");
        break;
    case 0x7ee:
        result.Assign(L"itp");
        break;
    case 0x7ef:
        result.Assign(L"btt");
        break;
    case 0x7f0:
        result.Assign(L"utt");
        break;
    case 0x7f1:
        result.Assign(L"dds");
        break;
    case 0x7f2:
        result.Assign(L"bts");
        break;
    case 0x7f3:
        result.Assign(L"uts");
        break;
    case 0x7f4:
        result.Assign(L"ltr");
        break;
    case 0x7f5:
        result.Assign(L"gff");
        break;
    case 0x7f6:
        result.Assign(L"fac");
        break;
    case 0x7f7:
        result.Assign(L"bte");
        break;
    case 0x7f8:
        result.Assign(L"ute");
        break;
    case 0x7f9:
        result.Assign(L"btd");
        break;
    case 0x7fa:
        result.Assign(L"utd");
        break;
    case 0x7fb:
        result.Assign(L"btp");
        break;
    case 0x7fc:
        result.Assign(L"utp");
        break;
    case 0x7fd:
        result.Assign(L"dft");
        break;
    case 0x7fe:
        result.Assign(L"gic");
        break;
    case 0x7ff:
        result.Assign(L"gui");
        break;
    case 0x800:
        result.Assign(L"css");
        break;
    case 0x801:
        result.Assign(L"ccs");
        break;
    case 0x802:
        result.Assign(L"btm");
        break;
    case 0x803:
        result.Assign(L"utm");
        break;
    case 0x804:
        result.Assign(L"dwk");
        break;
    case 0x805:
        result.Assign(L"pwk");
        break;
    case 0x806:
        result.Assign(L"btg");
        break;
    case 0x807:
        result.Assign(L"utg");
        break;
    case 0x808:
        result.Assign(L"jrl");
        break;
    case 0x809:
        result.Assign(L"sav");
        break;
    case 0x80a:
        result.Assign(L"utw");
        break;
    case 0x80b:
        result.Assign(L"4pc");
        break;
    case 0x80c:
        result.Assign(L"ssf");
        break;
    case 0x810:
        result.Assign(L"ndb");
        break;
    case 0x811:
        result.Assign(L"ptm");
        break;
    case 0x812:
        result.Assign(L"ptt");
        break;
    case 0x813:
        result.Assign(L"bak");
        break;
    case 0x814:
        result.Assign(L"lst");
        break;
    case 0x815:
        result.Assign(L"tpc");
        break;
    case 0x819:
        result.Assign(L"map");
        break;
    case 0x80d:
        result.Assign(L"hak");
        break;
    case 0x80e:
        result.Assign(L"nwm");
        break;
    case 0x80f:
        result.Assign(L"bik");
        break;
    case 0x834:
        result.Assign(L"fx");
        break;
    case 0x835:
        result.Assign(L"xml");
        break;
    case 0x836:
        result.Assign(L"mml");
        break;
    case 0x818:
        result.Assign(L"vis");
        break;
    case 0x817:
        result.Assign(L"txb");
        break;
    case 0x816:
        result.Assign(L"mdx");
        break;
    case 3000:
        result.Assign(L"lyt");
        break;
    case 0xbb9:
        result.Assign(L"cut");
        break;
    case 0xbc4:
        result.Assign(L"apl");
        break;
    case 0xbd5:
        result.Assign(L"als");
        break;
    case 0xbba:
        result.Assign(L"rim");
        break;
    case 0xbbb:
        result.Assign(L"pth");
        break;
    case 0xbd4:
        result.Assign(L"lip");
        break;
    case 0xbbd:
        result.Assign(L"bwm");
        break;
    case 0xbc1:
        result.Assign(L"rsv");
        break;
    case 0xbc2:
        result.Assign(L"sig");
        break;
    case 0xbc3:
        result.Assign(L"xbx");
        break;
    case 0xce4:
        result.Assign(L"xls");
        break;
    case 0xce5:
        result.Assign(L"svr");
        break;
    case 0xce6:
        result.Assign(L"fxo");
        break;
    case 0xce7:
        result.Assign(L"png");
        break;
    case 0xce8:
        result.Assign(L"art");
        break;
    case 0xce9:
        result.Assign(L"jpg");
        break;
    case 0x270c:
        result.Assign(L"ids");
        break;
    case 9999:
        result.Assign(L"key");
        break;
    case 0x270e:
        result.Assign(L"bif");
        break;
    case 0x270d:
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
