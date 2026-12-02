// The original translation unit of the object 0x007D2E70..0x007D32F0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include <string.h>
#include <xmmintrin.h>
#include "Resources.h"
#include "Gff4/TemplateView.h"
#include "Gff4/Field.h"
#include "Gff4/ImageView.h"
#include "Gff4/ListReader.h"
#include "Gff4/StructReader.h"
#include "EC/Cutscene/Curve.h"
#include "Math/Vector4f.h"

extern unsigned int DAT_00AF046C;

extern wchar_t DAT_00ADEF14[];

namespace EC
{
namespace Cutscene
{
char __cdecl ReadAreaTagAndLodPosition(void *resourceName, ECBase::ECString *outAreaTag,
                                       Math::Vector4f *outLodPosition);

}

} // namespace EC

#include "EC/Cutscene/Actor/Action.h"

namespace
{
class CurveListReader : public Gff4::ListReader
{
  public:
    ~CurveListReader()
    {
    }
    unsigned int Count() const
    {
        return first ? *first : 0;
    }
};

} // namespace

template <> void CurveVector::resize(size_type);

#include "EC/Cutscene/Actor/ActionSound.h"

// VC8 passes the result string in the first, hidden stack argument.
typedef ECBase::ECString (Gff4::StructReader::*ReadStringValue)(unsigned int, const ECBase::ECString &);

#include "EclipsePrivate/CContent_FMOD.h"

extern "C" void __cdecl _invalid_parameter_noinfo();

void operator delete(void *p);

#include <stddef.h>

namespace
{
typedef EC::Cutscene::Actor::ActionSound StdLayoutClass0;

typedef char StdOffset0_unk28[offsetof(StdLayoutClass0, unk28) == 0x28 ? 1 : -1];

typedef char StdOffset0_unk2C[offsetof(StdLayoutClass0, unk2C) == 0x2C ? 1 : -1];

typedef char StdOffset0_unk48[offsetof(StdLayoutClass0, unk48) == 0x48 ? 1 : -1];

} // namespace

// FUNCTION: 0x007D2E70
char __cdecl EC::Cutscene::ReadAreaTagAndLodPosition(void *resourceName, ECBase::ECString *outAreaTag,
                                                     Math::Vector4f *outLodPosition)
{
    Resources res = Resources::Find(resourceName, DAT_00AF046C);
    if (res.resource != 0)
    {
        unsigned int size = res.Size();
        void *data = res.Data();
        // Keep the original eight-byte image workspace; only the header prefix is
        // used.
        __declspec(align(4)) struct
        {
            Gff4::ImageView view;
            Gff4::ListReader list;
            Gff4::StructReader root;
            unsigned int c1[sizeof(Curve) / 4], c0[sizeof(Curve) / 4], c2[sizeof(Curve) / 4];
        } readers;
        readers.view.data = data;
        readers.view.size = size;
        if (readers.view.IsValid())
        {
            readers.view.GetRootStructReader(&readers.root);
            const wchar_t *def = DAT_00ADEF14;
            wchar_t *s;
            {
                Gff4::TemplateView tv;
                void *field = ((Gff4::TemplateView *)readers.root.GetTemplateView(&tv))->FindFieldById(0xbc2);
                s = (wchar_t *)readers.root.ReadStringPtr(field, &def);
            }
            if (s != 0)
            {
                if (wcslen(s) != 0)
                {
                    outAreaTag->Assign(s);
                    readers.root.ReadListById(&readers.list, 0x1393);
                    if (readers.list.elements == 0 || *readers.list.elements != 3)
                    {
                        Math::Vector4f z(0.0f, 0.0f, 0.0f);
                        outLodPosition->v = z.v;
                    }
                    else
                    {
                        ((Curve *)readers.c0)->EC::Cutscene::Curve::Curve(&readers.list.GetStructElement(0));
                        ((Curve *)readers.c1)->EC::Cutscene::Curve::Curve(&readers.list.GetStructElement(1));
                        ((Curve *)readers.c2)->EC::Cutscene::Curve::Curve(&readers.list.GetStructElement(2));
                        outLodPosition->x = ((Curve *)readers.c0)->ValueAt(0.0f);
                        outLodPosition->y = ((Curve *)readers.c1)->ValueAt(0.0f);
                        outLodPosition->z = ((Curve *)readers.c2)->ValueAt(0.0f);
                    }
                    return 1;
                }
            }
        }
    }
    return 0;
}

// From src/Conversation/0x007D30B0_EC_Cutscene_Actor_Action_EvalCurve.cpp
// FUNCTION: 0x007D30B0
float EC::Cutscene::Actor::Action::EvalCurve(int curveIndex, float tLocal)
{
    Curve *&c = CurveAt(curveIndex);
    float time = start + tLocal;
    return c->ValueAt(time);
}

// From src/Conversation/0x007D3100_EC_Cutscene_Actor_ActionSound_Update.cpp
// FUNCTION: 0x007D3100
void EC::Cutscene::Actor::ActionSound::Update(float dt, float tLocal)
{
    unsigned idx = 0;
    while (true)
    {
        if (idx >= curves.size())
            break;
        if (CurveAt(idx)->HasVertices() && unk28)
        {
            EclipsePrivate::ParamInfo info;
            float v = EvalCurve(idx, (volatile float &)tLocal);
            if (unk28->GetParameterInfoByIndex(idx, &info))
            {
                float val = (float)((v + 100.0) / 100.0);
                if (val > info.rangeMax)
                    val = info.rangeMax;
                if (val < info.rangeMin)
                    val = info.rangeMin;
                info.value = val;
                unk28->SetParameterByIndex(idx, &info);
            }
        }
        ++idx;
    }
    if (tLocal < 0.001 && tLocal - dt <= 0.0)
    {
        if (unk28 && !unk28->IsPlaying(1))
            unk48 = 0;
    }
    if (unk28 && !unk28->IsPlaying(1) && !unk48)
    {
        CutscenePlayer *player = actor->player;
        if (player->state == 5)
        {
            if (player->clock < stop && !player->seekMode)
            {
                float d = player->clock - start;
                unk48 = unk28->Start(0, true);
                float zero = 0.0f;
                if (d > zero)
                    unk28->SetPlaybackPositionMs((unsigned long long)(__int64)(d * 1000.0));
            }
        }
        else
        {
            unk48 = unk28->Start(0, true);
        }
    }
}
