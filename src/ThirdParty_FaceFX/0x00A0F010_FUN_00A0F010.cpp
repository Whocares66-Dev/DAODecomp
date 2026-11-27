// best attempt, score 8 (0 = match), GPT-6.1 Terra (Codex): Score 8, zero
// differing bytes; checker falsely rejects compiler-generated EH handler and
// funcinfo at 0x00AC8748 and 0x00BE3F8C because names_agree interprets
// FUN_00A0F010 embedded in their symbols as their own address. Direct temporary
// and reloading the owner matched all instructions. Tool name-check bug
// prevents MATCH.
namespace OC3Ent {
namespace Face {
struct FxNamedObject {
  int data[4];
  FxNamedObject(const FxNamedObject &);
  ~FxNamedObject();
};
} // namespace Face
} // namespace OC3Ent
struct EntryList {
  void *entries;
  int pad;
  unsigned count;
  int FUN_00A0E9D0(const OC3Ent::Face::FxNamedObject *);
  void FUN_00A0EB00(const OC3Ent::Face::FxNamedObject &);
};
// Finds an object or appends a copy and returns its index.
// FUNCTION: 0x00A0F010
int __fastcall FUN_00A0F010(void *self, void *,
                            const OC3Ent::Face::FxNamedObject *object) {
  int result = -1;
  if (object) {

    result = ((EntryList *)(*(char **)((char *)self + 0x28) + 0x18))
                 ->FUN_00A0E9D0(object);
    if (result == -1) {
      ((EntryList *)(*(char **)((char *)self + 0x28) + 0x18))
          ->FUN_00A0EB00(OC3Ent::Face::FxNamedObject(*object));
      result =
          ((EntryList *)(*(char **)((char *)self + 0x28) + 0x18))->count - 1;
    }
  }
  return result;
}
