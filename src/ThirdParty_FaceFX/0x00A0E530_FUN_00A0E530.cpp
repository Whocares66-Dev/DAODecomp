namespace OC3Ent
{
namespace Face
{
void __cdecl FxFree(void *, unsigned int);
class FxObject
{
  public:
    int unk0[3];
    FxObject(const FxObject &);
    ~FxObject();
};
class FxName
{
  public:
    FxName();
    ~FxName();
};
class FxNamedObject : public FxObject
{
  public:
    FxName name;
    FxNamedObject(const FxNamedObject &);
    ~FxNamedObject();
};
} // namespace Face
} // namespace OC3Ent
// The exe's unwind action for this base is 0x00A157E0 (FxArray<char>::~FxArray):
// free the block, zero the three words.
OC3Ent::Face::FxObject::~FxObject()
{
    FxFree(reinterpret_cast<void *>(unk0[0]), unk0[1]);
    unk0[0] = 0;
    unk0[2] = 0;
    unk0[1] = 0;
}
// Copies the base object and initializes its name.
// FUNCTION: 0x00A0E530
OC3Ent::Face::FxNamedObject::FxNamedObject(const FxNamedObject &other) : FxObject(other)
{
}
