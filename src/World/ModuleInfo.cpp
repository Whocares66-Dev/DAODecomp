#include <ModuleInfo.h>
#include "CClientOptions.h"
#include "ECFileAccess/FileAccess.h"
#include "Gff4/ImageView.h"
#include "Gff4/StructReader.h"

// From src/World/0x005D6D90_ModuleInfo_ModuleInfo.cpp
// FUNCTION: 0x005D6D90
ModuleInfo::ModuleInfo(const ECBase::ECString &name, const ECBase::ECString &displayName,
                       const ECBase::ECString &description)
    : name(name), displayName(displayName), description(description)
{
    AddNamedMember(L"Name", &this->name);
    AddNamedMember(L"DisplayName", &this->displayName);
    AddNamedMember(L"Description", &this->description);
}

// From src/World/0x005D6F90_ModuleInfo_ModuleInfo.cpp
// FUNCTION: 0x005D6F90 ModuleInfo::~ModuleInfo
void EmitModuleInfoDestructor(ModuleInfo *object)
{
    object->ModuleInfo::~ModuleInfo();
}

extern CClientOptions *g_ClientOptions;
extern unsigned int DAT_00AF0444;
extern unsigned int DAT_00AF0458;

typedef ECBase::ECString (Gff4::StructReader::*ReadWStringByIdValFn)(unsigned int, const ECBase::ECString &);

// FUNCTION: 0x005D7840
ModuleInfo *__stdcall ModuleInfo::LoadFromCif(const ECBase::ECString &path, ECBase::ECString name)
{
    ModuleInfo *result = 0;
    ECBase::ECString filename(name);
    filename.RemoveInvalidCharacters(true, false, false);
    filename.append(L".cif");

    ECFileAccess::FileAccess *file =
        new ECFileAccess::FileAccess(path + L"\\" + name + L"\\" + filename, DAT_00AF0444, DAT_00AF0458, 2);
    if (!file || file->handle == INVALID_HANDLE_VALUE)
    {
        filename.Assign(L"campaign.cif");
        delete file;
        file = new ECFileAccess::FileAccess(path + L"\\" + name + L"\\" + filename, DAT_00AF0444, DAT_00AF0458, 2);
    }

    if (file != 0)
    {
        if (file->handle != INVALID_HANDLE_VALUE)
        {
            unsigned int size = file->Size();
            void *data = ::operator new(size);
            if (file->Read(data, 1, size) == size)
            {
                Gff4::ImageView image(data, size);
                if (image.IsValid())
                {
                    ECBase::ECString language(*g_ClientOptions->attr118.GetValueAddress());
                    language = language.ToUpperAscii();
                    unsigned int titleId = 0;
                    unsigned int descId = 0;
                    if (language == L"EN-US")
                    {
                        titleId = 0x42d2;
                        descId = 0x42db;
                    }
                    else if (language == L"FR-FR")
                    {
                        titleId = 0x42d3;
                        descId = 0x42dc;
                    }
                    else if (language == L"DE-DE")
                    {
                        titleId = 0x42d4;
                        descId = 0x42dd;
                    }
                    else if (language == L"PL-PL")
                    {
                        titleId = 0x42d5;
                        descId = 0x42de;
                    }
                    else if (language == L"RU-RU")
                    {
                        titleId = 0x42d6;
                        descId = 0x42df;
                    }
                    else if (language == L"IT-IT")
                    {
                        titleId = 0x42d7;
                        descId = 0x42e0;
                    }
                    else if (language == L"ES-ES")
                    {
                        titleId = 0x42d8;
                        descId = 0x42e1;
                    }
                    else if (language == L"HU-HU")
                    {
                        titleId = 0x42d9;
                        descId = 0x42e2;
                    }
                    else if (language == L"CS-CZ")
                    {
                        titleId = 0x42da;
                        descId = 0x42e3;
                    }

                    ECBase::ECString display;
                    ECBase::ECString description;
                    if (titleId != 0)
                    {
                        display = (image.GetRootStructReader().*
                                   reinterpret_cast<ReadWStringByIdValFn>(&Gff4::StructReader::ReadWStringById))(
                            titleId, ECBase::ECString());
                    }
                    if (descId != 0)
                    {
                        description = (image.GetRootStructReader().*
                                       reinterpret_cast<ReadWStringByIdValFn>(&Gff4::StructReader::ReadWStringById))(
                            descId, ECBase::ECString());
                    }
                    if (display.empty())
                    {
                        display = name;
                    }
                    result = new ModuleInfo(name, display, description);
                }
            }
            ::operator delete(data);
        }
        delete file;
    }
    return result;
}
