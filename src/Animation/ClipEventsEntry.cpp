// The original translation unit of the object 0x00A38550..0x00A38860 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/AnimationPCH.h"
#include "AnimBase.h"
#include "Gff4/Field.h"
#include "Gff4/FieldIds.h"
#include "Gff4/ImageView.h"
#include "Gff4/ListReader.h"
#include "Gff4/ReadList.h"
#include "Gff4/StructReader.h"

extern const unsigned int kReadPriorityHigh;

// FUNCTION: 0x00A38550
AnimBase::ClipEventsEntry::~ClipEventsEntry()
{
}

// FUNCTION: 0x00A385B0
AnimBase::ClipEventsEntry::ClipEventsEntry(const ECBase::ECString &clipName, unsigned id)
    : events(0, 0, 0, 0), animId(id), valid(0)
{
    resource = Resources::Find(clipName + L".evt", kReadPriorityHigh);
    if (resource.resource)
    {
        const unsigned size = resource.Size();
        Gff4::ImageView view;
        view.data = static_cast<Gff4::FileHeader *>(resource.Data());
        view.size = size;
        if (view.IsValid())
        {
            Gff4::StructReader root;
            view.GetRootStructReader(&root);
            Gff4::Field *field = root.GetTemplateView().FindFieldById(Gff4::FieldId::AnimationEventList);
            Gff4::ListReader list;
            Gff4::ReadListField(list, root, field);
            events = list;
            if (events.base)
            {
                valid = 1;
                const unsigned dot = clipName.rfind(L".");
                const unsigned count = clipName.size() - dot - 1;
                name = clipName.Right(count);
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
        unsigned int count = events.GetCount();
        if (count > 0)
        {
            unsigned int defaultId = 0;
            do
            {
                element = events.GetStructElement(i);
                Gff4::Field *field = element.GetTemplateView().GetFieldByIndex(1);
                int id = element.ReadDword(field, &defaultId);
                if (id == eventId)
                {
                    double defaultTime = 0.0;
                    field = element.GetTemplateView().GetFieldByIndex(0);
                    return static_cast<int>(element.ReadDouble(field, &defaultTime) * 1000.0);
                }
                ++i;
                count = events.GetCount();
            } while (i < count);
        }
    }
    return -1;
}
