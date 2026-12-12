// The original translation unit of the object 0x00A38550..0x00A38860 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/AnimationPCH.h"
#define NOMINMAX
#include "AnimBase.h"
#include "Gff4/Field.h"
#include "Gff4/FieldIds.h"
#include "Gff4/ImageView.h"
#include "Gff4/ListReader.h"
#include "Gff4/StructReader.h"

extern const unsigned int DAT_00AF046C;

static inline int ReadEventListOffset(unsigned int offset, char *data)
{
    void *base = reinterpret_cast<void *>(offset);
    int __based(base) *value = (int __based(base) *)(unsigned int)data;
    return *value;
}

static __forceinline Gff4::ListReader ReadEventList(Gff4::StructReader &reader, Gff4::Field *field)
{
    Gff4::ListReader result;
    int offset;
    if (field && (offset = ReadEventListOffset(field->offset, reader.dataPtr)) != -1)
    {
        result.elementType = static_cast<unsigned short>(field->typeWord);
        result.image = reader.image;
        result.base = reader.image->Data() + offset;
        result.imageSize = reader.imageSize;
    }
    else
    {
        result.base = 0;
        result.image = 0;
        result.imageSize = 0;
        result.elementType = ~0u;
    }
    return result;
}

// FUNCTION: 0x00A38550
AnimBase::ClipEventsEntry::~ClipEventsEntry()
{
}

// FUNCTION: 0x00A385B0
AnimBase::ClipEventsEntry::ClipEventsEntry(const ECBase::ECString &clipName, unsigned id)
    : events(0, 0, 0, 0), animId(id), valid(0)
{
    resource = Resources::Find(clipName + L".evt", DAT_00AF046C);
    if (resource.resource)
    {
        unsigned size = resource.Size();
        Gff4::ImageView view;
        view.data = static_cast<Gff4::FileHeader *>(resource.Data());
        view.size = size;
        if (view.IsValid())
        {
            Gff4::StructReader sr;
            view.GetRootStructReader(&sr);
            Gff4::Field *fld = sr.GetTemplateView().FindFieldById(Gff4::FieldId::AnimationEventList);
            events = ReadEventList(sr, fld);
            if (events.base)
            {
                valid = 1;
                ECBase::ECString &clip = const_cast<ECBase::ECString &>(clipName);
                unsigned idx = clip.rfind(L".");
                unsigned count = clip.size() - idx - 1;
                name = clip.Right(count);
            }
        }
    }
}

// FUNCTION: 0x00A38780
int AnimBase::ClipEventsEntry::GetEventTimeMs(int eventId)
{
    Gff4::StructReader element(0, 0, 0);
    if (valid != 0)
    {
        unsigned int i = 0;
        Gff4::ListReader *list = &events;
        unsigned int count = list->GetCount();
        if (count > 0)
        {
            unsigned int defaultId = 0;
            do
            {
                element = list->GetStructElement(i);
                Gff4::Field *field = element.GetTemplateView().GetFieldByIndex(1);
                int id = element.ReadDword(field, &defaultId);
                if (id == eventId)
                {
                    double defaultTime = 0.0;
                    field = element.GetTemplateView().GetFieldByIndex(0);
                    return static_cast<int>(element.ReadDouble(field, &defaultTime) * 1000.0);
                }
                ++i;
                count = list->GetCount();
            } while (i < count);
        }
    }
    return -1;
}
