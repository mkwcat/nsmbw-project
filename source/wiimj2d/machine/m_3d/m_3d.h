#pragma once

#include <egg/core/eggHeap.h>
// #include <egg/gfx/eggFog.h>
// #include <egg/gfx/eggLight.h>
#include "m_3d_scnLeaf.h"
#include "m_allocator.h"
#include <nw4r/g3d/g3d_resmdl.h>
#include <nw4r/g3d/g3d_scnroot.h>
#include <revolution/gx/GXEnum.h>
#include <revolution/gx/GXStruct.h>

namespace m3d {

namespace internal {

extern mAllocator_c*       l_allocator_p;
extern nw4r::g3d::ScnRoot* l_scnRoot_p;
extern u32                 l_numLightMgr;
// extern EGG::LightManager **l_lightMgr_pp;
extern u32 l_numFogMgr;
// extern EGG::FogManager **l_fogMgr_pp;
extern size_t l_alignment;

} // namespace internal

bool create(
    EGG::Heap* i_heap, u32 maxNumChildren, u32 maxNumScnObj, u32 numLightObj, u32 numLightSet
);
bool create(
    EGG::Heap* i_heap, GXPixelFmt pxlFmt, GXColor clearColor, u32 maxNumChildren, u32 maxNumScnObj,
    u32 numLightObj, u32 numLightSet, u32 numLightMgr, u32 numFogMgr
);
bool createLightMgr(EGG::Heap* i_heap, u16, u16, u8, bool, int i_id);
bool createFogMgr(EGG::Heap* i_heap, int, int i_id);

nw4r::g3d::ScnRoot* getScnRoot();
nw4r::g3d::Camera getCamera(int i_id);
nw4r::g3d::Camera getCurrentCamera();
int getCurrentCameraID();

// EGG::LightManager *getLightMgr(int i_id);
// EGG::FogManager *getFogMgr(int i_id);
void drawDone(int i_id);
void drawLightMapTexture(int i_id);

void calcWorld(int i_id);
void calcMaterial();
void calcView(int i_id);

void drawOpa();
void drawXlu();

bool pushBack(nw4r::g3d::ScnObj* obj);
void clear();

void reset();

int getMatID(nw4r::g3d::ResMdl, const char*);
int getNodeID(nw4r::g3d::ResMdl, const char*);

void resetMaterial();

class proc_c : public scnLeaf_c {
public:
    virtual ~proc_c();
    virtual int getType() const override;
    bool create(mAllocator_c*, u32*);

    virtual void drawOpa();
    virtual void drawXlu();
};

} // namespace m3d
