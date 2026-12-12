#pragma once

#include <common.h>
#include <wii/gx.h>
#include <wii/mtx.h>
#include <wii/os.h>
#include <spm/evtmgr.h>
#include <spm/filemgr.h>
#include <spm/memory.h>

CPP_WRAPPER(spm::animdrv)

USING(wii::os::OSTime)
USING(wii::mtx::Mtx34)
USING(wii::mtx::Vec3)
USING(wii::gx::GXColor)
USING(spm::filemgr::FileEntry)
USING(spm::filemgr::FilemgrCallback)
USING(spm::memory::SmartAllocation)

typedef void (AnimPoseDisplayCb)(void * param, s32 animGroupIdx, s32 param_3);

typedef struct
{
    u32 dataSize; ///< [0x00]
    u32 loopCount; ///< [0x04]
    u32 keyframeCount; ///< [0x08]
    u32 vertexPositionDeltaCount; ///< [0x0c]
    u32 vertexNormalDeltaCount; ///< [0x10]
    u32 textureCoordinateTransformDeltaCount; ///< [0x14]
    u32 visibilityGroupDeltaCount; ///< [0x18]
    u32 groupTransformDeltaCount; ///< [0x1c]
    u32 animDataType8Count; ///< [0x20]
    void * loopData; ///< [0x24]
    void * keyframes; ///< [0x28]
    void * vertexPositionDeltas; ///< [0x2c]
    void * vertexNormalDeltras; ///< [0x30]
    void * textureCoordinateTransformDeltas; ///< [0x34]
    void * visibilityGroupDeltas; ///< [0x38]
    void * groupTransformDataDeltas; ///< [0x3c]
    void * animDataType8Data; ///< [0x40]
    u8 unknown_0x44[0x5c - 0x44]; ///< [0x44]
} AnimPoseData_AnimData;
SIZE_ASSERT(AnimPoseData_AnimData, 0x5c)

typedef struct
{
    char name[60]; ///< [0x00]
    AnimPoseData_AnimData * data; ///< [0x3C]
} AnimPoseData_AnimTableEntry;
SIZE_ASSERT(AnimPoseData_AnimTableEntry, 0x40)

/*
    Header of an AnimPose file from the /a/ folder
*/
typedef struct
{
    u32 headerSize; ///< [0x000]
    char modelName[64]; ///< [0x004]
    char textureName[64]; ///< [0x044]
    char buildTime[64]; ///< [0x084]
    u32 flags; ///< [0x0C4]
    u32 radius; ///< [0x0C8]
    u32 height; ///< [0x0CC]
    float bboxMin[3]; ///< [0x0D0]
    float bboxMax[3]; ///< [0x0DC]
    u32 shapeCount; ///< [0x0E8]
    u32 polygonCount; ///< [0x0EC]
    u32 vertexPositionCount; ///< [0x0F0]
    u32 vertexPositionIndexCount; ///< [0x0F4]
    u32 vertexNormalCount; ///< [0x0F8]
    u32 vertexNormalIndexCount; ///< [0x0FC]
    u32 vertexColorCount; ///< [0x100]
    u32 vertexColorIndexCount; ///< [0x104]
    u32 vertexTextureCoordinate0IndexCount; ///< [0x108]
    u32 vertexTextureCoordinate1IndexCount; ///< [0x10C]
    u32 vertexTextureCoordinate2IndexCount; ///< [0x110]
    u32 vertexTextureCoordinate3IndexCount; ///< [0x114]
    u32 vertexTextureCoordinate4IndexCount; ///< [0x118]
    u32 vertexTextureCoordinate5IndexCount; ///< [0x11C]
    u32 vertexTextureCoordinate6IndexCount; ///< [0x120]
    u32 vertexTextureCoordinate7IndexCount; ///< [0x124]
    u32 vertexTextureCoordinateCount; ///< [0x128]
    u32 textureCoordinateTransformCount; ///< [0x12C]
    u32 samplerCount; ///< [0x130]
    u32 textureCount; ///< [0x134]
    u32 subshapeCount; ///< [0x138]
    u32 visibilityGroupCount; ///< [0x13C]
    u32 groupTransformDataCount; ///< [0x140]
    u32 groupCount; ///< [0x144]
    s32 animCount; ///< [0x148]
    void * shapes; ///< [0x14C]
    void * polygons; ///< [0x150]
    void * vertexPositions; ///< [0x154]
    void * vertexPositionIndices; ///< [0x158]
    void * vertexNormals; ///< [0x15C]
    void * vertexNormalIndices; ///< [0x160]
    void * vertexColors; ///< [0x164]
    void * vertexColorIndices; ///< [0x168]
    void * vertexTextureCoordinate0Indices; ///< [0x16C]
    void * vertexTextureCoordinate1Indices; ///< [0x170]
    void * vertexTextureCoordinate2Indices; ///< [0x174]
    void * vertexTextureCoordinate3Indices; ///< [0x178]
    void * vertexTextureCoordinate4Indices; ///< [0x17C]
    void * vertexTextureCoordinate5Indices; ///< [0x180]
    void * vertexTextureCoordinate6Indices; ///< [0x184]
    void * vertexTextureCoordinate7Indices; ///< [0x188]
    void * vertexTextureCoordinates; ///< [0x18C]
    void * textureCoordinateTransforms; ///< [0x190]
    void * samplers; ///< [0x194]
    void * textures; ///< [0x198]
    void * subshapes; ///< [0x19C]
    void * visibilityGroups; ///< [0x1A0]
    void * groupTransformData; ///< [0x1A4]
    void * groups; ///< [0x1A8]
    AnimPoseData_AnimTableEntry * anims; ///< [0x1AC]
} AnimPoseData;
SIZE_ASSERT(AnimPoseData, 0x1b0)

typedef struct
{
    s32 inUse; ///< [0x00]
    s32 refCnt; ///< [0x04]
    FileEntry * file; ///< [0x08]
} TextureGroup;
SIZE_ASSERT(TextureGroup, 0xc)

typedef struct
{
    s32 inUse; ///< [0x00]
    s32 refCnt; ///< [0x04]
    FileEntry * file; ///< [0x08]
    s32 textureGroupId; ///< [0x0C]
} AnimGroup;
SIZE_ASSERT(AnimGroup, 0x10)

typedef struct
{
    u32 flag; ///< [0x000]
    s32 paperPoseFlag; ///< [0x004] typeFlags
    Unk paperPoseSharedCnt; ///< [0x008] refCount
    s32 releaseType; ///< [0x00C]
    s32 animGroupId; ///< [0x010]
    Unk curAnimIndex; ///< [0x014]
    u8 unknown_0x18[0x020 - 0x018]; ///< [0x018]
    f32 frmCounter; ///< [0x020]
    u8 unknown_0x24[0x050 - 0x024]; ///< [0x024]
    Unk * vtxPositions; ///< [0x050]
    Unk * vtxPositionIndices; ///< [0x054]
    Unk * vtxNormals; ///< [0x058]
    Unk * vtxNormalIndices; ///< [0x05C]
    u8 * visibilityGrps; ///< [0x060]
    u8 * visibilityGrps2; ///< [0x064]
    Unk * grpTransformData; ///< [0x068]
    Unk * bufferNode; ///< [0x06C]
    Unk * texCoordTransforms; ///< [0x070]
    u8 unknown_0x74[0x0f0 - 0x074]; ///< [0x074]
    u32 materialFlag; ///< [0x0F0]
    u32 flag_f4; ///< [0x0F4]
    u32 materialLightFlag; ///< [0x0F8]
    GXColor materialEvtColor; ///< [0x0FC]
    GXColor materialEvtColor2; ///< [0x100]
    GXColor materialAnmColor; ///< [0x104]
    u8 unknown_0xfc[0x188 - 0x108]; ///< [0x108]
} AnimPose;
SIZE_ASSERT(AnimPose, 0x188)

typedef struct
{
    AnimGroup * animGroups; ///< [0x000]
    s32 animGroupNum; ///< [0x004]
    TextureGroup * textureGroups; ///< [0x008]
    s32 textureGroupNum; ///< [0x00C]
    AnimPose * animPose; ///< [0x010]
    s32 animPoseNum; ///< [0x014]
    u8 unknown_0x18[0x100 - 0x018]; ///< [0x018]
    SmartAllocation * ag2tg; ///< [0x100]
    u8 unknown_0x104[0x110 - 0x104]; ///< [0x104]
} AnimWork; // Uncertain size
SIZE_ASSERT(AnimWork, 0x110)

DECOMP_STATIC(AnimWork * animdrv_wp)

AnimWork * animGetPtr();
OSTime animTimeGetTime();
DECOMP_STATIC(void * animdrv_testAlloc(u32 size))
void animInit();
void animMain();
UNKNOWN_FUNCTION(textureGroupEntry)
s32 animGroupEntry(const char * filename);
UNKNOWN_FUNCTION(animPoseRefresh)
s32 animPoseEntry(const char * filename, s32 releaseType);
s32 animPaperPoseEntry(const char * filename, s32 releaseType);
UNKNOWN_FUNCTION(func_80042ec8)
UNKNOWN_FUNCTION(animPosePeraOff)
UNKNOWN_FUNCTION(animPoseSetLocalTimeRate)
UNKNOWN_FUNCTION(animPoseSetLocalTime)
UNKNOWN_FUNCTION(animPoseSetStartTime)
void animPoseSetAnim(s32 id, const char * animName, bool forceReset);
s32 animPaperPoseGetId(const char * filename, s32 releaseType);
UNKNOWN_FUNCTION(animPoseSetPaperAnimGroup)
UNKNOWN_FUNCTION(animPoseSetPaperAnim)
UNKNOWN_FUNCTION(func_80043b90)
UNKNOWN_FUNCTION(func_80043ca4)
UNKNOWN_FUNCTION(animPoseSetEffect)
UNKNOWN_FUNCTION(animPoseSetEffectAnim)
UNKNOWN_FUNCTION(animPoseSetGXFunc)
f32 animPoseGetLoopTimes(s32 animPoseId);
UNKNOWN_FUNCTION(animPoseSetFlagF0On)
UNKNOWN_FUNCTION(animPoseSetFlagF0Off)
void animPoseSetFlagF4On(s32 poseId, u32 flag);
void animPoseSetFlagF4Off(s32 poseId, u32 flag);
void animPoseSetMaterialLightFlagOn(s32 animPoseId, u32 flag);
void animPoseSetMaterialLightFlagOff(s32 animPoseId, u32 flag);

void animPoseSetMaterialFlagOn(s32 animPoseId, u32 flag);

void animPoseSetMaterialFlagOff(s32 animPoseId, u32 flag);

GXColor animPoseGetMaterialEvtColor(s32 animPoseId);

u32 animPoseGetMaterialFlag(s32 animPoseId);

UNKNOWN_FUNCTION(animPoseGetFlagF4)

void animPoseSetMaterialEvtColor(s32 animPoseId, GXColor color);

void animPoseSetMaterialAnmColor(s32 animPoseId, u8 r, u8 g, u8 b, u8 a);

void animPoseSetDispCallback2(s32 id, void * func, void * evt);

UNKNOWN_FUNCTION(func_800451c4)
void animPoseMain(s32 id);
UNKNOWN_FUNCTION(pushGXModelMtx_TransformNode__)
UNKNOWN_FUNCTION(pushGXModelMtx_JointNode__)
UNKNOWN_FUNCTION(func_80047170)
UNKNOWN_FUNCTION(animSetMaterial_Texture)
UNKNOWN_FUNCTION(animSetMaterial_ChangeTexture)
UNKNOWN_FUNCTION(materialProc)
UNKNOWN_FUNCTION(renderProc)
UNKNOWN_FUNCTION(dispProc)
UNKNOWN_FUNCTION(animPoseDraw)
UNKNOWN_FUNCTION(_animPoseDrawMtx)
void animPoseDrawMtx(s32 id, Mtx34 mtx, s32 xluStage, f32 rotY, f32 scale);
UNKNOWN_FUNCTION(animSetPaperTexObj)
s32 animPoseRelease(s32 id);
s32 animPaperPoseRelease(s32 id);
void animPoseAutoRelease(s32 releaseType);
UNKNOWN_FUNCTION(animPaperPoseDisp)
UNKNOWN_FUNCTION(animPaperPoseDispSub)
UNKNOWN_FUNCTION(animPoseDisp_MakeExtTexture)
UNKNOWN_FUNCTION(animSetPaperTexMtx)
u32 animGroupBaseAsync(const char * animPoseName, s32 param_2, FilemgrCallback * readDoneCb);
AnimPose * animPoseGetAnimPosePtr(s32 animPoseId);
UNKNOWN_FUNCTION(animPoseGetAnimDataPtr)
AnimPoseData * animPoseGetAnimBaseDataPtr(s32 id);
UNKNOWN_FUNCTION(animPoseGetCurrentAnim)
UNKNOWN_FUNCTION(func_8004ca08)
UNKNOWN_FUNCTION(func_8004caec)
UNKNOWN_FUNCTION(func_8004cd30)
UNKNOWN_FUNCTION(func_8004cfa8)
UNKNOWN_FUNCTION(evalProc)
UNKNOWN_FUNCTION(animPoseWorldPositionEvalOn)
UNKNOWN_FUNCTION(animPoseWorldMatrixEvalOn)
void animPoseSetDispCallback(s32 animPoseId, AnimPoseDisplayCb * cb, void * param);
UNKNOWN_FUNCTION(animPoseDrawShape)
UNKNOWN_FUNCTION(func_8004d96c)
UNKNOWN_FUNCTION(animPoseGetShapeIdx)
s32 animPoseGetGroupIdx(s32 id, const char * name);
s32 animPoseGetGroupIdxSubname(s32 id, const char * name);

CPP_WRAPPER_END()
