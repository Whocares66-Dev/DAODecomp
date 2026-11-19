// best attempt, score 4 (0 = match), Claude Haiku 5.5: Score 4: 0 bytes differ; only the data reference name is wrong. The static is a function-local static (mangled ?1??SetPitchLockForView...), and the checker wants CameraControllerExplore::SetPitchLockForView::s_pitchLockByView. C++ cannot declare that name: a nested struct SetPitchLockForView clashes with the method of the same name, and a namespace of that name clashes with the class. NAME: 0x0076EA90 CameraControllerExplore::SetPitchLockForView::s_pitchLockByView cannot be declared truthfully as a plain C++ name; the library's scoped name may need a different form (e.g. a data-symbol entry with the function-static mangling).
class CameraControllerExplore {
public:
    void SetPitchLockForView();
    int pad0[0x5C / 4];
    int pitchLock;
    int pad1[(0x90 - 0x60) / 4];
    int tacticalViewFlag;
};

// FUNCTION: 0x0076EA90
void CameraControllerExplore::SetPitchLockForView()
{
    static const int s_pitchLockByView[2] = { 0, 1 };
    pitchLock = s_pitchLockByView[tacticalViewFlag];
}
