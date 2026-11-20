// Forwards a flag to the owner of the load task: when the flag is clear, signals the owner's wait condition with 3.
// Stand-in classes: the packet gives no class names; the layout is what the bytes read.

class FUN_009173F0_owner {
public:
    void FUN_009173F0(int value);
};

class GFxLoadTask {
public:
    char pad0[0x24];
    FUN_009173F0_owner* owner;
};

class GFxLoadChild {
public:
    void FUN_00917250();
};

class GFxLoadProcess {
public:
    char pad0[0x24];
    GFxLoadTask* task;
    GFxLoadChild* child;
    void FUN_0091F010(char p);
};

// FUNCTION: 0x0091F010
void GFxLoadProcess::FUN_0091F010(char p) {
    if (p != 0) {
        child->FUN_00917250();
    }
    if (task != 0 && p == 0) {
        FUN_009173F0_owner* o = task->owner;
        if (o != 0) {
            o->FUN_009173F0(3);
        }
    }
}
