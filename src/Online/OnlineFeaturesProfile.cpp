#include <OnlineFeatures.h>
#include <BuildVersion.h>
#include <ECFileAccess/Aliases.h>
#include <ECFileAccess/FileAccess.h>
#include <EngineServices.h>
#include "ServiceHubImpl.h"
#include <Fesl/FeslUnknown_00437600.h>
#include <Gff4/BlockRef.h>
#include <Gff4/RootedFile.h>

extern const unsigned int DAT_00AF0440;
extern const int DAT_00AF0454;
extern const unsigned int DAT_00AF0458;
ServiceHubImpl *FUN_0041E250();

template <> ECBase::ECDynArray<unsigned char>::ECDynArray(unsigned int);
template <> __forceinline ECBase::ECDynArray<unsigned char>::~ECDynArray()
{
}
template <> void std::vector<unsigned char>::_Tidy() throw();
template <> unsigned char *ECBase::ECDynArray<unsigned char>::DataOrNull();
template <> void *ECBase::ECDynArray<OnlineFeatures::Achievement>::At(unsigned int);

static __forceinline Fesl::FeslUnknown_00437600 *GetProfileAchievementManager()
{
    return static_cast<Fesl::FeslUnknown_00437600 *>(FUN_0041E250()->GetManager0());
}

// FUNCTION: 0x0048A030
bool OnlineFeatures::LoadOrCreateProfile()
{
    ECBase::ECString path =
        ECFileAccess::Aliases::Get()->Find(static_cast<const ECBase::ECString &>(L"OPTIONS")) + L"Profile.dap";
    ECFileAccess::FileAccess file(path, DAT_00AF0440, DAT_00AF0458, 2);
    if (file.handle == INVALID_HANDLE_VALUE)
    {
        // Create the default profile and its achievement records.
        if (!file6F10)
        {
            file6F10 = new Gff4::RootedFile;
            if (!file6F10)
                return false;
        }
        file6F10->SetFileTypeAndVersion(0x56415350, 0x302e3156);
        file6F10->SetPlatform(0x20204350);
        if (DefineProfileFields(file6F10))
        {
            ECBase::ECString name(L"default");
            Gff4::BlockRef root = file6F10->GetRootRef();
            if (root.block)
            {
                unsigned value = 0;
                if (EngineServices::GetBuildVersion())
                    value = reinterpret_cast<BuildVersion *>(EngineServices::GetBuildVersion())->GetBuildNumber();
                strB = name;
                root.SetStringById(0x6592, &name);
                root.SetInt32(0x6590, &value);
                root.SetInt32(0x6591, &value);
                SaveProfileAddinList(&root);
                SaveProfileOfferList(&root);
                Gff4::BlockRef list;
                root.GetStructListField(&list, 0x6593);
                if (list.block)
                {
                    list.ResizeList(1);
                    Gff4::BlockRef item;
                    list.GetStructListElement(&item, 0);
                    if (item.block)
                    {
                        item.SetStringById(0x6594, &name);
                        if (FUN_0041E250() && GetProfileAchievementManager())
                        {
                            unsigned size = GetProfileAchievementManager()->PrimarySlot1C();
                            unsigned char *data = new unsigned char[size];
                            GetProfileAchievementManager()->PrimarySlot18(reinterpret_cast<char *>(data), size);
                            if (size > 0)
                            {
                                Gff4::BlockRef bytes;
                                item.GetStructFieldRef(&bytes, 0x6595);
                                if (bytes.block)
                                {
                                    bytes.ResizeList(size);
                                    for (unsigned j = 0; j < size; ++j)
                                        bytes.SetListUInt8(j, data + j);
                                }
                            }
                            if (data)
                                delete[] data;
                        }
                        Gff4::BlockRef achievements;
                        item.GetStructListField(&achievements, 0x6596);
                        if (achievements.block)
                        {
                            achievements.ResizeList(vec6EF0.GetCount());
                            value = 0;
                            for (unsigned i = 0; i < vec6EF0.GetCount(); value = ++i)
                            {
                                Gff4::BlockRef entry;
                                achievements.GetStructListElement(&entry, i);
                                if (entry.block)
                                {
                                    entry.SetUInt32(0x6597, &value);
                                    value = static_cast<Achievement *>(vec6EF0.At(i))->unk10F;
                                    entry.SetUInt32(0x6598, &value);
                                    value = static_cast<Achievement *>(vec6EF0.At(i))->unk10E;
                                    entry.SetUInt32(0x6599, &value);
                                    value = static_cast<Achievement *>(vec6EF0.At(i))->unk114;
                                    entry.SetUInt32(0x659a, &value);
                                    entry.SetStringById(0x659b, &static_cast<Achievement *>(vec6EF0.At(i))->strD4);
                                }
                            }
                        }
                    }
                }
            }
        }
        ECBase::ECDynArray<unsigned char> bytes(0);
        if (!file6F10->FUN_004DBF40(bytes))
            return false;
        ECFileAccess::FileAccess output(path, DAT_00AF0440, DAT_00AF0454, 2);
        if (output.handle == INVALID_HANDLE_VALUE)
            return false;
        output.Write(bytes.DataOrNull(), bytes.size(), 1);
    }
    else
    {
        if (!file6F10)
            return false;
        Gff4::BlockRef root = file6F10->GetRootRef();
        // Older profiles can lack the list fields from the current profile schema.
        if (!root.HasField(0x65f4) || !root.HasField(0x65f5))
        {
            DefineProfileFields(file6F10);
            root = file6F10->GetRootRef();
        }
        if (root.block)
        {
            Gff4::BlockRef list;
            root.GetStructListField(&list, 0x6593);
            if (list.block)
            {
                for (unsigned i = 0; i < list.GetListCount(); ++i)
                {
                    Gff4::BlockRef item;
                    list.GetStructListElement(&item, i);
                    if (item.block)
                    {
                        Gff4::BlockRef sub;
                        item.GetStructListField(&sub, 0x65ff);
                        if (!sub.block)
                        {
                            DefineProfileFields(file6F10);
                            root = file6F10->GetRootRef();
                        }
                        break;
                    }
                }
            }
        }
        SaveProfile(&root, &strB);
        SaveProfileAddinList(&root);
        SaveProfileOfferList(&root);
        ECBase::ECDynArray<unsigned char> bytes(0);
        if (!file6F10->FUN_004DBF40(bytes))
            return false;
        file.Write(const_cast<unsigned char *>(bytes.GetData()), bytes.size(), 1);
    }
    profileLoaded = true;
    return true;
}
