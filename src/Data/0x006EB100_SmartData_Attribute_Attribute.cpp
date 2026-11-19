class JournalEntry;

namespace SmartData {
class PointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {
public:
    virtual ~ObserverNotification();
};

class IAttribute {
public:
    IAttribute(JournalEntry* const& v);
    virtual ~IAttribute();
};

template <class T, class L, class S, class N>
class Attribute : public IAttribute, public ObserverNotification {
public:
    Attribute(const T& value);
    virtual ~Attribute();
    int unk08;
    T unk0C;
};

inline IAttribute::IAttribute(JournalEntry* const& v)
{
    Attribute<JournalEntry*, PointerMemberLookup, InternalStorage, ObserverNotification>* self =
        (Attribute<JournalEntry*, PointerMemberLookup, InternalStorage, ObserverNotification>*)this;
    self->unk0C = v;
    self->unk08 = 0;
}
}

// FUNCTION: 0x006EB100
template <>
SmartData::Attribute<JournalEntry*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(JournalEntry* const& value) : IAttribute(value)
{
}
