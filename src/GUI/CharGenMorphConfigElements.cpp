#include "GUI/CharGenMorphConfig.h"

#include "String/String.h"

static __forceinline int CompareElementName(const ECBase::PoolString &a, const ECBase::PoolString &b)
{
    return String::EqualsNoCase(&a, &b);
}

static __forceinline void PushStr(ECBase::ECDynArray<ECBase::ECString> &arr, const ECBase::ECString &val)
{
    arr.push_back(val);
}

static __forceinline void PushUint(ECBase::ECDynArray<unsigned int> &arr, const unsigned int &val)
{
    arr.push_back(val);
}

// File-local helper in CharGenMorphConfig.cpp (called directly by
// GUI::CharGenMorphConfig::HandleElement 0x00800B20). Non-address-taken
// internal linkage enables VC8's intra-TU parameter-homing optimization.
// FUNCTION: 0x007FFD70
static int __cdecl LookupKeyword(const GUI::CharGenMorphConfig::KeywordEntry *entries, int count, const wchar_t *key)
{
    for (int i = 0; i < count; ++i)
    {
        const wchar_t *name = entries[i].keyword;
        if (name && CompareElementName(key, name) == 0)
        {
            return entries[i].value;
        }
    }

    return 0;
}

// FUNCTION: 0x00800B20
void GUI::CharGenMorphConfig::HandleElement(const wchar_t *name, const wchar_t **atts, int count)
{
    unsigned int prevSize = ptrs0.size();

    if (CompareElementName(name, L"resource") == 0)
    {
        if (ptrs0.size() > 0 &&
            ((*ptrs0.rbegin() >= 8 && *ptrs0.rbegin() <= 0x15) || (*ptrs0.rbegin() >= 0 && *ptrs0.rbegin() <= 5)))
        {
            ptrs0.push_back(7);
        }
    }
    else if (CompareElementName(name, L"human_male") == 0)
    {
        if (ptrs0.size() > 0 && *ptrs0.rbegin() >= 8 && *ptrs0.rbegin() <= 0x15)
        {
            ptrs0.push_back(0);
        }
    }
    else if (CompareElementName(name, L"human_female") == 0)
    {
        if (ptrs0.size() > 0 && *ptrs0.rbegin() >= 8 && *ptrs0.rbegin() <= 0x15)
        {
            ptrs0.push_back(1);
        }
    }
    else if (CompareElementName(name, L"dwarf_male") == 0)
    {
        if (ptrs0.size() > 0 && *ptrs0.rbegin() >= 8 && *ptrs0.rbegin() <= 0x15)
        {
            ptrs0.push_back(2);
        }
    }
    else if (CompareElementName(name, L"dwarf_female") == 0)
    {
        if (ptrs0.size() > 0 && *ptrs0.rbegin() >= 8 && *ptrs0.rbegin() <= 0x15)
        {
            ptrs0.push_back(3);
        }
    }
    else if (CompareElementName(name, L"elf_male") == 0)
    {
        if (ptrs0.size() > 0 && *ptrs0.rbegin() >= 8 && *ptrs0.rbegin() <= 0x15)
        {
            ptrs0.push_back(4);
        }
    }
    else if (CompareElementName(name, L"elf_female") == 0)
    {
        if (ptrs0.size() > 0 && *ptrs0.rbegin() >= 8 && *ptrs0.rbegin() <= 0x15)
        {
            ptrs0.push_back(5);
        }
    }
    else if (CompareElementName(name, L"skins") == 0)
    {
        if (ptrs0.size() > 0 && *ptrs0.rbegin() == 6)
        {
            ptrs0.push_back(0x15);
        }
    }
    else if (CompareElementName(name, L"tattoos") == 0)
    {
        if (ptrs0.size() > 0 && *ptrs0.rbegin() == 6)
        {
            ptrs0.push_back(0x14);
        }
    }
    else if (CompareElementName(name, L"tattoo_colors") == 0)
    {
        if (ptrs0.size() > 0 && *ptrs0.rbegin() == 6)
        {
            ptrs0.push_back(0x13);
        }
    }
    else if (CompareElementName(name, L"crew_cut_colors") == 0)
    {
        if (ptrs0.size() > 0 && *ptrs0.rbegin() == 6)
        {
            ptrs0.push_back(0x12);
        }
    }
    else if (CompareElementName(name, L"brow_stubble_colors") == 0)
    {
        if (ptrs0.size() > 0 && *ptrs0.rbegin() == 6)
        {
            ptrs0.push_back(0x11);
        }
    }
    else if (CompareElementName(name, L"lip_makeup_colors") == 0)
    {
        if (ptrs0.size() > 0 && *ptrs0.rbegin() == 6)
        {
            ptrs0.push_back(0x10);
        }
    }
    else if (CompareElementName(name, L"blush_makeup_colors") == 0)
    {
        if (ptrs0.size() > 0 && *ptrs0.rbegin() == 6)
        {
            ptrs0.push_back(0x0f);
        }
    }
    else if (CompareElementName(name, L"eyes_makeup_colors") == 0)
    {
        if (ptrs0.size() > 0 && *ptrs0.rbegin() == 6)
        {
            ptrs0.push_back(0x0e);
        }
    }
    else if (CompareElementName(name, L"eyes_colors") == 0)
    {
        if (ptrs0.size() > 0 && *ptrs0.rbegin() == 6)
        {
            ptrs0.push_back(0x0d);
        }
    }
    else if (CompareElementName(name, L"skin_colors") == 0)
    {
        if (ptrs0.size() > 0 && *ptrs0.rbegin() == 6)
        {
            ptrs0.push_back(0x0c);
        }
    }
    else if (CompareElementName(name, L"hair_colors") == 0)
    {
        if (ptrs0.size() > 0 && *ptrs0.rbegin() == 6)
        {
            ptrs0.push_back(0x0b);
        }
    }
    else if (CompareElementName(name, L"beards") == 0)
    {
        if (ptrs0.size() > 0 && *ptrs0.rbegin() == 6)
        {
            ptrs0.push_back(10);
        }
    }
    else if (CompareElementName(name, L"hairs") == 0)
    {
        if (ptrs0.size() > 0 && *ptrs0.rbegin() == 6)
        {
            ptrs0.push_back(9);
        }
    }
    else if (CompareElementName(name, L"heads") == 0)
    {
        if (ptrs0.size() > 0 && *ptrs0.rbegin() == 6)
        {
            ptrs0.push_back(8);
        }
    }

    if (CompareElementName(name, L"morph_config") == 0)
    {
        if (ptrs0.size() == 0)
        {
            ptrs0.push_back(6);
        }
    }

    if (prevSize == ptrs0.size())
    {
        ptrs0.push_back(0x16);
    }

    if (*ptrs0.rbegin() == 7)
    {
        const wchar_t *nameAttr =
            (const wchar_t *)LookupKeyword(reinterpret_cast<const KeywordEntry *>(atts), count, L"name");
        if (nameAttr != 0)
        {
            switch (*(ptrs0.rbegin() + 1))
            {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
                switch (*(ptrs0.rbegin() + 2))
                {
                case 10:
                    PushStr(beards[*(ptrs0.rbegin() + 1)], nameAttr);
                    break;
                case 9: {
                    const wchar_t *cutAttr =
                        (const wchar_t *)LookupKeyword(reinterpret_cast<const KeywordEntry *>(atts), count, L"cut");
                    ECBase::ECString cutStr(cutAttr);
                    if (cutStr.size() == 0)
                    {
                        PushStr(list70[*(ptrs0.rbegin() + 1)], nameAttr);
                    }
                    else
                    {
                        for (unsigned int i = 0; i < cutStr.size(); ++i)
                        {
                            if (cutStr._Ptr_at_clamped(i) >= L'0' && cutStr._Ptr_at_clamped(i) <= L'4')
                            {
                                PushStr(list70[*(ptrs0.rbegin() + 1)], nameAttr);
                                PushUint(listD0[*(ptrs0.rbegin() + 1)], cutStr._Ptr_at_clamped(i) - L'0');
                            }
                        }
                    }
                    break;
                }
                case 8:
                    PushStr(headPresets[*(ptrs0.rbegin() + 1)], nameAttr);
                    break;
                }
                break;
            case 0x0b:
                hairColors.push_back(nameAttr);
                break;
            case 0x0c:
                skinTones.push_back(nameAttr);
                break;
            case 0x0d:
                eyeColors.push_back(nameAttr);
                break;
            case 0x0e:
                eyeShadowColors.push_back(nameAttr);
                break;
            case 0x0f:
                blushColors.push_back(nameAttr);
                break;
            case 0x10:
                lipColors.push_back(nameAttr);
                break;
            case 0x11:
                eyebrowColors.push_back(nameAttr);
                break;
            case 0x12:
                beardColors.push_back(nameAttr);
                break;
            case 0x13:
                tattooColors.push_back(nameAttr);
                break;
            case 0x14:
                tattoos.push_back(nameAttr);
                break;
            case 0x15:
                skinComplexions.push_back(nameAttr);
                break;
            }
        }
    }
}
