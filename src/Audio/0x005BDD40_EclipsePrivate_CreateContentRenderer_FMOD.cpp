namespace EclipsePrivate {
class CContentRenderer_FMOD {
public:
    CContentRenderer_FMOD();
    int pad0[40];
};

void* CreateContentRenderer_FMOD(void);
}

// FUNCTION: 0x005BDD40
void* EclipsePrivate::CreateContentRenderer_FMOD(void)
{
    return new CContentRenderer_FMOD();
}
