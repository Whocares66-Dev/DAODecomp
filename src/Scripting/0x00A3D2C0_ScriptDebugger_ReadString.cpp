// best attempt, score 4 (0 = match), GPT-6.2 Astra (Codex): NAME: 0x004C42B0 ECBase::ECString::Assign(const char*,unsigned int) cannot be right because the caller constructs a temporary ECBase::ECString on fresh stack storage and registers its cleanup only after this call. The callee initializes the empty wide-string fields at +0x18, +0x14 and +4 without reading or releasing old contents, then returns this. ECBase::ECString::ECString(const char*, unsigned int) reproduces all 176 bytes and the EH handler. Score 4, sole issue the callee name at relocation +0x6D. Direct char-buffer indexing via *pos and masking the three low bytes matched the decoder. Calling Assign on an existing temporary registered cleanup too early.
namespace std {
class wstring {
public:
    int pad[7];
    ~wstring();
    wstring& operator=(const wstring& s);
};
}

namespace ECBase {
class ECString : public std::wstring {
public:
    ECString(const char* data, unsigned length);
};
}

class ScriptOwner;

class ScriptDebugger {
public:
    int ReadString(int* pos, std::wstring* out);
private:
    ScriptOwner* owner;
    int unk04;
    char* buf08;
};

// FUNCTION: 0x00A3D2C0
int ScriptDebugger::ReadString(int* pos, std::wstring* out)
{
    int result = 0;
    if (buf08[*pos] == 's') {
        unsigned length = static_cast<unsigned>(buf08[*pos + 1]);
        length = (length << 8) + (buf08[*pos + 2] & 0xff);
        length = (length << 8) + (buf08[*pos + 3] & 0xff);
        length = (length << 8) + (buf08[*pos + 4] & 0xff);
        *pos += 5;
        *out = ECBase::ECString(buf08 + *pos, length);
        *pos += length;
        result = 1;
    }
    return result;
}
