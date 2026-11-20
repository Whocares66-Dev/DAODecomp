namespace OC3Ent { namespace Face { void FxFree(void*, unsigned); } }
namespace EC { namespace Cutscene { namespace Actor { class ActionJumpToCamera { public: ~ActionJumpToCamera(); }; } } }
struct Array { void* p; unsigned capacity, count; ~Array() { OC3Ent::Face::FxFree(p, capacity * 4); p = 0; count = 0; capacity = 0; } };
struct Data { Array a, b; EC::Cutscene::Actor::ActionJumpToCamera action; ~Data(); };
// Destroys the embedded action and two arrays.
// FUNCTION: 0x00A0F850
Data::~Data() {}
