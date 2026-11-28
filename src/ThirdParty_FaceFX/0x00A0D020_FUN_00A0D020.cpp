struct FaceText
{
    char *data;
    unsigned capacity, length;
    FaceText(const FaceText &);
    ~FaceText();
};
struct FaceFXRefEntry;
struct FaceFXRefArray
{
    FaceFXRefEntry *data;
    unsigned capacity, size;
    FaceFXRefArray(const FaceFXRefArray &);
    ~FaceFXRefArray();
};
namespace OC3Ent
{
namespace Face
{
class FxAnimCurve;
template <class T> class FxArray
{
    T *data;
    unsigned capacity, size;

  public:
    FxArray(const FxArray &);
    ~FxArray();
};
class FxNamedObject
{
  public:
    virtual ~FxNamedObject();
    int unk4;
    FxNamedObject(int);
};
// RTTI identifies the secondary base at +8 as FxDataContainer.
class FxDataContainer
{
  public:
    void *unk0;
    FxDataContainer(const FxDataContainer *);
};
class FxAnim : public FxNamedObject, public FxDataContainer
{
  public:
    FxArray<FxAnimCurve> curves;
    float unk18, unk1C, unk20, unk24;
    FaceFXRefArray refs;
    FaceText text1, text2;
    int unk4C, unk50;
    FxAnim(const FxAnim *);
    virtual ~FxAnim();
};
} // namespace Face
} // namespace OC3Ent
// Copies an animation, including its base data, arrays, and text buffers.
// FUNCTION: 0x00A0D020
OC3Ent::Face::FxAnim::FxAnim(const FxAnim *src)
    : FxNamedObject((int)src), FxDataContainer(src ? (const FxDataContainer *)src : 0), curves(src->curves),
      unk18(src->unk18), unk1C(src->unk1C), unk20(src->unk20), unk24(src->unk24), refs(src->refs), text1(src->text1),
      text2(src->text2), unk4C(src->unk4C), unk50(src->unk50)
{
}
