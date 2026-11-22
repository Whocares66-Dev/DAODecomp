#pragma once

#include <windows.h>
void __cdecl operator_delete(void* p) throw();
struct NameBuf;
namespace std {
struct wstring {
    int _Alval;
    union { unsigned int _Buf[4]; wchar_t* _Ptr; } _Bx;
    unsigned int _Mysize, _Myres;
    wstring();
    wstring(const wchar_t* s);
    wstring(const wstring& s);
    ~wstring();
    wstring& operator=(const wstring& s);
    wstring& append(const wstring& s);
    wstring& append(const wchar_t* s);
    wstring substr(unsigned pos, unsigned n);
    wstring operator+(const wchar_t* rhs) const;
    wstring operator+(wchar_t c) const;
    wstring operator+(const wstring& o) const;
    const wchar_t* c_str() const { return _Myres >= 8 ? _Bx._Ptr : (const wchar_t*)_Bx._Buf; }
    bool empty() const { return _Mysize == 0; }
    NameBuf FUN_004C3AE0();
};
template<class T> struct vector {
    int pad[4];
    vector(unsigned count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    void push_back(const T& value);
};
template<class K, class V> struct map {
    void* find(void* outResult, void* key);
};
}
namespace ECBase {
class ECString {
public:
    __forceinline ECString() { ((std::wstring*)this)->std::wstring::wstring(); }
    __forceinline operator std::wstring&() { return *(std::wstring*)this; }
    int _Alval;
    wchar_t _Buf[8];
    unsigned int _Mysize, _Myres;
    bool operator==(void* other);
    bool operator==(unsigned short* text);
    bool operator==(const ECString& other);
    bool operator!=(const ECString* other);
    void ReplaceAll(ECString* from, ECString* to);
    int Find(const wchar_t* s, int pos);
    std::wstring Left(int n);
    void Assign(const char* s);
    void Assign(const wchar_t* s);
    __forceinline ECString(const wchar_t* s) { ((std::wstring*)this)->std::wstring::wstring(s); }
    __forceinline ECString(const std::wstring& s) { ((std::wstring*)this)->std::wstring::wstring(s); }
    ~ECString() { ((std::wstring*)this)->~wstring(); }
    static ECString __thiscall FromLong(long value, const wchar_t* format);
    static void Format(void* dest, const wchar_t* format, ...);
};
}
namespace EclipsePrivate {
class CMusicThemeContent {
public:
    virtual ~CMusicThemeContent() {}
    virtual bool SetTheme(const std::wstring& name, int delay);
    virtual bool SetTrack(std::wstring* name, bool p2, bool p3);
    virtual void Update(float dt, int mode);
    virtual void Restart();
    virtual void SetPaused(int paused);
    virtual void SetVolume(float volume);
    virtual bool SetMusicState(float value);
    virtual bool GetReturnToMainOnEnd();
    virtual void Stop(int unused);
    virtual bool IsPlaying(bool needChannels);
    virtual bool HasTrackEnded();
    virtual void GetDebugText(std::wstring* out);
    virtual bool GetCurrentTrackName(std::wstring* out);
};
}

namespace FMOD {
class EventParameter;
class ChannelGroup;
class Event {
public:
    static int __stdcall getState(void* event, unsigned* state);
static void __stdcall setPaused(void* self, bool paused);
static void __stdcall stop(void* self, bool immediate);
static int __stdcall setPaused(Event* ev, int paused);
static int __stdcall getVolume(void* event, float* volume);
static int __stdcall setVolume(void* event, float volume);
static int __stdcall getPitch(void* event, float* pitch, unsigned units);
static int __stdcall setPitch(void* event, float pitch, unsigned units);
static int __stdcall getParameter(Event* e, const char* name, EventParameter** out);
static int __stdcall getState(Event* ev, unsigned int* state);
static int __stdcall getPaused(Event* ev, bool* out);
static int __stdcall getChannelGroup(Event* ev, ChannelGroup** out);
};
}

namespace FMOD {
class Event;
}

namespace FMOD {
struct EventParameter {
    void __stdcall setValue(float v);
static int __stdcall getValue(EventParameter* p, float* out);
};
}

namespace FMOD {
class EventParameter;
}

namespace FMOD {
class ChannelGroup;
}

struct NameBuf;

struct NameBuf {
    int unk0;
    union {
        wchar_t buf[8];
        wchar_t* ptr;
    } u;
    unsigned int size;
    unsigned int cap;
    ~NameBuf() {
        if (cap >= 0x10)
            operator_delete(u.ptr);
    }
};

namespace FMOD {
class Sound;
}

namespace FMOD {
class SyncPoint;
}

namespace FMOD {
class Channel {
public:
    static int __stdcall getCurrentSound(Channel* self, Sound** out);
};
}

namespace FMOD {
class ChannelGroup {
public:
    static int __stdcall getNumChannels(ChannelGroup* self, int* out);
    static int __stdcall getChannel(ChannelGroup* self, int index, Channel** out);
    static int __stdcall getNumGroups(ChannelGroup* self, int* out);
    static int __stdcall getGroup(ChannelGroup* self, int index, ChannelGroup** out);
};
}

namespace FMOD {
class Sound {
public:
    static int __stdcall getNumSyncPoints(Sound* self, int* out);
    static int __stdcall getSyncPoint(Sound* self, int index, SyncPoint** out);
    static int __stdcall getSyncPointInfo(Sound* self, SyncPoint* point, char* name, int namelen, unsigned int* offset, int offsetType);
};
}

namespace EclipsePrivate {
class CMusicThemeContent_FMOD : public EclipsePrivate::CMusicThemeContent {
public:
    virtual ~CMusicThemeContent_FMOD();  // slot 0, 0x005C3E40
    virtual bool SetTheme(const std::wstring& name, int delay);  // override slot 1, matched, 0x005C0E20
    virtual bool SetTrack(std::wstring* name, bool p2, bool p3);  // override slot 2, matched, 0x005BFDF0
    virtual void Update(float dt, int mode);  /* override slot 3, not yet matched */
    virtual void Restart();  // override slot 4, matched, 0x005C4060
    virtual void SetPaused(int paused);  // override slot 5, matched, 0x005BFF20
    virtual void SetVolume(float volume);  // override slot 6, matched, 0x005BFFC0
    virtual bool SetMusicState(float value);  // override slot 7, matched, 0x005C0150
    virtual bool GetReturnToMainOnEnd();  // override slot 8, matched, 0x005C3A50
    virtual void Stop(int unused);  // override slot 9, matched, 0x005C1010
    virtual bool IsPlaying(bool needChannels);  // override slot 10, matched, 0x005C01B0
    virtual bool HasTrackEnded();  // override slot 11, matched, 0x005C0200
    virtual void GetDebugText(std::wstring* out);  // override slot 12, matched, 0x005C13A0
    virtual bool GetCurrentTrackName(std::wstring* out);  // override slot 13, matched, 0x005C3A60
    void StopAllEvents(bool param_1);
    void StopMusicEvent(void* event, bool immediate);
    void SetMusicEventVolume(void* event, float volume);
    void SetMusicEventPitch(void* event, float pitch);
    void SetPitch(float pitch);
    void SetMusicStateParameter(FMOD::Event* ev, float value);
    bool IsMusicEventPlaying(void* event, bool needChannels);
    bool HasProjectFileChanged();
    CMusicThemeContent_FMOD();
    void UpdateVolumeAndPitch(float param_1);
    bool CollectSyncPoints(FMOD::ChannelGroup* group);
    std::wstring unk04;  // +0x4 own, 4 files
    int unk20;  // +0x20 own, 4 files
    int unk24;  // +0x24 own, 4 files
    int unk28;  // +0x28 own, 4 files
    FMOD::Event* unk2C;
    FMOD::Event* unk30;
    FMOD::Event* unk34;
    FMOD::Event* unk38;
    FMOD::Event* unk3C;
    FMOD::Event* unk40;
    FMOD::Event* unk44;  // +0x44 own, 3 files; also: int unk44 (own, 3 files), void* unk44 (own, 2 files)
    FMOD::Event* unk48;  // +0x48 own, 3 files; also: int unk48 (own, 3 files), void* unk48 (own, 1 files)
    std::wstring unk4C;  // +0x4C own, 6 files; overlapped by weaker: int unk60 +0x60
    std::wstring unk68;  // +0x68 own, 6 files
    std::wstring unk84;  // +0x84 own, 4 files
    std::wstring unkA0;  // +0xA0 own, 6 files; also: ECBase::ECString unkA0 (own, 1 files)
    std::wstring unkBC;  // +0xBC own, 5 files
    std::wstring unkD8;  // +0xD8 own, 6 files; also: ECBase::ECString unkD8 (own, 2 files)
    std::wstring unkF4;  // +0xF4 own, 6 files
    float unk110;  // +0x110 own, 4 files
    float unk114;  // +0x114 own, 4 files
    float unk118;  // +0x118 own, 4 files
    float unk11C;  // +0x11C own, 4 files
    int unk120;  // +0x120 own, 8 files
    float unk124;  // +0x124 own, 4 files; also: int unk124 (own, 3 files)
    int unk128;  // +0x128 own, 11 files
    char pad_012C[0xC];  // +0x12C unproven
    float unk138;  // +0x138 own, 4 files
    int unk13C;  // +0x13C own, 3 files
    int unk140;  // +0x140 own, 3 files
    int unk144;  // +0x144 own, 3 files
    int unk148;  // +0x148 own, 3 files
    std::vector<void*> unk14C;  // +0x14C own, 2 files; also: std::vector<int> unk14C (own, 1 files)
    bool unk15C;  // +0x15C own, 3 files; also: bool unk15C (own, 1 files)
    unsigned char unk15D;  // +0x15D own, 4 files
};
}
