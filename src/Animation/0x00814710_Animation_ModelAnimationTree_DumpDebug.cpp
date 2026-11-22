// Keep the verified string header's STL vector separate from AnimationTree's vector.
#define vector vcvector
#define wstring VerifiedWString
#include "ECBase/ECString.h"
#undef vector
#undef wstring
// The SDK and compiler disagree on the pointer types of these unused intrinsics.
#define _interlockedbittestandset animation_bittestandset
#define _interlockedbittestandreset animation_bittestandreset
#include "Animation/AnimationTree.h"  // verified class header (tools/adopt.py)

#undef _interlockedbittestandset
#undef _interlockedbittestandreset

// Preserve the out-of-line string calls used by this function while taking
// the string representation from the verified header.
namespace std {
class wstring : public VerifiedWString {
public:
    wchar_t gsBuffer[0];
    wstring();
    wstring(const wchar_t*);
    ~wstring();
    void* append(const std::wstring&);
    void* append(const wchar_t*);
};
}

namespace ECBase {
void __cdecl ECStringFormat(void* dest, unsigned short* format, ...);
template<class T> class ECDynArray {
public:
	void InsertAt(const T& value, unsigned int index);
	static T s_default;
};
}

class Stub { public: void* GetDword_0x0(); };

namespace Animation {


class ModelAnimationTree {
public:
	class Entry {
	public:
		int pad0[2];
		int tween;
		float weight;
		int unk10;
		int unk14;
		int unk18;
		int unk1C;
		float rate;
		float unk24;
		int unk28;
		unsigned short clipId;
		unsigned short playhead;
		unsigned short unk30;
		bool alive;

		float GetClipLength();
		unsigned short GetPlayhead();
	};

	__forceinline unsigned size() const { int b = entriesBegin; if (!b) return 0; return (entriesEnd-b)/0x34; }
	void DumpDebug(void* outLines);

	int pad0[5];
	int volatile entriesBegin;
	int volatile entriesEnd;
};
}

using namespace Animation;

// FUNCTION: 0x00814710
void ModelAnimationTree::DumpDebug(void* outLines)
{
	void* dc = outLines;
	std::wstring line;
	std::wstring nodes(L"     Nodes: | ");
	std::wstring fmt;
	bool hasNodes = false;
	struct { float w; volatile int off; } state;
	state.off = 0;
	unsigned int i = 0;
head:
	if (i >= size()) {
		goto done;
	}
	{
		Entry* e;
		if (i < size()) {
            e = (Entry*)(entriesBegin + state.off);
        } else {
            e = &ECBase::ECDynArray<Entry>::s_default;
        }
		state.w = e->weight;
		if (e->GetClipLength() < 0.0f) {
			if (state.w > 0.0f) {
			hasNodes = true;
			const wchar_t* name = (const wchar_t*)((AnimationTree*)((Stub*)((char*)this + 8))->GetDword_0x0())->GetNodeName(i);
			nodes.append(name);
			ECBase::ECString::Format(&fmt, (unsigned short*)L" %.4f | ", (double)state.w);
			nodes.append(fmt);
			i++; state.off += 0x34; goto head;
			}
		} else {
			if (e->alive) {
				((ECBase::ECString*)&line)->Assign(L"     ");
				if (state.w > 0.0f) {
					line.append(L"..........");
				}
				if (e->GetClipLength() > -1.0f) {
					const wchar_t* name = (const wchar_t*)((AnimationTree*)((Stub*)((char*)this + 8))->GetDword_0x0())->GetNodeName(i);
					line.append(name);
					line.append(L"");
					unsigned short ph = e->GetPlayhead();
					float pos = (float)ph / 65535.0;
					ECBase::ECString::Format(&fmt, (unsigned short*)L"   \tPos: %.2f   \tWt: %.4f", (double)pos, (double)state.w);
					line.append(fmt);
				}
				((std::vector<std::wstring>*)dc)->push_back(line);
			}
		}
		i = i + 1;
		state.off = state.off + 0x34;
		goto head;
	}
done:
	if (hasNodes) {
		((ECBase::ECDynArray<std::wstring>*)dc)->InsertAt(nodes, 0);
	}
}

