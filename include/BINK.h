#pragma once

// The Bink handle's fields these functions read (binkw32's BINK).
struct BINK
{
    unsigned width;        // +0x0
    unsigned height;       // +0x4
    unsigned frames;       // +0x8
    unsigned frameNum;     // +0xC
    unsigned lastFrameNum; // +0x10
    unsigned frameRate;    // +0x14
    unsigned frameRateDiv; // +0x18
    char pad1C[0xD0 - 0x1C];
    int soundTrackCount; // +0xD0
    char padD4[0x250 - 0xD4];
    int *soundTrackIds; // +0x250
};

// Layout written by BinkGetFrameBuffersInfo and read by the plane texture helpers.
struct BINKPLANE
{
    int Allocate;
    void *Buffer;
    unsigned BufferPitch;
};

struct BINKFRAMEPLANESET
{
    BINKPLANE YPlane;
    BINKPLANE cRPlane;
    BINKPLANE cBPlane;
    BINKPLANE APlane;
};

enum
{
    BINKMAXFRAMEBUFFERS = 2
};

struct BINKFRAMEBUFFERS
{
    int TotalFrames;
    unsigned YABufferWidth;
    unsigned YABufferHeight;
    unsigned cRcBBufferWidth;
    unsigned cRcBBufferHeight;
    unsigned FrameNum;
    BINKFRAMEPLANESET Frames[BINKMAXFRAMEBUFFERS];
};

// BinkGetSummary fills 0x7C bytes. OnDeviceReset reads the played frame count at +0x24.
struct BINKSUMMARY
{
    unsigned Width, Height;
    unsigned TotalTime;
    unsigned FileFrameRate, FileFrameRateDiv;
    unsigned FrameRate, FrameRateDiv;
    unsigned TotalOpenTime;
    unsigned TotalFrames, TotalPlayedFrames;
    unsigned SkippedFrames, SkippedBlits, SoundSkips;
    unsigned TotalBlitTime, TotalReadTime;
    unsigned TotalVideoDecompTime, TotalAudioDecompTime;
    unsigned TotalIdleReadTime, TotalBackReadTime, TotalReadSpeed;
    unsigned SlowestFrameTime, Slowest2FrameTime;
    unsigned SlowestFrameNum, Slowest2FrameNum;
    unsigned AverageDataRate, AverageFrameSize;
    unsigned HighestMemAmount, TotalIOMemory, HighestIOUsed;
    unsigned Highest1SecRate, Highest1SecFrame;
};

enum
{
    BINKNOFRAMEBUFFERS = 0x400,
    BINKGETKEYNEXT = 1,
    BINKGETKEYCLOSEST = 2,
    BINKGETKEYNOTEQUAL = 0x80,
    BINKGOTOQUICKSOUND = 2
};

struct BINKSND;
typedef int(__stdcall *BINKSNDOPEN)(BINKSND *sound, unsigned frequency, int bits, int channels, unsigned flags,
                                    BINK *bink);
typedef BINKSNDOPEN(__stdcall *BINKSNDSYSOPEN)(unsigned int param);

extern "C"
{
    __declspec(dllimport) BINK *__stdcall BinkOpen(const char *name, unsigned flags);
    __declspec(dllimport) void __stdcall BinkClose(BINK *bink);
    __declspec(dllimport) BINKSNDOPEN __stdcall BinkOpenDirectSound(unsigned int param);
    __declspec(dllimport) int __stdcall BinkSetSoundSystem(BINKSNDSYSOPEN open, void *param);
    __declspec(dllimport) void __stdcall BinkSetVolume(BINK *bink, unsigned track, int volume);
    __declspec(dllimport) void __stdcall BinkGetFrameBuffersInfo(BINK *bink, BINKFRAMEBUFFERS *info);
    __declspec(dllimport) void __stdcall BinkRegisterFrameBuffers(BINK *bink, BINKFRAMEBUFFERS *buffers);
    __declspec(dllimport) void __stdcall BinkGetSummary(BINK *bink, BINKSUMMARY *summary);
    __declspec(dllimport) unsigned __stdcall BinkGetKeyFrame(BINK *bink, unsigned frame, int flags);
    __declspec(dllimport) void __stdcall BinkGoto(BINK *bink, unsigned frame, int flags);
    __declspec(dllimport) int __stdcall BinkPause(BINK *bink, int pause);
    __declspec(dllimport) int __stdcall BinkWait(BINK *bink);
    __declspec(dllimport) int __stdcall BinkDoFrame(BINK *bink);
    __declspec(dllimport) int __stdcall BinkShouldSkip(BINK *bink);
    __declspec(dllimport) void __stdcall BinkNextFrame(BINK *bink);
}
