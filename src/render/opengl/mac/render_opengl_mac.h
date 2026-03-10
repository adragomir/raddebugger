// Copyright (c) Epic Games Tools
// Licensed under the MIT license (https://opensource.org/license/mit/)

#ifndef RENDER_OPENGL_MAC_H
#define RENDER_OPENGL_MAC_H

// #define glTexImage3D glTexImage3D__static
// #define glTexSubImage3D glTexSubImage3D__static
// #define glActiveTexture glActiveTexture__static
// #define GLFW_INCLUDE_GLCOREARB
// #define GLFW_INCLUDE_GLEXT
// #define GL3_PROTOTYPES
// #include "GLFW/glfw3.h"
// #include <OpenGL/gl3.h>
// #include <OpenGL/gl3ext.h>
// #undef glTexImage3D
// #undef glTexSubImage3D
// #undef glActiveTexture

internal void r_ogl_os_mac_error_callback(int error, const char* description);
// global R_OGL_State *r_ogl_mac_state = 0;

#define GLX_CONTEXT_MAJOR_VERSION_ARB          0x2091
#define GLX_CONTEXT_MINOR_VERSION_ARB          0x2092
#define GLX_CONTEXT_FLAGS_ARB                  0x2094
#define GLX_CONTEXT_DEBUG_BIT_ARB              0x00000001
#define GLX_CONTEXT_FORWARD_COMPATIBLE_BIT_ARB 0x00000002

#endif // RENDER_OPENGL_MAC_H
