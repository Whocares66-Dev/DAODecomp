class GWaitable { public: int unk4[4]; GWaitable(bool); virtual ~GWaitable(); };
class GAcquireInterface { public: virtual ~GAcquireInterface() {} virtual bool TryAcquire(); virtual bool TryAcquire(int); virtual bool TryAcquireCommit(); virtual void TryAcquireCancel(); };
class GMutex { public: int unk0[6]; GMutex(bool, bool) throw(); virtual ~GMutex() throw(); };
class GWaitCondition { public: int unk0[2]; GWaitCondition() throw(); virtual ~GWaitCondition() throw(); };
class GEvent : public GWaitable, public GAcquireInterface { public: int pad18[1]; GMutex mutex; GWaitCondition waitCondition; GEvent(bool, bool); virtual ~GEvent(); virtual bool TryAcquire(); virtual bool TryAcquire(int); virtual bool TryAcquireCommit(); };
// FUNCTION: 0x00417710
GEvent::GEvent(bool a, bool b) : GWaitable(b), mutex(true, false), waitCondition() { *((volatile unsigned char*)this + 0x18) = a; *((volatile unsigned char*)this + 0x19) = 0; }
