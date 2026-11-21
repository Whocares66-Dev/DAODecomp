#pragma once

class ItemIterator;

class ItemContainer {
public:
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30();
    virtual void unk34();
    virtual void unk38();
    virtual void unk3C();
    virtual void unk40();
    virtual void unk44();
    virtual void unk48();
    virtual void unk4C();
    virtual void unk50();
    virtual void unk54();
    virtual void unk58();
    virtual ItemIterator* CreateIterator();
};

class ItemIterator {
public:
    virtual ~ItemIterator();
};

class ItemIteratorHandle {
public:
    ItemIteratorHandle(ItemContainer* container);
    ~ItemIteratorHandle();
    ItemIterator* handle;  // +0x0 own, 5 files; also: void* handle (own, 3 files), ItemIterator* iterator (used, 2 files), ItemIterator* cursor (used, 1 files)
};

