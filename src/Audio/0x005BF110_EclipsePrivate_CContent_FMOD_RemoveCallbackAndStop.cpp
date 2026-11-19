namespace EclipsePrivate {
class CContent {
public:
    virtual ~CContent();
    virtual void LoadEvent();
    virtual bool EnsureEventLoaded();
    virtual void Play();
    virtual void IsPlaying();
    virtual void IsValid();
    virtual void IsReady();
    virtual void FreeEvent();
    virtual bool Pause();
    virtual bool Resume();
    virtual void SetPlaybackPositionMs();
    virtual void GetPlaybackPositionMs();
    virtual void GetPositionMs();
    virtual void GetLengthMs();
    virtual bool GetInfo(float* audibility, int* numInstances, int* instancesActive);
    virtual void vf3C();
    virtual void Stop(bool flag);
};

class CContent_FMOD : public CContent {
public:
    int pad0[4];
    float directOcclusion;
    float reverbOcclusion;
    void SetCallback(bool flag);
    void RemoveCallbackAndStop();
};
}

// FUNCTION: 0x005BF110
void EclipsePrivate::CContent_FMOD::RemoveCallbackAndStop()
{
    SetCallback(false);
    Stop(false);
}
