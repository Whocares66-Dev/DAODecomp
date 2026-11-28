// Isolate auxiliary declarations supplied by the independently verified
// headers.
#define _interlockedbittestandset sdk_interlockedbittestandset
#define _interlockedbittestandreset sdk_interlockedbittestandreset
#include "ECBase/ECString.h"
#include <vector>
#undef __forceinline
#undef _interlockedbittestandreset
#undef _interlockedbittestandset
#include "Gff4/TemplateView.h"
#include "Math/VectorUA4f.h"
#include "Renderer/FBFloat32Resource.h"
#undef FindResource
// The caller uses an SSE-aligned return temporary.
#define struct struct __declspec(align(16))
#include "Gff4/ValueRef.h"
#undef struct
#include "Gff4/StructReader.h"
#include "Gff4/ListReader.h"

namespace Renderer
{
class FrameBufferEffect;
}
namespace std
{
template <> class vector<Renderer::FrameBufferEffect *, allocator<Renderer::FrameBufferEffect *> >
{
  public:
    int unk0;
    Renderer::FrameBufferEffect **first;
    Renderer::FrameBufferEffect **last;
    Renderer::FrameBufferEffect **end;
    vector(unsigned int n);
    void _Tidy() throw();
    ~vector()
    {
        _Tidy();
    }
    static Renderer::FrameBufferEffect *s_default;
};
} // namespace std
namespace ECBase
{
template <class T> class ECDynArray : public std::vector<T>
{
  public:
    ECDynArray(unsigned int n) : std::vector<T>(n)
    {
    }
    void RemoveAt(unsigned int index);
    void DeleteAll(bool deleteElements);
    __forceinline T &At(unsigned int i)
    {
        unsigned int n = first ? (unsigned int)(last - first) : 0;
        if (i < n)
            return first[i];
        return s_default;
    }
    __forceinline T &operator[](unsigned int i)
    {
        if (!first || i >= (unsigned int)(last - first))
            return s_default;
        return first[i];
    }
};
} // namespace ECBase

__forceinline void *operator new(size_t, char *p) throw()
{
    return p;
}

// Keep string lifetimes in inline storage so the original GS-protected stack
// layout is retained.
class EffectString
{
    char storage[sizeof(ECBase::ECString)];

  public:
    __forceinline EffectString(const wchar_t *s)
    {
        new (storage) ECBase::ECString(s);
    }
    __forceinline EffectString()
    {
        new (storage) ECBase::ECString;
    }
    ~EffectString()
    {
        ((ECBase::ECString *)storage)->~ECString();
    }
    __forceinline ECBase::ECString &text()
    {
        return *(ECBase::ECString *)storage;
    }
    __forceinline unsigned size()
    {
        return ((ECBase::ECString *)storage)->size();
    }
};

namespace Renderer
{
class FrameBufferEffect
{
  public:
    int pad0[2];
    ECBase::ECString name;
    __forceinline ECBase::ECString &GetName()
    {
        return name;
    }
    FBFloat32Resource *FindResource(ECBase::ECString *name);
};

int __cdecl LoadFrameBufferEffects(void *fileName, void *effectsOut);
FrameBufferEffect *__cdecl LoadFBEffectFromGFF(Gff4::StructReader *reader);
} // namespace Renderer

// FUNCTION: 0x00457DF0
Renderer::FrameBufferEffect *__cdecl Renderer::LoadFBEffectFromGFF(Gff4::StructReader *reader)
{
    Renderer::FrameBufferEffect *local120 = 0;
    unsigned int local124 = 0;
    unsigned int local108;
    unsigned int local_e4;
    unsigned int local_e8;
    unsigned int local_f4[4];
    __declspec(align(16)) float local_d0[4];
    Gff4::TemplateView local_c0;
    float local_b0[6];
    Gff4::TemplateView local_98;
    Gff4::TemplateView local_88;

    void *field0 = ((Gff4::TemplateView *)reader->GetTemplateView(&local_98))->FindFieldById(0x1590);
    wchar_t *s0 = (wchar_t *)reader->ReadStringPtr(field0, &local124);
    EffectString local40(s0);
    local124 = 0;
    void *field1 = ((Gff4::TemplateView *)reader->GetTemplateView(local_d0))->FindFieldById(0x1591);
    wchar_t *s1 = (wchar_t *)reader->ReadStringPtr(field1, &local124);
    EffectString local5c(s1);

    if (local40.size() != 0 && local5c.size() != 0)
    {
        ECBase::ECDynArray<Renderer::FrameBufferEffect *> local118(0);
        if (Renderer::LoadFrameBufferEffects(&local40, &local118) != 0)
        {
            unsigned int count = local118.first == 0 ? 0 : (local118.last - local118.first);
            unsigned int i = 0;
            if (count > 0)
            {
                for (; i < count; i = i + 1)
                {
                    if (local5c.text().EqualsNoCase(&local118[i]->GetName()) == true)
                    {
                        local120 = local118.At(i);
                        local118.RemoveAt(i);
                        break;
                    }
                }
            }
            local118.DeleteAll(false);
            if (local120 != 0)
            {
                EffectString local78;
                void *field = ((Gff4::TemplateView *)reader->GetTemplateView(&local_f4))->FindFieldById(0x1592);
                Gff4::ListReader local_e0;
                reader->ReadList(&local_e0, field);
                unsigned int nelem = local_e0.base != 0 ? *(unsigned int *)local_e0.base : 0;
                local124 = 0;
                if (nelem > 0)
                {
                    local108 = 0;
                    do
                    {
                        Gff4::StructReader local_104;
                        new ((char *)&local_104) Gff4::StructReader(local_e0.GetStructElement(local124));
                        field = ((Gff4::TemplateView *)local_104.GetTemplateView(&local_88))->FindFieldById(0x1593);
                        wchar_t *s = (wchar_t *)local_104.ReadStringPtr(field, &local108);
                        local78.text().Assign(s);
                        Renderer::FBFloat32Resource *r =
                            (Renderer::FBFloat32Resource *)local120->FindResource(&local78.text());
                        if (r != 0)
                        {
                            field = ((Gff4::TemplateView *)local_104.GetTemplateView(&local_c0))->FindFieldById(0x1594);
                            unsigned int *tw = local_104.GetFieldTypeWord(&local_e4, (Gff4::Field *)field);
                            local_e8 = *tw;
                            unsigned int raw = local_104.GetFieldRawDword((Gff4::Field *)field);
                            Gff4::ImageHeader *image = local_104.image;
                            unsigned int imageSize = local_104.imageSize;
                            local_f4[2] = raw;
                            int kind = r->kind;
                            local_f4[0] = (unsigned int)image;
                            local_f4[1] = imageSize;
                            local_f4[3] = local_e8;
                            switch (kind)
                            {
                            case 3: {
                                r->SetValue(((Gff4::ValueRef *)local_f4)->ReadFloat());
                                break;
                            }
                            case 4: {
                                ((Math::VectorUA4f *)local_d0)
                                    ->Math::VectorUA4f::VectorUA4f(
                                        (const Math::VectorUA4f &)((Gff4::ValueRef *)local_f4)->ReadVector4());
                                ((Math::VectorUA4f *)((char *)r + 0x2c))
                                    ->Math::VectorUA4f::VectorUA4f((const void *)local_d0);
                                break;
                            }
                            }
                        }
                        local124 = local124 + 1;
                    } while (local124 < nelem);
                }
            }
        }
    }
    return local120;
}
