# `NxuStream2` Build Inspection & 3-Hunk Parity Patch Plan

**Date:** 2026-12-05  
**Scope:** Read-only inspection of `tools/third_party/build_nxustream.py`, `third_party/built/nxustream2-2.8.1-O2Ob1.lib`, and PhysX 2.8.1 SDK `Tools\NxuStream2\NXU_tinyxmlparser.cpp` vs GOG `DAOrigins.exe` (1.05.13263.0).  
**Status:** Design / patch plan only — **no third-party source or build scripts were modified in this wave** (per `AGENTS.md` §2 excluded-library rules).

---

## 1. How `nxustream2-2.8.1-O2Ob1.lib` Is Currently Built

`DAODecomp` does **not** store a prebuilt binary in git; `third_party/built/nxustream2-2.8.1-O2Ob1.lib` is built locally from the read-only NVIDIA PhysX 2.8.1 SDK by [`tools/third_party/build_nxustream.py`](../tools/third_party/build_nxustream.py):

- **Source directory:** `C:\toolchains\physx281\PFiles\NVIDIA Corporation\NVIDIA PhysX SDK\v2.8.1\Tools\NxuStream2\*.cpp` (21 `.cpp` files, compiled directly from the read-only SDK tree).
- **Compiler & flags:** VC++ 2005 SP1 (`cl.exe` 14.00.50727.762):
  ```text
  /nologo /c /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR /DWIN32 /DNDEBUG
  ```
- **Output:** `third_party/built/nxustream2-2.8.1-O2Ob1.lib` (and `-O2.lib`; `tools/link/linklib.py` links `nxustream2-2.8.1-O2Ob1.lib`).
- **Baseline parity:** As established in [`dev/nxu-crt-audit.md`](nxu-crt-audit.md), **1,037 / 1,042** GOG `NxuStream2` functions (`277,596 / 279,420 B`, `99.35%`) already match `nxustream2-2.8.1-O2Ob1.lib` byte-for-byte.

---

## 2. The Only 5 Differing / Missing Functions (`1,824 B` Total)

All 5 remaining discrepancies come from **3 tiny BioWare local edits in `NXU_tinyxmlparser.cpp`** (a 5-line diff total):

| # | GOG VA | Function | GOG Size | Stock Size | Cause |
|---:|---|---|---:|---:|---|
| 1 | `0x008DE5A0` | `NXU::TiXmlBase::ReadName` | `144 B` | `128 B` | Missing `name->reserve(32);` right after `*name = "";` |
| 2 | `0x008DEE90` | `NXU::TiXmlBase::ReadText` | `464 B` (`453 B` body) | `448 B` | Missing `text->reserve(32);` right after `*text = "";` |
| 3 | `0x008DF220` | `NXU::TiXmlElement::Parse` | `896 B` (`882 B` body) | `912 B` | Uses `static TIXML_STRING endTag; endTag = "</" + value + ">";` instead of stack `endTag("</"); endTag += value; endTag += ">";` |
| 4 | `0x008DE080` | `NXU::operator+(const TiXmlString &, const char *)` | `160 B` | `160 B` *(stripped)* | Already byte-exact in `NXU_tinystr.obj`, but `/OPT:REF` strips it because stock `TiXmlElement::Parse` doesn't call it (GOG calls it only at `0x008DF325`) |
| 5 | `0x008DE120` | `NXU::operator+(const char *, const TiXmlString &)` | `160 B` | `160 B` *(stripped)* | Already byte-exact in `NXU_tinystr.obj`, but `/OPT:REF` strips it because stock `TiXmlElement::Parse` doesn't call it (GOG calls it only at `0x008DF30D`) |

---

## 3. Exact Source Diff & Compiler Verification (`0` Bytes Differ)

### Exact 3-Hunk Diff Against Stock PhysX 2.8.1 `Tools\NxuStream2\NXU_tinyxmlparser.cpp`

```diff
--- a/NXU_tinyxmlparser.cpp
+++ b/NXU_tinyxmlparser.cpp
@@ -468,6 +468,7 @@
 const	char *TiXmlBase::ReadName(const	char *p, TIXML_STRING	*name, TiXmlEncoding encoding)
 {
 	*name	=	"";
+	name->reserve(32);
 	assert(p);
 
 	// Names start with	letters	or underscores.
@@ -652,6 +653,7 @@
 const	char *TiXmlBase::ReadText(const	char *p, TIXML_STRING	*text, bool	trimWhiteSpace,	const	char *endTag,	bool caseInsensitive,	TiXmlEncoding	encoding)
 {
 	*text	=	"";
+	text->reserve(32);
 	if (!trimWhiteSpace	 //	certain	tags always	keep whitespace
 	 ||	!condenseWhiteSpace)
 	// if	true,	whitespace is	always kept
@@ -1203,9 +1205,8 @@
 		return 0;
 	}
 
-	TIXML_STRING endTag("</");
-	endTag +=	value;
-	endTag +=	">";
+	static TIXML_STRING endTag;
+	endTag = "</" + value + ">";
 
 	// Check for and read	attributes.	Also look	for	an empty
 	// tag or	an end tag.
```

### Independent VC8 SP1 Verification Results

Compiling a temporary patched copy of `NXU_tinyxmlparser.cpp` (without touching the SDK) with `build_nxustream.py`'s exact flags (`/O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR /DWIN32 /DNDEBUG`) and comparing relocation-masked machine code against GOG `DAOrigins.exe` yields:

| Function | GOG VA | Body Length | Masked Byte Diffs |
|---|---|---:|---:|
| `NXU::TiXmlBase::ReadName` | `0x008DE5A0` | `144 B` | **`0`** |
| `NXU::TiXmlBase::ReadText` | `0x008DEE90` | `453 B` | **`0`** |
| `NXU::TiXmlElement::Parse` | `0x008DF220` | `882 B` | **`0`** |

**Additional section effects confirmed on `NXU_tinyxmlparser.obj`:**
- **`.bss`:** `+8 B` (`static TIXML_STRING endTag` at GOG `0x00C3EC64` + 4-byte VC8 function-local static guard at GOG `0x00C3EC68`).
- **`.text$yd`:** `+20 B` (`atexit` destructor thunk matching GOG `0x00AD8FE0`).
- **`.text$x` / `.xdata$x`:** `+8 B` / `+8 B` (matching GOG's EH state table for the `operator+` temporary cleanup in `TiXmlElement::Parse`).
- **Transitive `.text` restoration:** Retains both `NXU_tinystr.obj` `NXU::operator+` overloads (`0x008DE080` + `0x008DE120`, `+320 B`), bringing `NxuStream2` to **`1,042 / 1,042` (`100.00%`) byte-exact parity**.

---

## 4. Recommended Implementation Steps (When Authorized)

Per `AGENTS.md`, never edit `C:\toolchains\physx281\` directly and never copy third-party open-source files into `src/` or `include/`. Instead, apply the patch dynamically inside [`tools/third_party/build_nxustream.py`](../tools/third_party/build_nxustream.py) into the ephemeral build working directory `wd`:

1. In `tools/third_party/build_nxustream.py:build()`, when preparing the file list for `cl.exe`:
   - Copy `os.path.join(SRC, "NXU_tinyxmlparser.cpp")` to `os.path.join(wd, "NXU_tinyxmlparser.cpp")` (preserving `latin-1` bytes).
   - Apply the exact 3 string replacements from §3 with `assert` checks so any unexpected SDK version fails loudly.
   - Pass the patched temp copy (`os.path.join(wd, "NXU_tinyxmlparser.cpp")`) to `cl.exe` in place of the SDK path (all other 20 `.cpp` files continue compiling directly from `SRC`).
2. Rebuild `third_party/built/nxustream2-2.8.1-O2Ob1.lib`:
   ```powershell
   python tools/third_party/build_nxustream.py
   ```
3. Re-run `python tools/link/pure_link.py` and verify:
   - `libmembers.py` places `NXU_tinyxmlparser.obj` and `NXU_tinystr.obj` with `0x008DE080`, `0x008DE120`, `0x008DE5A0`, `0x008DEE90`, and `0x008DF220` all matched and ordered.
   - `python tools/link/gate_all.py` passes with 0 regressions.
