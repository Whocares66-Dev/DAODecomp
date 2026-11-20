// Candidate for 0x0062AC60 std::_Copy_opt<SmartData::Attribute<AbilityInstance*,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>*,SmartData::Attribute<AbilityInstance*,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>*>. Check: python tools/daocheck.py <this file>
// A standard-library function: see AGENTS.md, "Standard-library functions". Include the real
// header, declare the element type, instantiate, and keep the name after the address below.

#include <vector>
#include <memory>
#include <algorithm>

// Element: a vptr at +0, then two non-virtual bases at +4 and +0xC. Assigning copies the
// word at +0xC (through a pointer to the second base, whose conversion carries a null check)
// and then the word at +8 (the first base's second field).
struct AttrBaseA { int a0; int a1; };
struct AttrBaseB { int b0; };
struct AbilityAttribute : AttrBaseA, AttrBaseB {
    virtual ~AbilityAttribute() {}
    AbilityAttribute& operator=(const AbilityAttribute& o) {
        this->b0 = ((const AttrBaseB*)&o)->b0;
        this->a1 = ((const AttrBaseA*)&o)->a1;
        return *this;
    }
};

// FUNCTION: 0x0062AC60 std::_Copy_opt
template AbilityAttribute* std::_Copy_opt(AbilityAttribute*, AbilityAttribute*, AbilityAttribute*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
