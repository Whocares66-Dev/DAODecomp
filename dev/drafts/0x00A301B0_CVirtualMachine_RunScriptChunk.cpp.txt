#include <xmmintrin.h>
#include "CVirtualMachine.h"
#include "CVirtualMachineCmdImplementer.h"
#include "ScriptDebugger.h"
#include "Math/Vector3f.h"

namespace Clock { unsigned __int64 __cdecl Microseconds(); }

__declspec(noinline) int CVirtualMachineStack::GetDword_0x0() { return sp; }

// big-endian operands of the compiled script
static __forceinline int ReadInt(const char* p, int at)
{
    return (((((p[at] << 8) + (unsigned char)p[at + 1]) << 8) + (unsigned char)p[at + 2]) << 8) + (unsigned char)p[at + 3];
}

static __forceinline short ReadWord(const char* p, int at)
{
    return (short)((p[at] << 8) + (unsigned char)p[at + 1]);
}

// FUNCTION: 0x00A301B0
int CVirtualMachine::RunScriptChunk(int* pc, void* codeBytes, int codeSize, int* extra)
{
    const char* code = (const char*)codeBytes;

    int startLine = 0;
    int startDepth = 0;
    if (extra != 0 && extra[4] != 0 && (extra[0] == 1 || extra[1] == 1)) {
        startLine = ((ScriptDebugger*)extra[4])->FindLine(*pc, 0);
        startDepth = returnDepth;
    }
    for (;;) {
        int cur = *pc;
        if (cur == -1) {
            return 0;
        }
        if (extra != 0 && (extra[0] == 1 || extra[1] == 1)) {
            int line = ((ScriptDebugger*)extra[4])->FindLine(cur, 1);
            if (line != -1 && startLine != line && (extra[0] == 1 || (extra[1] == 1 && returnDepth <= startDepth))) {
                return 0;
            }
        }
        if (*pc + 1 >= codeSize) {
            return -0x286;
        }
        instructionCount = instructionCount + 1;
        if (instructionCount >= 0x20000) {
            return -0x278;
        }
        int opcode = code[*pc];
        int aux = code[*pc + 1];
        if (profiling != 0) {
            Clock::Microseconds();
        }
        switch (opcode) {
        case 4:
            if (aux == 3) {
                if (!StackPushInteger(ReadInt(code + *pc, 2))) {
                    return -0x27e;
                }
                *pc += 6;
                continue;
            }
            if (aux == 6) {
                int v = ReadInt(code + *pc, 2);
                int obj = -1;
                if (v == 1) {
                    obj = -1;
                } else if (v == 0 && selfValid[nestingLevel] == 1) {
                    obj = selfId[nestingLevel];
                }
                if (!StackPushObject(obj)) {
                    return -0x27e;
                }
                *pc += 6;
                continue;
            }
            if (aux == 4) {
                int bits = ReadInt(code + *pc, 2);
                if (!StackPushFloat(*(float*)&bits)) {
                    return -0x27e;
                }
                *pc += 6;
                continue;
            }
            if (aux == 5 || aux == 0x60) {
                int len = ReadWord(code + *pc, 2);
                stringScratch.reserve(len + 1);
                if (stringScratch.Count() < (unsigned int)(len + 1)) {
                    stringScratch.resize(len + 1);
                }
                for (int i = 0; i < len; i++) {
                    *(char*)stringScratch.At(i) = code[*pc + 4 + i];
                }
                *(char*)stringScratch.At(len) = 0;
                const ECBase::ECString& text = ECBase::ECString((const char*)stringScratch.At(0));
                int ok;
                if (aux == 5) {
                    ok = StackPushString((ECBase::ECString*)&text);
                } else {
                    ok = StackPushResource((ECBase::ECString*)&text);
                }
                if (!ok) {
                    return -0x27e;
                }
                *pc += len + 4;
                continue;
            }
            break;
        case 0x1b:
            stack.Truncate(stack.sp - (-ReadInt(code + *pc, 2) >> 2));
            *pc += 6;
            continue;
        case 1:
        case 0x26: {
            int offset = ReadInt(code + *pc, 2);
            short count = ReadWord(code + *pc, 6);
            int dest = 0;
            if (opcode == 1) {
                dest = stack.sp - (-offset >> 2);
            } else if (opcode == 0x26) {
                dest = stack.bp - (-offset >> 2);
            }
            count = count >> 2;
            if (dest < 0) {
                return -0x27f;
            }
            for (int i = 0; i < count; i++) {
                stack.CopyCell(stack.sp - count + i, dest + i);
            }
            *pc += 8;
            continue;
        }
        case 0x30:
        case 0x31: {
            int offset = ReadInt(code + *pc, 2);
            short count = ReadWord(code + *pc, 6);
            int dest = 0;
            if (opcode == 0x30) {
                dest = stack.sp - (-offset >> 2);
            } else if (opcode == 0x31) {
                dest = stack.bp - (-offset >> 2);
            }
            count = count >> 2;
            unsigned int element;
            if (dest < 0 || stack.tags[stack.sp - 1] != 3 || !StackPopInteger((int*)&element)) {
                return -0x27f;
            }
            if (!stack.WriteArrayElement(stack.sp - count, dest, element, count)) {
                return -0x277;
            }
            *pc += 8;
            continue;
        }
        case 2:
            if (aux == 3) {
                if (!StackPushInteger(0)) {
                    return -0x27e;
                }
            } else if (aux == 4) {
                if (!StackPushFloat(0.0f)) {
                    return -0x27e;
                }
            } else if (aux == 5) {
                const ECBase::ECString& text = ECBase::ECString(L"");
                int ok = StackPushString((ECBase::ECString*)&text);
                if (!ok) {
                    return -0x27e;
                }
                *pc += 2;
                continue;
            } else if (aux == 0x60) {
                const ECBase::ECString& text = ECBase::ECString();
                int ok = StackPushResource((ECBase::ECString*)&text);
                if (!ok) {
                    return -0x27e;
                }
                *pc += 2;
                continue;
            } else if (aux == 6) {
                if (!StackPushObject(-1)) {
                    return -0x27e;
                }
            } else if ((unsigned int)(aux - 0x10) <= 9) {
                if (!StackPushEngineStructure(aux - 0x10, 0)) {
                    return -0x27e;
                }
            } else if ((aux >= 0x40 && aux <= 0x59) || aux == 0x44) {
                if (!StackPushNewArray(aux)) {
                    return -0x27e;
                }
            } else {
                return -0x27c;
            }
            *pc += 2;
            continue;
        case 3:
        case 0x27: {
            int offset = ReadInt(code + *pc, 2);
            short count = ReadWord(code + *pc, 6);
            int dest = 0;
            if (opcode == 3) {
                dest = stack.sp - (-offset >> 2);
            } else if (opcode == 0x27) {
                dest = stack.bp - (-offset >> 2);
            }
            count = count >> 2;
            if (dest < 0) {
                return -0x27f;
            }
            int top = stack.sp;
            for (int i = 0; i < count; i++) {
                stack.CopyCell(dest + i, top + i);
            }
            *pc += 8;
            continue;
        }
        case 5: {
            const char* p = code + *pc;
            int id = (short)ReadWord(p, 2);
            int argc = (unsigned char)p[4];
            if (implementer == 0) {
                return -0x287;
            }
            int r = implementer->ExecuteCommand(id, argc);
            if (r < 0) {
                return r;
            }
            *pc += 5;
            if (debuggerBreakRequested == 1) {
                debuggerBreakRequested = 0;
                if (extra != 0) {
                    return 0;
                }
                RunDebugSession(pc);
            }
            continue;
        }
        case 0x1f: {
            int v;
            if (!StackPopInteger(&v)) {
                return -0x27f;
            }
            if (v != 0) {
                *pc += 6;
                continue;
            }
        }
        case 0x1d:
            *pc = *pc + ReadInt(code + *pc, 2);
            continue;
        case 0x20:
            if (!PopReturnAddress(pc)) {
                return -0x27f;
            }
            continue;
        case 0x1e: {
            int off = ReadInt(code + *pc, 2);
            *pc = *pc + 6;
            if (!PushReturnAddress(*pc)) {
                return -0x27e;
            }
            *pc += off - 6;
            continue;
        }
        case 0xb:
        case 0xc: {
            if (!(aux == 0x20 || aux == 0x21 || aux == 0x22 || aux == 0x23 || aux == 0x24 || (unsigned int)(aux - 0x30) <= 9)) {
                break;
            }
            short size = 4;
            if (aux == 0x24) {
                size = ReadWord(code + *pc, 2);
            }
            bool equal = true;
            int n = stack.GetDword_0x0();
            if (n < (size >> 1)) {
                return -0x27f;
            }
            short cells = size >> 2;
            for (int i = 0; i < cells; i++) {
                if (equal != true) {
                    break;
                }
                int a = n - 1 - i;
                int b = n - cells - 1 - i;
                int tag = stack.tags[a];
                if (tag == 3) {
                    equal = stack.values[a] == stack.values[b];
                } else if (tag == 4) {
                    equal = *(float*)&stack.values[b] == *(float*)&stack.values[a];
                } else if (tag == 6) {
                    equal = stack.values[a] == stack.values[b];
                } else if (tag == 5 || tag == 0x60) {
                    equal = ((ECBase::ECString*)stack.values[a])->EqualsNoCase((ECBase::ECString*)stack.values[b]);
                } else {
                    unsigned int type = tag - 0x10;
                    if (type > 9) {
                        return -0x288;
                    }
                    void* second = (void*)stack.values[b];
                    if (implementer == 0) {
                        return -0x287;
                    }
                    equal = implementer->CompareGameDefinedStructure(type, (void*)stack.values[a], second) != 0;
                }
            }
            stack.Truncate(stack.GetDword_0x0() - cells * 2);
            StackPushInteger(opcode == 0xb ? equal : !equal);
            if (aux == 0x24) {
                *pc += 4;
            } else {
                *pc += 2;
            }
            continue;
        }
        case 0x14:
            if (aux == 0x20) {
                int first, second;
                if (!StackPopInteger(&first) || !StackPopInteger(&second)) {
                    return -0x27f;
                }
                StackPushInteger(second + first);
                *pc += 2;
                continue;
            } else if (aux == 0x23) {
                ECBase::ECString* s0;
                ECBase::ECString* s1;
                if (!StackPeekString((void**)&s0, 0) || !StackPeekString((void**)&s1, 1)) {
                    return -0x27f;
                }
                const ECBase::ECString& sum = *s1 + *s0;
                StackPopCells(2);
                StackPushString((ECBase::ECString*)&sum);
                *pc += 2;
                continue;
            } else if (aux == 0x3a) {
                Vector3f first;
                if (!StackPopVector((float*)&first)) {
                    return -0x27f;
                }
                Vector3f second;
                if (!StackPopVector((float*)&second)) {
                    return -0x27f;
                }
                __m128 sum = _mm_add_ps(*(__m128*)&second, *(__m128*)&first);
                StackPushVector((float*)&sum);
                *pc += 2;
                continue;
            } else if (aux == 0x25 || aux == 0x26 || aux == 0x21) {
                float first, second;
                if (aux == 0x26) {
                    int i;
                    if (!StackPopInteger(&i)) {
                        return -0x27f;
                    }
                    first = (float)i;
                } else {
                    if (!StackPopFloat(&first)) {
                        return -0x27f;
                    }
                }
                if (aux == 0x25) {
                    int i;
                    if (!StackPopInteger(&i)) {
                        return -0x27f;
                    }
                    second = (float)i;
                } else {
                    if (!StackPopFloat(&second)) {
                        return -0x27f;
                    }
                }
                float sum = second + first;
                StackPushFloat(sum);
                *pc += 2;
                continue;
            }
            break;
        case 6:
            if (aux == 0x20) {
                int first, second;
                if (!StackPopInteger(&first) || !StackPopInteger(&second)) {
                    return -0x27f;
                }
                if (second == 0 || first == 0) {
                    StackPushInteger(0);
                } else {
                    StackPushInteger(1);
                }
                *pc += 2;
                continue;
            }
            break;
        case 7:
            if (aux == 0x20) {
                int first, second;
                if (!StackPopInteger(&first) || !StackPopInteger(&second)) {
                    return -0x27f;
                }
                if (second == 0 && first == 0) {
                    StackPushInteger(0);
                } else {
                    StackPushInteger(1);
                }
                *pc += 2;
                continue;
            }
            break;
        case 0x2a: {
            int s = stack.sp;
            StackPushInteger(stack.bp);
            stack.bp = s;
            *pc += 2;
            continue;
        }
        case 0x2b: {
            int v;
            if (!StackPopInteger(&v)) {
                return -0x27f;
            }
            stack.bp = v;
            *pc += 2;
            continue;
        }
        case 8:
            if (aux == 0x20) {
                int first, second;
                if (!StackPopInteger(&first) || !StackPopInteger(&second)) {
                    return -0x27f;
                }
                StackPushInteger(second | first);
                *pc += 2;
                continue;
            }
            break;
        case 9:
            if (aux == 0x20) {
                int first, second;
                if (!StackPopInteger(&first) || !StackPopInteger(&second)) {
                    return -0x27f;
                }
                StackPushInteger(second ^ first);
                *pc += 2;
                continue;
            }
            break;
        case 10:
            if (aux == 0x20) {
                int first, second;
                if (!StackPopInteger(&first) || !StackPopInteger(&second)) {
                    return -0x27f;
                }
                StackPushInteger(second & first);
                *pc += 2;
                continue;
            }
            break;
        case 0xd:
        case 0xe:
        case 0xf:
        case 0x10:
            if (aux == 0x20) {
                int first, second;
                if (!StackPopInteger(&first) || !StackPopInteger(&second)) {
                    return -0x27f;
                }
                if (opcode == 0xd) {
                    if (second < first) {
                        StackPushInteger(0);
                        *pc += 2;
                        continue;
                    }
                } else if (opcode == 0x10) {
                    if (second > first) {
                        StackPushInteger(0);
                        *pc += 2;
                        continue;
                    }
                } else if (opcode == 0xe) {
                    if (second <= first) {
                        StackPushInteger(0);
                        *pc += 2;
                        continue;
                    }
                } else if (opcode != 0xf || second >= first) {
                    StackPushInteger(0);
                    *pc += 2;
                    continue;
                }
                StackPushInteger(1);
                *pc += 2;
                continue;
            } else if (aux == 0x21) {
                float first, second;
                if (!StackPopFloat(&first) || !StackPopFloat(&second)) {
                    return -0x27f;
                }
                if (opcode == 0xd) {
                    if (second < first) {
                        StackPushInteger(0);
                        *pc += 2;
                        continue;
                    }
                } else if (opcode == 0x10) {
                    if (second > first) {
                        StackPushInteger(0);
                        *pc += 2;
                        continue;
                    }
                } else if (opcode == 0xe) {
                    if (second <= first) {
                        StackPushInteger(0);
                        *pc += 2;
                        continue;
                    }
                } else if (opcode != 0xf || second >= first) {
                    StackPushInteger(0);
                    *pc += 2;
                    continue;
                }
                StackPushInteger(1);
                *pc += 2;
                continue;
            }
            break;
        case 0x11:
            if (aux == 0x20) {
                int first, second;
                if (!StackPopInteger(&first) || !StackPopInteger(&second)) {
                    return -0x27f;
                }
                StackPushInteger(second << first);
                *pc += 2;
                continue;
            }
            break;
        case 0x12:
            if (aux == 0x20) {
                int first, second;
                if (!StackPopInteger(&first) || !StackPopInteger(&second)) {
                    return -0x27f;
                }
                if (second < 0) {
                    StackPushInteger(-(-second >> first));
                    *pc += 2;
                } else {
                    StackPushInteger(second >> first);
                    *pc += 2;
                }
                continue;
            }
            break;
        case 0x13:
            if (aux == 0x20) {
                int first, second;
                if (!StackPopInteger(&first) || !StackPopInteger(&second)) {
                    return -0x27f;
                }
                StackPushInteger(second >> first);
                *pc += 2;
                continue;
            }
            break;
        case 0x15:
        case 0x16:
        case 0x17:
            if (aux == 0x20) {
                int first, second;
                if (!StackPopInteger(&first) || !StackPopInteger(&second)) {
                    return -0x27f;
                }
                if (opcode == 0x15) {
                    StackPushInteger(second - first);
                    *pc += 2;
                    continue;
                }
                if (opcode == 0x16) {
                    StackPushInteger(second * first);
                    *pc += 2;
                    continue;
                }
                if (first != 0) {
                    StackPushInteger(second / first);
                    *pc += 2;
                    continue;
                }
            } else if (aux != 0x25 && aux != 0x26 && aux != 0x21) {
                if (aux == 0x3a) {
                    Vector3f first;
                    if (!StackPopVector((float*)&first)) {
                        return -0x27f;
                    }
                    Vector3f second;
                    if (!StackPopVector((float*)&second)) {
                        return -0x27f;
                    }
                    if (opcode == 0x15) {
                        __m128 diff = _mm_sub_ps(*(__m128*)&second, *(__m128*)&first);
                        StackPushVector((float*)&diff);
                    }
                    *pc += 2;
                    continue;
                }
                if (aux != 0x3b && aux != 0x3c) {
                    break;
                }
                float scalar = 0.0f;
                Vector3f v;
                if (aux == 0x3b) {
                    if (!StackPopFloat(&scalar)) {
                        return -0x27f;
                    }
                    if (!StackPopVector((float*)&v)) {
                        return -0x27f;
                    }
                } else if (aux == 0x3c) {
                    if (!StackPopVector((float*)&v)) {
                        return -0x27f;
                    }
                    if (!StackPopFloat(&scalar)) {
                        return -0x27f;
                    }
                }
                if (opcode == 0x16) {
                    float scaled[4];
                    StackPushVector((float*)Vector3::Scale3(scaled, (float*)&v, scalar));
                    *pc += 2;
                } else {
                    if (opcode == 0x17) {
                        if (scalar == 0.0f) {
                            return -0x284;
                        }
                        float divided[4];
                        StackPushVector((float*)Vector3::DivideScalar(divided, &v, scalar));
                    }
                    *pc += 2;
                }
                continue;
            } else {
                float first, second;
                if (aux == 0x26) {
                    int i;
                    if (!StackPopInteger(&i)) {
                        return -0x27f;
                    }
                    first = (float)i;
                } else {
                    if (!StackPopFloat(&first)) {
                        return -0x27f;
                    }
                }
                if (aux == 0x25) {
                    int i;
                    if (!StackPopInteger(&i)) {
                        return -0x27f;
                    }
                    second = (float)i;
                } else {
                    if (!StackPopFloat(&second)) {
                        return -0x27f;
                    }
                }
                if (opcode == 0x15) {
                    float r = second - first;
                    StackPushFloat(r);
                    *pc += 2;
                    continue;
                }
                if (opcode == 0x16) {
                    float r = second * first;
                    StackPushFloat(r);
                    *pc += 2;
                    continue;
                }
                if (first != 0.0f) {
                    float r = second / first;
                    StackPushFloat(r);
                    *pc += 2;
                    continue;
                }
            }
            return -0x284;
        case 0x18:
            if (aux == 0x20) {
                int first, second;
                if (!StackPopInteger(&first) || !StackPopInteger(&second)) {
                    return -0x27f;
                }
                if (first == 0) {
                    return -0x284;
                }
                StackPushInteger(second % first);
                *pc += 2;
                continue;
            }
            break;
        case 0x19:
            if (aux == 3) {
                int v;
                if (!StackPopInteger(&v)) {
                    return -0x27f;
                }
                StackPushInteger(-v);
                *pc += 2;
                continue;
            }
            if (aux == 4) {
                float v;
                if (!StackPopFloat(&v)) {
                    return -0x27f;
                }
                StackPushFloat(-v);
                *pc += 2;
                continue;
            }
            break;
        case 0x1a:
            if (aux == 3) {
                int v;
                if (!StackPopInteger(&v)) {
                    return -0x27f;
                }
                StackPushInteger(~v);
                *pc += 2;
                continue;
            }
            break;
        case 0x22:
            if (aux == 3) {
                int v;
                if (!StackPopInteger(&v)) {
                    return -0x27f;
                }
                StackPushInteger(v == 0);
                *pc += 2;
                continue;
            }
            break;
        case 0x1c:
        case 0x34:
            resumeAddress = *pc + aux;
            stateGlobalsBytes = 0;
            stateLocalsBytes = 0;
            *pc += 2;
            continue;
        case 0x2c:
            resumeAddress = *pc + aux;
            stateGlobalsBytes = ReadInt(code + *pc, 2);
            stateLocalsBytes = ReadInt(code + *pc, 6);
            *pc += 10;
            continue;
        case 0x25: {
            int v;
            if (!StackPopInteger(&v)) {
                return -0x27f;
            }
            if (v == 0) {
                *pc += 6;
                continue;
            }
            *pc = *pc + ReadInt(code + *pc, 2);
            continue;
        }
        case 0x21: {
            short total = ReadWord(code + *pc, 2) >> 2;
            short offset = ReadWord(code + *pc, 4) >> 2;
            short keep = ReadWord(code + *pc, 6) >> 2;
            int n = stack.GetDword_0x0();
            if (offset + keep < total) {
                n = n + (offset - total) + keep;
                stack.Truncate(n);
            }
            if (offset > 0) {
                for (int i = n - offset - keep; i < n - offset; i++) {
                    stack.CopyCell(i + offset, i);
                }
                stack.Truncate(stack.GetDword_0x0() - offset);
            }
            *pc += 8;
            continue;
        }
        case 0x23:
        case 0x24:
        case 0x28:
        case 0x29:
            if (aux == 3) {
                int off = ReadInt(code + *pc, 2);
                int idx = 0;
                if (opcode == 0x24 || opcode == 0x23) {
                    idx = stack.sp - (-off >> 2);
                    if (idx < 0) {
                        return -0x27f;
                    }
                } else if (opcode == 0x29 || opcode == 0x28) {
                    idx = stack.bp - (-off >> 2);
                    if (idx < 0) {
                        return -0x27f;
                    }
                }
                if (opcode != 0x24 && opcode != 0x29) {
                    stack.AddToInteger(idx, -1);
                    *pc += 6;
                    continue;
                }
                stack.AddToInteger(idx, 1);
            }
            *pc += 6;
            continue;
        case 0x2e: {
            float seconds;
            CVirtualMachineScript* script;
            if (!StackPopFloat(&seconds) || !StackPopCommand(&script)) {
                return -0x27f;
            }
            if (implementer->WaitFor(script, seconds) == 0) {
                delete script;
            } else {
                balancedRun = 0;
            }
            *pc += 2;
            continue;
        }
        case 0x2f: {
            int delay;
            if (!StackPopInteger(&delay)) {
                return -0x27f;
            }
            delay = delay + implementer->GetWaitUntilDelay();
            if (!StackPushInteger(delay)) {
                return -0x27e;
            }
            CVirtualMachineScript* script;
            if (!StackPopCommand(&script)) {
                return -0x27f;
            }
            if (!implementer->WaitUntil(script, delay)) {
                delete script;
                return 0;
            }
            if (implementer->vf40() != 0) {
                delete script;
                if (!StackPushInteger(1)) {
                    return -0x27e;
                }
                *pc += 2;
                continue;
            }
            if (!StackPushInteger(0)) {
                return -0x27e;
            }
            balancedRun = 0;
            *pc += 2;
            continue;
        }
        case 0x36: {
            int value;
            float seconds;
            if (!StackPopInteger(&value) || !StackPopFloat(&seconds)) {
                return -0x27f;
            }
            implementer->vf3C((int)(seconds * 1000.0));
            if (!StackPushInteger(value)) {
                return -0x27e;
            }
            *pc += 2;
            continue;
        }
        case 0x2d:
            *pc += 2;
            continue;
        case 0x35:
            return 0;
        default:
            return -0x280;
        }
        return -0x27c;
    }
}
