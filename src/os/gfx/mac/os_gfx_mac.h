// Copyright (c) Epic Games Tools
// Licensed under the MIT license (https://opensource.org/license/mit/)

#ifndef OS_GFX_MAC_H
#define OS_GFX_MAC_H

// #define GLFW_INCLUDE_GLCOREARB
// #define GLFW_INCLUDE_GLEXT
// #define GL3_PROTOTYPES
#define GLAD_GL_IMPLEMENTATION
#include "glad.h"
#define GLFW_INCLUDE_NONE
#include "GLFW/glfw3.h"
#define GLFW_EXPOSE_NATIVE_COCOA

////////////////////////////////
//~ rjf: Includes

////////////////////////////////
//~ rjf: Window State

typedef struct OS_MAC_Window OS_MAC_Window;
struct OS_MAC_Window
{
  OS_MAC_Window *next;
  OS_MAC_Window *prev;
  GLFWwindow *window;
};

////////////////////////////////
//~ rjf: State Bundle

typedef struct OS_MAC_GfxState OS_MAC_GfxState;
struct OS_MAC_GfxState
{
  Arena *arena;

  Arena *event_arena;
  OS_EventList events;
  
  OS_MAC_Window *first_window;
  OS_MAC_Window *last_window;
  OS_MAC_Window *free_window;
  GLFWcursor *cursors[OS_Cursor_COUNT];
  OS_Cursor last_set_cursor;
  OS_GfxInfo gfx_info;
};

////////////////////////////////
//~ rjf: Globals

global OS_MAC_GfxState *os_mac_gfx_state = 0;
global float OS_MAC_xscale = 2.0;
global float OS_MAC_yscale = 2.0;

////////////////////////////////
//~ rjf: Helpers

internal OS_MAC_Window *os_mac_window_from_glfwwindow(GLFWwindow *window);
internal void os_mac_key_callback(GLFWwindow* window, int key, int scancode, int action, int mods);
internal void os_mac_char_callback(GLFWwindow* window, unsigned int codepoint);
internal void os_mac_char_mod_callback(GLFWwindow* window,  unsigned int codepoint, int mods);
internal void os_mac_mouse_button_callback(GLFWwindow* window, int button, int action, int mods);
internal void os_mac_cursor_pos_callback(GLFWwindow* window, double xpos, double ypos);
internal void os_mac_cursor_enter_callback(GLFWwindow* window, int entered);
internal void os_mac_scroll_callback(GLFWwindow* window, double xoffset, double yoffset);
internal void os_mac_focus_callback(GLFWwindow* window, int focused);
internal void os_mac_close_callback(GLFWwindow* window);

#endif // OS_GFX_LINUX_H
