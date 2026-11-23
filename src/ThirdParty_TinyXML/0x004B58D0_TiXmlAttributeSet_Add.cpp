class TiXmlAttribute {
public:
    char pad0[0x1c];
    TiXmlAttribute* prev;
    TiXmlAttribute* next;
};

class TiXmlAttributeSet {
public:
    TiXmlAttribute sentinel;
    void Add(TiXmlAttribute* addMe);
};

// FUNCTION: 0x004B58D0
void TiXmlAttributeSet::Add(TiXmlAttribute* addMe)
{
    addMe->next = &sentinel;
    addMe->prev = sentinel.prev;
    sentinel.prev->next = addMe;
    sentinel.prev = addMe;
}
