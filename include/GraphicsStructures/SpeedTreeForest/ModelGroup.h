#pragma once

namespace std {
template<class T>
struct vector {
    int pad[4];
    vector(unsigned int n = 0);
    ~vector() throw();
};
}

namespace GraphicsStructures {
namespace SpeedTreeForest {
class ModelGroup {
public:
    ModelGroup();
    void* model;  // +0x0 own, 1 files; also: int unk0 (used, 1 files), ? unk0 (used, 1 files)
    std::vector<unsigned int> instances;  // +0x4 own, 1 files; also: ECBase::ECDynArray<ECBase::Elem*> instances (used, 1 files), ? members (used, 1 files), std::vector<SpeedTreeInstance*> instances (structs.csv, 1 files); overlapped by weaker: ECBase::ECDynArray<SpeedTreeInstance*> instances +0x8
    std::vector<unsigned int> pendingInstances;  // +0x14 own, 1 files; also: std::vector<SpeedTreeInstance*> pendingInstances (structs.csv, 1 files)
    std::vector<unsigned int> thirdList;  // +0x24 own, 1 files; also: std::vector<SpeedTreeInstance*> thirdList (structs.csv, 1 files)
    unsigned char anyVisible;  // +0x34 own, 1 files
    char pad_0035[0x3];  // +0x35 to the end, unproven
};
}
}
