// Legends of WrestleMania addresses for the XDK D3D functions that re:Blue's renderer hooks by name.
//
// Force-included into the native renderer sources (cmake/native_renderer.cmake), so
// REX_HOOK(D3DDevice_Clear, ...) overrides SvR's recompiled sub_821E3688 and
// __imp__D3DDevice_Clear calls its original body. Each entry was matched from SvR 2008's map
// and confirmed by behaviour: the device fields it writes and the functions it calls (Present calls this Scissor,
// SetRenderTarget, SynchronizeToPresentationInterval, Swap and Resolve). Functions not listed
// here are either not used by SvR's engine or not identified yet; a hook that names one fails to
// compile on purpose.

#pragma once

// Device / frame
#define D3DDevice_Present                     sub_821D0DF8
#define D3DDevice_Swap                        sub_821D07E8
#define D3DDevice_SynchronizeToPresentationInterval sub_821D0310
#define D3DDevice_Resolve                     sub_821E0080
#define D3DDevice_Clear                       sub_821E3688
#define D3DDevice_SetRenderTarget             sub_821CF5D0
#define D3DDevice_SetDepthStencilSurface      sub_821CF920
#define D3DDevice_SetScissorRect              sub_821CEBE0

// Draws. 2009 links no D3DDevice_DrawVertices (non-indexed draws go through BeginVertices or
// DrawIndexedVertices), so its hook is compiled out (SVR_NO_DRAW_VERTICES).
#define SVR_NO_DRAW_VERTICES 1
#define D3DDevice_BeginVertices               sub_82478848
#define D3DDevice_EndVertices                 sub_82478CE0
#define D3DDevice_DrawIndexedVertices         sub_82478CF0

// Buffers: the game creates, locks and unlocks its own; the renderer only observes Unlock
// (svr_geometry.cpp). D3DDevice_CreateVertexBuffer sub_821C6C08, D3DDevice_CreateIndexBuffer
// sub_821C6CE0 and D3DVertexBuffer_Lock sub_821C7BD0 are matched but deliberately NOT mapped:
// gpu/hooks/resource.cpp's REX_HOOKs would replace them.
#define D3DVertexBuffer_Unlock                sub_821C6CD0
#define D3DIndexBuffer_Unlock                 sub_821C7C68

// Resource creation
#define D3DDevice_CreateVertexDeclaration     sub_821D5910
#define D3DDevice_CreateVertexShader          sub_821D5CA8
#define D3DDevice_CreatePixelShader           sub_821D5AC0

// State
#define D3DDevice_SetTexture                  sub_821C9D60
#define D3DDevice_SetVertexShader             sub_821D55F0
#define D3DDevice_SetPixelShader              sub_821D53E8
#define D3DDevice_SetVertexDeclaration        sub_821D5808
#define D3DDevice_SetStreamSource             sub_821CED28
#define D3DDevice_SetIndices                  sub_821CEE48

// Original bodies (__imp__ = the recompiled function, for hooks that call through).
#define __imp__D3DDevice_Present              __imp__sub_821D0DF8
#define __imp__D3DDevice_Swap                 __imp__sub_821D07E8
#define __imp__D3DDevice_Resolve              __imp__sub_821E0080
#define __imp__D3DDevice_Clear                __imp__sub_821E3688
#define __imp__D3DDevice_SetTexture           __imp__sub_821C9D60
#define __imp__D3DDevice_SetRenderTarget      __imp__sub_821CF5D0
#define __imp__D3DDevice_SetDepthStencilSurface __imp__sub_821CF920
#define __imp__D3DDevice_SetScissorRect       __imp__sub_821CEBE0
#define __imp__D3DDevice_BeginVertices        __imp__sub_82478848
#define __imp__D3DDevice_EndVertices          __imp__sub_82478CE0
#define __imp__D3DDevice_DrawIndexedVertices  __imp__sub_82478CF0
#define __imp__D3DDevice_CreateVertexDeclaration __imp__sub_821D5910
#define __imp__D3DDevice_CreateVertexShader   __imp__sub_821D5CA8
#define __imp__D3DDevice_CreatePixelShader    __imp__sub_821D5AC0
#define __imp__D3DDevice_SetVertexShader      __imp__sub_821D55F0
#define __imp__D3DDevice_SetPixelShader       __imp__sub_821D53E8
#define __imp__D3DDevice_SetVertexDeclaration __imp__sub_821D5808
#define __imp__D3DDevice_SetStreamSource      __imp__sub_821CED28
#define __imp__D3DDevice_SetIndices           __imp__sub_821CEE48
#define __imp__D3DVertexBuffer_Unlock         __imp__sub_821C6CD0
#define __imp__D3DIndexBuffer_Unlock          __imp__sub_821C7C68

// Resource description getters. Their re:Blue hooks are not wired to the game under SvR (the
// names themselves are not mapped), so these only have to link: Surface GetDesc is an exact match
// (sub_821C9C38); the two LevelDesc getters are the closest matches, unverified.
#define __imp__D3DSurface_GetDesc             __imp__sub_821C9C38
#define __imp__D3DTexture_GetLevelDesc        __imp__sub_821C7ED8
#define __imp__D3DVolumeTexture_GetLevelDesc  __imp__sub_821C90D8
