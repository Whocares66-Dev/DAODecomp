#include "SaveLoadProxy.h"
#include "ECFileAccess/FileAccess.h"
#include "Gff4/ImageView.h"
#include "CCModule.h"
#include "CRules.h"
#include "CClientExoApp.h"
#include "C2DASource.h"
#include "GdaStore.h"

// SaveEntry vectors call the VC8 cleanup routine out of line.
template <> void std::vector<SaveLoadProxy::SaveEntry>::_Tidy();
template <> __forceinline ECBase::ECDynArray<SaveLoadProxy::SaveEntry>::~ECDynArray()
{
}

extern CRules *g_rules;
extern unsigned DAT_00AF0444;
extern unsigned DAT_00AF0458;

static __forceinline C2DASource *FindNamedTable(const ECBase::ECString &name)
{
    GdaStore *store = g_rules->gdaStore;
    return store->FindTableByName(const_cast<ECBase::ECString *>(&name));
}

typedef ECBase::ECDynArray<SaveLoadProxy::SaveEntry> SaveFolderList;

// ECDynArray's checked element access with the element's byte offset carried
// by the caller's loop. The exe keeps that offset in its own stack slot beside
// the index and adds it to the start as `start + offset`; the compiler's own
// strength reduction of `start[index]` emits the two operands the other way
// round.
static __forceinline SaveLoadProxy::SaveEntry &FolderAt(SaveFolderList &folders, unsigned index, unsigned offset)
{
    if (index < folders.InlineSize())
    {
        if (!(index < folders.InlineSize()))
            _invalid_parameter_noinfo();
        return *reinterpret_cast<SaveLoadProxy::SaveEntry *>(reinterpret_cast<char *>(folders.RawFirst()) + offset);
    }
    return SaveFolderList::s_default;
}

// FUNCTION: 0x006CFB60
void SaveLoadProxy::RefreshHeroes(bool importing)
{
    ClearHeroList();
    ECBase::ECDynArray<SaveEntry> folders(0);
    GatherCharacterFolders(folders);

    for (unsigned i = 0, offset = 0; i < folders.size(); ++i, offset += sizeof(SaveEntry))
    {
        unsigned size = 0;
        unsigned char *data = 0;
        ECFileAccess::FileAccess file(FolderAt(folders, i, offset).second + L".met", DAT_00AF0444, DAT_00AF0458, 2);
        if (file.handle != INVALID_HANDLE_VALUE)
        {
            size = file.Size();
            data = new unsigned char[size];
            if (file.Read(data, 1, size) != size)
            {
                delete[] data;
                data = 0;
                size = 0;
            }
        }

        Gff4::ImageView image(data, size);
        Gff4::StructReader reader(0, 0, 0);
        if (image.IsValid())
            reader = image.GetRootStructReader();

        bool skipHero = false;
        if (importing && reader.dataPtr && reader.HasField(0x41a9))
        {
            ECBase::ECString overrides = reader.ReadWStringById(0x41aa, L"");
            ECBase::ECDynArray<ECBase::ECString> required(0);
            overrides.Split(L";", &required);
            bool foundModule = false;
            C2DASource *table = FindNamedTable(L"ModuleOverrides");
            ECBase::ECString module = g_clientExoApp->GetModule()->ForScript_GetName();

            if (table)
            {
                ECBase::ECString value;
                int count = table->vf14();
                ECBase::ECDynArray<ECBase::ECString> allowed(0);
                for (int row = 0; row < count; ++row)
                {
                    table->GetStringByRowIndex(row, 0xc9112dda, &value);
                    if (value.Trim(L" \t") == module)
                    {
                        foundModule = true;
                        ECBase::ECString names;
                        table->GetStringByRowIndex(row, 0x4612c7f7, &names);
                        names.Split(L",", &allowed);
                    }
                }

                for (unsigned j = 0; j < allowed.size(); ++j)
                    allowed[j] = allowed[j].Trim(L" \t");
                if (foundModule)
                {
                    for (unsigned j = 0; j < required.size(); ++j)
                    {
                        if (!allowed.Contains(required[j].Trim(L" \t")))
                        {
                            skipHero = true;
                            break;
                        }
                    }
                }
            }

            if (!foundModule && g_clientExoApp && g_clientExoApp->GetModule())
            {
                ECBase::ECString name = reader.ReadWStringById(0x41a9, L"");
                if (name.find(module, 0) != ECBase::ECString::npos)
                    skipHero = true;
            }
        }

        if (!skipHero)
        {
            AddHero(FolderAt(folders, i, offset).first, FolderAt(folders, i, offset).timestamp, reader,
                    FolderAt(folders, i, offset).unk1C, FolderAt(folders, i, offset).unk20);
        }
        delete[] data;
    }
}
