// Candidate for 0x00810DA0 Animation::AnimSceneManagerDefault::WaitUpdate. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Multithreading {
class TaskGroup {
public:
    void Wait();
};
}

namespace Animation {
class AnimSceneManagerDefault {
public:
    void WaitUpdate();
private:
    int pad0[3];
    Multithreading::TaskGroup AnimSceneManagerDefault_data;
};
}

// FUNCTION: 0x00810DA0
void Animation::AnimSceneManagerDefault::WaitUpdate()
{
    AnimSceneManagerDefault_data.Wait();
}
