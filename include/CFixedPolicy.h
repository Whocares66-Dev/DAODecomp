#pragma once

class ILayoutPolicy {
public:
    virtual ~ILayoutPolicy() {}
    virtual void Decide(void* layout, void* viewer, void* chunk, int* outState) = 0;
    int unk4;
};

class CFixedPolicy : public ILayoutPolicy {
public:
    virtual void Decide(void* layout, void* viewer, void* chunk, int* outState);
    int unk8;
};
