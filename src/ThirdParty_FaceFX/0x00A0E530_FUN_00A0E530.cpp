namespace OC3Ent {
namespace Face {
class FxObject {
public:
  int unk0[3];
  FxObject(const FxObject &);
  ~FxObject();
};
class FxName {
public:
  FxName();
  ~FxName();
};
class FxNamedObject : public FxObject {
public:
  FxName name;
  FxNamedObject(const FxNamedObject &);
  ~FxNamedObject();
};
} // namespace Face
} // namespace OC3Ent
// Copies the base object and initializes its name.
// FUNCTION: 0x00A0E530
OC3Ent::Face::FxNamedObject::FxNamedObject(const FxNamedObject &other)
    : FxObject(other) {}
