#include "SaveGame.h"
#include "Gff4/BlockRef.h"
#include "Gff4/RootedFile.h"
#include <string.h>

// FUNCTION: 0x006439A0
Gff4::BlockRef SaveGame::GetAreaStruct(const ECBase::ECString &areaName, bool create)
{
    const unsigned int areaListField = 0x3e81;
    const unsigned int areaNameField = 1;
    Gff4::BlockRef out;

    if (!saveFile)
        goto missing;

    {
        struct __declspec(align(8)) AreaReferences
        {
            union {
                const wchar_t *defaultName;
                struct
                {
                    Gff4::Block *block;
                    unsigned int offset;
                } created;
            };
            struct
            {
                Gff4::Block *block;
                unsigned int offset;
            } element;
            Gff4::BlockRef genericList;
            Gff4::BlockRef structList;
            Gff4::BlockRef area;
            Gff4::BlockRef root;
            Gff4::Handle resolved;
            Gff4::Handle result;

            __forceinline AreaReferences(Gff4::RootedFile *file) : root(file->GetRootRef())
            {
            }
        } refs(saveFile);

        if (!refs.root.block)
            goto missing;
        refs.root.GetGenericListField(&refs.genericList, areaListField);
        refs.root.GetStructListField(&refs.structList, areaListField);
        if (!refs.genericList.block && !refs.structList.block)
            goto missing;

        unsigned int count = 0;
        if (refs.genericList.block)
            count = refs.genericList.GetListCount();
        else if (refs.structList.block)
            count = refs.structList.GetListCount();

        typedef Gff4::Handle *(Gff4::BlockRef::*ResolveStructOutFn)(Gff4::Handle *);
        const ResolveStructOutFn resolveStruct = reinterpret_cast<ResolveStructOutFn>(
            static_cast<Gff4::Handle (Gff4::BlockRef::*)()>(&Gff4::BlockRef::ResolveStruct));

        for (unsigned int i = 0; i < count; ++i)
        {
            Gff4::Handle *handle;
            if (refs.genericList.block)
            {
                refs.genericList.GetGenericListElement(&refs.element, i);
                if (!refs.element.block)
                    continue;
                handle = (reinterpret_cast<Gff4::BlockRef *>(&refs.element)->*resolveStruct)(&refs.resolved);
                refs.area.offset = handle->typeWord;
            }
            else if (refs.structList.block)
            {
                handle = static_cast<Gff4::Handle *>(refs.structList.GetStructListElement(&refs.result, i));
                refs.area.offset = handle->typeWord;
            }
            else
                continue;

            Gff4::Block *block = handle->block;
            unsigned int blockOffset = handle->blockOffset;
            refs.area.blockOffset = blockOffset;
            refs.area.block = block;
            if (block)
            {
                refs.defaultName = 0;
                const wchar_t *savedName =
                    static_cast<const wchar_t *>(refs.area.GetWideStringPointer(areaNameField, &refs.defaultName));
                if (const_cast<ECBase::ECString &>(areaName) == savedName)
                {
                    if (create)
                    {
                        if (refs.genericList.block)
                            refs.genericList.RemoveListElement(i);
                        else if (refs.structList.block)
                            refs.structList.RemoveListElement(i);
                        break;
                    }
                    out.block = block;
                    out.blockOffset = blockOffset;
                    out.offset = refs.area.offset;
                    return out;
                }
            }
        }

        if (create)
        {
            Gff4::Handle *handle;
            unsigned int typeWord;
            if (refs.genericList.block)
            {
                unsigned int index = refs.genericList.GetListCount();
                refs.genericList.ResizeList(index + 1);
                refs.genericList.GetGenericListElement(&refs.created, index);
                if (!refs.created.block)
                    goto missing;
                reinterpret_cast<Gff4::BlockRef *>(&refs.created)
                    ->NewStructBlock(reinterpret_cast<unsigned int>(s_areaTemplate));
                handle = (reinterpret_cast<Gff4::BlockRef *>(&refs.created)->*resolveStruct)(&refs.result);
                typeWord = handle->typeWord;
            }
            else if (refs.structList.block)
            {
                handle = static_cast<Gff4::Handle *>(refs.structList.AppendStructListElement(&refs.result));
                typeWord = handle->typeWord;
            }
            else
                goto missing;

            Gff4::Block *block = handle->block;
            unsigned int blockOffset = handle->blockOffset;
            refs.area.offset = typeWord;
            refs.area.blockOffset = blockOffset;
            refs.area.block = block;
            if (block)
            {
                const wchar_t *name = areaName.c_str();
                refs.area.SetWideString(areaNameField, &name);
                out.block = block;
                out.blockOffset = blockOffset;
                out.offset = typeWord;
                return out;
            }
        }
    }
missing:
    out.block = 0;
    out.blockOffset = 0;
    memset(&out.offset, 0, 4);
    return out;
}
