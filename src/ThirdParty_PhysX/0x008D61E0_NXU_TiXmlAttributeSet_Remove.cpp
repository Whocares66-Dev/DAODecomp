namespace NXU {

class TiXmlAttribute {
public:
    int pad0[7];
    TiXmlAttribute* prev;
    TiXmlAttribute* next;
};

class TiXmlAttributeSet {
public:
    void Remove(TiXmlAttribute* attribute);
    TiXmlAttribute sentinel;
};

}

// FUNCTION: 0x008D61E0
void NXU::TiXmlAttributeSet::Remove(TiXmlAttribute* attribute)
{
    for (TiXmlAttribute* node = sentinel.next; node != &sentinel; node = node->next) {
        if (node == attribute) {
            node->prev->next = node->next;
            node->next->prev = node->prev;
            node->next = 0;
            node->prev = 0;
            return;
        }
    }
}
