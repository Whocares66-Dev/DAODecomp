namespace GraphicsStructures {

class PHYJointHandle {
public:
    virtual void Release(int flags);
};

class PHYToBlueprintBuilder {
public:
    void CancelJoint();
private:
    int pad0[10];
    PHYJointHandle* unk28;
    int unk2C;
};

}

// FUNCTION: 0x005AEEA0
void GraphicsStructures::PHYToBlueprintBuilder::CancelJoint()
{
    if (unk28 != 0) {
        unk28->Release(1);
        unk28 = 0;
    }
    unk2C = -1;
}
