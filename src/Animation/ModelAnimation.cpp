#include "Animation/ModelAnimation.h"
#include "Gff4/StructReader.h"
#include "Gff4/TemplateView.h"
#include "Gff4/GenericRef.h"
#include "Animation/ModelAnimationNode.h"
#include "ECBase/ECDynArray.h"
#include "GraphicsStructures/ExportValue.h"
#include <wchar.h>

static __forceinline double ReadDoubleAt(Gff4::StructReader *reader, int index, double def)
{
    Gff4::TemplateView view;
    void *field = reader->GetTemplateView(&view)->GetFieldByIndex(index);
    return reader->ReadDouble(field, &def);
}

static __forceinline unsigned GetListCount(Gff4::ListReader *reader)
{
    unsigned *p = *(unsigned *volatile *)&reader->first;
    return p ? *p : 0;
}

// FUNCTION: 0x00815800
void *Animation::ModelAnimation::MakeTrackRef(void *out, void *arg)
{
    Gff4::GenericRef *ref = static_cast<Gff4::GenericRef *>(out);
    if (arg != 0)
    {
        Gff4::StructReader *reader = (Gff4::StructReader *)this;
        unsigned tmp;
        unsigned typeWord = *(unsigned short *)reader->GetFieldTypeWord(&tmp, (Gff4::Field *)arg);
        unsigned raw = reader->GetFieldRawDword((Gff4::Field *)arg);
        ref->block = reinterpret_cast<Block *>(reader->image);
        ref->unkC = typeWord;
        ref->imageSize = reader->imageSize;
        ref->a = raw;
        return out;
    }
    ref->block = 0;
    ref->imageSize = 0;
    ref->unkC = 0xffffffff;
    ref->a = 0xffffffff;
    return out;
}

// FUNCTION: 0x008158E0
void Animation::ModelAnimation::GetMemoryFootprint(int *bytes, int *other)
{
    *bytes = 0;
    *other = 0;
    *bytes += GetListByteSize() + sizeof(ModelAnimation);
    *bytes += name.size() * sizeof(wchar_t);
    if (eventResource.resource != 0)
    {
        *bytes += eventResource.Size();
    }
    *bytes += animationResource.Size();
    *bytes = tracks.count * sizeof(ModelAnimationNode) + *bytes;
}

// FUNCTION: 0x00815EE0
int Animation::ModelAnimation::FindEventIndex(double t)
{
    unsigned i = 0;
    Gff4::ListReader *lr = &eventList;
    bool found = false;
    unsigned count = 0;
    int result = -1;
    if (lr->first != 0)
    {
        count = GetListCount(lr);
    }
    for (; !found && t > 0.0 && i < count; ++i)
    {
        Gff4::StructReader rd;
        rd = (const Gff4::StructReader &)lr->GetStructElement(i);
        double dv = ReadDoubleAt(&rd, 0, 0.0);
        if (t > dv)
        {
            result = (int)i;
        }
        else
        {
            found = true;
        }
    }
    return result;
}

// FUNCTION: 0x00816770
Animation::ModelAnimation::ModelAnimation(Resources *res1, Resources *res2)
    : Multithreading::SynchSafePointerList<ModelAnimation>(), name(), animationResource(*res1), eventResource(*res2),
      eventList(0, 0, 0, 0)
{
    unk28 = 1;
    isOverride = 0;
    isAdditive = 0;
    tracks.data = 0;
    isLoaded = 0;
    Load();
}

// FUNCTION: 0x00816870
Animation::ModelAnimation::~ModelAnimation()
{
    delete[] tracks.data;
}

// FUNCTION: 0x008164C0
void Animation::ModelAnimation::BindTracks(const ECBase::ECDynArray<GraphicsStructures::ExportValue> &exportValues,
                                           TrackCursor *cursors)
{
    Load();
    unsigned count = exportValues.size();
    const GraphicsStructures::ExportValue *values = exportValues.GetData();
    unsigned out = 0;
    unsigned node = 0;
    if (tracks.count > 0)
    {
        do
        {
            if (out >= count)
                return;
            const wchar_t *key;
            switch (values[out].valueType)
            {
            case 0:
                key = values[out].GetName<0>();
                break;
            case 1:
                key = values[out].GetName<1>();
                break;
            case 2:
                key = values[out].GetName<2>();
                break;
            case 3:
                key = values[out].GetName<3>();
                break;
            default:
                key = L"";
                break;
            }
            int r = wcscmp(tracks.data[node].name, key);
            if (r == 0)
            {
                cursors[out].keys = tracks.data[node].GetKeys();
                cursors[out].key = 0;
                out++;
                node++;
            }
            else if (r < 0)
            {
                node++;
            }
            else
            {
                cursors[out].keys = 0;
                cursors[out].key = 0;
                out++;
            }
        } while (node < tracks.count);
    }
    for (; out < count; out++)
    {
        cursors[out].keys = 0;
        cursors[out].key = 0;
    }
}
