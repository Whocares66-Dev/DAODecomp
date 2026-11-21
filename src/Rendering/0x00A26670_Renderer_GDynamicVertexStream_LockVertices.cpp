namespace Graphics {
class GraphicsDriver { public:
virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59(); virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69(); virtual void v70(); virtual void v71(); virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75(); virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79(); virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83(); virtual void v84(); virtual void v85();
virtual void* LockBuffer(int, int, int, int);
};
GraphicsDriver* GetCurrentDriver();
}

namespace Renderer {
class GDynamicVertexStream {
public:
    int unk00;
    int unk04;
    int unk08;
    void* unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    int unk30;
    char pad0[0x78 - 0x34];
    int unk78;
    int unk7C;
    int unk80;
    int unk84;
    unsigned char unk88;
    unsigned char unk89;
    int unk8C;
    int unk90;
    int unk94;
    int unk98;
    int unk9C;
    int unkA0;
    int unkA4;
    int unkA8;
    void* LockVertices(volatile int count, int stride);
};
}

// FUNCTION: 0x00A26670
void* Renderer::GDynamicVertexStream::LockVertices(volatile int count, int stride)
{
    unsigned limit = unk78;
    unsigned total = stride * count;
    if (total > limit || unk24 == 0) {
        return 0;
    }
    unk00 += total;
    if (unk00 >= 0xc0000) {
        return 0;
    }
    unsigned off = unk84;
    unk88 = 0;
    int flag;
    if ((unsigned)(off + total + stride) < limit) {
        unk84 += total;
        flag = 0x10;
    } else {
        off = 0;
        unk84 = total;
        flag = 1;
    }
    Graphics::GraphicsDriver* drv = Graphics::GetCurrentDriver();
    void* r = drv->LockBuffer(unk24, off, total, flag);
    unk8C = off;
    unk94 = stride;
    return r;
}


