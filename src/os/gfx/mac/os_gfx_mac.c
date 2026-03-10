// Copyright (c) Epic Games Tools
// Licensed under the MIT license (https://opensource.org/license/mit/)

////////////////////////////////
//~ rjf: Helpers

#include "os/gfx/mac/os_gfx_mac.h"
internal void
os_mac_key_callback(GLFWwindow* w, int key, int scancode, int action, int mods)
{
  //- adr: flags
  OS_Modifiers modifiers = 0;
  if (mods & GLFW_MOD_SHIFT) {modifiers |= OS_Modifier_Shift; }
  if (mods & GLFW_MOD_CONTROL) {modifiers |= OS_Modifier_Ctrl; }
  if (mods & GLFW_MOD_ALT) {modifiers |= OS_Modifier_Alt; }
  // rjf: map keycode -> keysym & codepoint
  OS_Key os_key = 0;
  B32 is_right_sided = 0;

  switch(key)
  {
    default:
      {
        if(0){
        } else if(GLFW_KEY_F1 <= key && key <= GLFW_KEY_F24) {
          key = (OS_Key)(OS_Key_F1 + (key - GLFW_KEY_F1));
        } else if(GLFW_KEY_0 <= key && key <= GLFW_KEY_9) {
          key = OS_Key_0 + (key - GLFW_KEY_0);
        }
      }
      break;
    case GLFW_KEY_ESCAPE:{key = OS_Key_Esc;};break;
    case GLFW_KEY_BACKSPACE:{key = OS_Key_Backspace;}break;
    case GLFW_KEY_DELETE:{key = OS_Key_Delete;}break;
    case GLFW_KEY_ENTER:{key = OS_Key_Return;}break;
    case GLFW_KEY_PAUSE:{key = OS_Key_Pause;}break;
    case GLFW_KEY_TAB:{key = OS_Key_Tab;}break;
    case GLFW_KEY_LEFT:{key = OS_Key_Left;}break;
    case GLFW_KEY_RIGHT:{key = OS_Key_Right;}break;
    case GLFW_KEY_UP:{key = OS_Key_Up;}break;
    case GLFW_KEY_DOWN:{key = OS_Key_Down;}break;
    case GLFW_KEY_HOME:{key = OS_Key_Home;}break;
    case GLFW_KEY_END:{key = OS_Key_End;}break;
    case GLFW_KEY_PAGE_UP:{key = OS_Key_PageUp;}break;
    case GLFW_KEY_PAGE_DOWN:{key = OS_Key_PageDown;}break;
    case GLFW_KEY_LEFT_ALT:{ key = OS_Key_Alt; }break;
    case GLFW_KEY_RIGHT_ALT:{ key = OS_Key_Alt; is_right_sided = 1;}break;
    case GLFW_KEY_LEFT_SHIFT:{ key = OS_Key_Shift; }break;
    case GLFW_KEY_RIGHT_SHIFT:{ key = OS_Key_Shift; is_right_sided = 1;}break;
    case GLFW_KEY_LEFT_CONTROL:{ key = OS_Key_Ctrl; }break;
    case GLFW_KEY_RIGHT_CONTROL:{ key = OS_Key_Ctrl; is_right_sided = 1;}break;
    case GLFW_KEY_MINUS:{key = OS_Key_Minus;}break;
    case GLFW_KEY_EQUAL:{key = OS_Key_Equal;}break;
    case GLFW_KEY_LEFT_BRACKET:{key = OS_Key_LeftBracket;}break;
    case GLFW_KEY_RIGHT_BRACKET:{key = OS_Key_RightBracket;}break;
    case GLFW_KEY_SEMICOLON:{key = OS_Key_Semicolon;}break;
    case GLFW_KEY_APOSTROPHE:{key = OS_Key_Quote;}break;
    case GLFW_KEY_PERIOD:{key = OS_Key_Period;}break;
    case GLFW_KEY_COMMA:{key = OS_Key_Comma;}break;
    case GLFW_KEY_SLASH:{key = OS_Key_Slash;}break;
    case GLFW_KEY_BACKSLASH:{key = OS_Key_BackSlash;}break;
    case GLFW_KEY_A:{key = OS_Key_A;}break;
    case GLFW_KEY_B:{key = OS_Key_B;}break;
    case GLFW_KEY_C:{key = OS_Key_C;}break;
    case GLFW_KEY_D:{key = OS_Key_D;}break;
    case GLFW_KEY_E:{key = OS_Key_E;}break;
    case GLFW_KEY_F:{key = OS_Key_F;}break;
    case GLFW_KEY_G:{key = OS_Key_G;}break;
    case GLFW_KEY_H:{key = OS_Key_H;}break;
    case GLFW_KEY_I:{key = OS_Key_I;}break;
    case GLFW_KEY_J:{key = OS_Key_J;}break;
    case GLFW_KEY_K:{key = OS_Key_K;}break;
    case GLFW_KEY_L:{key = OS_Key_L;}break;
    case GLFW_KEY_M:{key = OS_Key_M;}break;
    case GLFW_KEY_N:{key = OS_Key_N;}break;
    case GLFW_KEY_O:{key = OS_Key_O;}break;
    case GLFW_KEY_P:{key = OS_Key_P;}break;
    case GLFW_KEY_Q:{key = OS_Key_Q;}break;
    case GLFW_KEY_R:{key = OS_Key_R;}break;
    case GLFW_KEY_S:{key = OS_Key_S;}break;
    case GLFW_KEY_T:{key = OS_Key_T;}break;
    case GLFW_KEY_U:{key = OS_Key_U;}break;
    case GLFW_KEY_V:{key = OS_Key_V;}break;
    case GLFW_KEY_W:{key = OS_Key_W;}break;
    case GLFW_KEY_X:{key = OS_Key_X;}break;
    case GLFW_KEY_Y:{key = OS_Key_Y;}break;
    case GLFW_KEY_Z:{key = OS_Key_Z;}break;
    case GLFW_KEY_SPACE:{key = OS_Key_Space;}break;
  }
  OS_MAC_Window *window = os_mac_window_from_glfwwindow(w);
  Arena *event_arena = os_mac_gfx_state->event_arena;
  OS_EventList *events = &os_mac_gfx_state->events;
  OS_EventKind kind = OS_EventKind_Press;
  if (action == GLFW_PRESS || action == GLFW_REPEAT) {
    kind = OS_EventKind_Press;
  } else if (action == GLFW_RELEASE) {
    kind = OS_EventKind_Release;
  }
  {
    OS_Event *e = os_event_list_push_new(event_arena, events, kind);
    e->window.u64[0] = (U64)window;
    e->modifiers = modifiers;
    e->key = key;
    e->right_sided = is_right_sided;
  }
}

internal void
os_mac_char_callback(GLFWwindow* w, unsigned int codepoint)
{
  OS_MAC_Window *window = os_mac_window_from_glfwwindow(w);
  Arena *event_arena = os_mac_gfx_state->event_arena;
  OS_EventList *events = &os_mac_gfx_state->events;
  if(codepoint != 0 && (codepoint >= 32 || codepoint == '\t'))
  {
    OS_Event *e = os_event_list_push_new(event_arena, events, OS_EventKind_Text);
    e->window.u64[0] = (U64)window;
    e->character = codepoint;
  }
}

internal void
os_mac_char_mod_callback(GLFWwindow* w,  unsigned int codepoint, int mods)
{
  os_mac_char_callback(w, codepoint);
  // OS_MAC_Window *window = os_mac_window_from_glfwwindow(w);
  // Arena *event_arena = os_mac_gfx_state->event_arena;
  // OS_Modifiers modifiers = 0;
  // if (mods & GLFW_MOD_SHIFT) {modifiers |= OS_Modifier_Shift; }
  // if (mods & GLFW_MOD_CONTROL) {modifiers |= OS_Modifier_Ctrl; }
  // if (mods & GLFW_MOD_ALT) {modifiers |= OS_Modifier_Alt; }
}

internal void
os_mac_mouse_button_callback(GLFWwindow* w, int button, int action, int mods)
{
  OS_MAC_Window *window = os_mac_window_from_glfwwindow(w);
  Arena *event_arena = os_mac_gfx_state->event_arena;
  OS_EventList *events = &os_mac_gfx_state->events;

  OS_Modifiers modifiers = 0;
  if (mods & GLFW_MOD_SHIFT) {modifiers |= OS_Modifier_Shift; }
  if (mods & GLFW_MOD_CONTROL) {modifiers |= OS_Modifier_Ctrl; }
  if (mods & GLFW_MOD_ALT) {modifiers |= OS_Modifier_Alt; }
  // rjf: map button -> OS_Key
  OS_Key key = OS_Key_Null;
  switch(button)
  {
    default:{}break;
    case GLFW_MOUSE_BUTTON_1:{key = OS_Key_LeftMouseButton;}break;
    case GLFW_MOUSE_BUTTON_2:{key = OS_Key_MiddleMouseButton;}break;
    case GLFW_MOUSE_BUTTON_3:{key = OS_Key_RightMouseButton;}break;
  }
  if(key != OS_Key_Null)
  {
    OS_Event *e = os_event_list_push_new(event_arena, events, action == GLFW_PRESS ? OS_EventKind_Press : OS_EventKind_Release);
    e->window.u64[0] = (U64)window;
    e->modifiers = modifiers;
    e->key = key;
    double xpos, ypos;
    glfwGetCursorPos(w, &xpos, &ypos);
    e->pos = v2f32((F32)xpos * OS_MAC_xscale, (F32)ypos * OS_MAC_yscale);
  }

}

internal void
os_mac_cursor_pos_callback(GLFWwindow* w, double xpos, double ypos)
{
  OS_MAC_Window *window = os_mac_window_from_glfwwindow(w);
  Arena *event_arena = os_mac_gfx_state->event_arena;
  OS_EventList *events = &os_mac_gfx_state->events;
  OS_Event *e = os_event_list_push_new(event_arena, events, OS_EventKind_MouseMove);
  e->window.u64[0] = (U64)window;
  e->pos.x = (F32)xpos * OS_MAC_xscale;
  e->pos.y = (F32)ypos * OS_MAC_yscale;
  glfwSetCursor(w, os_mac_gfx_state->cursors[os_mac_gfx_state->last_set_cursor]);
}

internal void
os_mac_cursor_enter_callback(GLFWwindow* w, int entered)
{
  OS_MAC_Window *window = os_mac_window_from_glfwwindow(w);
  Arena *event_arena = os_mac_gfx_state->event_arena;
}

internal void
os_mac_scroll_callback(GLFWwindow* w, double xoffset, double yoffset)
{
  OS_MAC_Window *window = os_mac_window_from_glfwwindow(w);
  Arena *event_arena = os_mac_gfx_state->event_arena;
  OS_EventList *events = &os_mac_gfx_state->events;
  OS_Event *e = os_event_list_push_new(event_arena, events, OS_EventKind_Scroll);
  e->window.u64[0] = (U64)window;
  e->modifiers = 0;
  e->delta = v2f32((F32)xoffset, (F32)yoffset);
  double xpos, ypos;
  glfwGetCursorPos(w, &xpos, &ypos);
  e->pos = v2f32((F32)xpos* OS_MAC_xscale, (F32)ypos * OS_MAC_yscale);
}

internal void
os_mac_focus_callback(GLFWwindow *w, int focused)
{
  if (focused == 0) {
    OS_MAC_Window *window = os_mac_window_from_glfwwindow(w);
    Arena *event_arena = os_mac_gfx_state->event_arena;
    OS_EventList *events = &os_mac_gfx_state->events;
    OS_Event *e = os_event_list_push_new(event_arena, events, OS_EventKind_WindowLoseFocus);
    e->window.u64[0] = (U64)window;
  }
}

internal void
os_mac_close_callback(GLFWwindow *w)
{
  OS_MAC_Window *window = os_mac_window_from_glfwwindow(w);
  Arena *event_arena = os_mac_gfx_state->event_arena;
  OS_EventList *events = &os_mac_gfx_state->events;
  OS_Event *e = os_event_list_push_new(event_arena, events, OS_EventKind_WindowClose);
  e->window.u64[0] = (U64)window;
}

internal OS_MAC_Window *
os_mac_window_from_glfwwindow(GLFWwindow *window)
{
  OS_MAC_Window *result = 0;
  for(OS_MAC_Window *w = os_mac_gfx_state->first_window; w != 0; w = w->next)
  {
    if(w->window == window)
    {
      result = w;
      break;
    }
  }
  return result;
}

////////////////////////////////
//~ rjf: @os_hooks Main Initialization API (Implemented Per-OS)

internal void
os_gfx_init(void)
{
  //- rjf: initialize basics
  Arena *arena = arena_alloc();
  os_mac_gfx_state = push_array(arena, OS_MAC_GfxState, 1);
  os_mac_gfx_state->arena = arena;

  Arena *event_arena = arena_alloc();
  os_mac_gfx_state->event_arena = event_arena;
  
  //- rjf: fill out gfx info
  os_mac_gfx_state->gfx_info.double_click_time = 0.5f;
  os_mac_gfx_state->gfx_info.caret_blink_time = 0.5f;
  os_mac_gfx_state->gfx_info.default_refresh_rate = 60.f;
  
  //- rjf: fill out cursors
  {
    struct
    {
      OS_Cursor cursor;
      unsigned int id;
    }
    map[] =
    {
      {OS_Cursor_Pointer,         GLFW_ARROW_CURSOR},
      {OS_Cursor_IBar,            GLFW_IBEAM_CURSOR},
      {OS_Cursor_LeftRight,       GLFW_RESIZE_EW_CURSOR},
      {OS_Cursor_UpDown,          GLFW_RESIZE_NS_CURSOR},
      {OS_Cursor_DownRight,       GLFW_RESIZE_NWSE_CURSOR},
      {OS_Cursor_UpRight,         GLFW_RESIZE_NESW_CURSOR},
      {OS_Cursor_UpDownLeftRight, GLFW_RESIZE_ALL_CURSOR},
      {OS_Cursor_HandPoint,       GLFW_POINTING_HAND_CURSOR},
      {OS_Cursor_Disabled,        GLFW_NOT_ALLOWED_CURSOR},
    };
    for EachElement(idx, map)
    {
      os_mac_gfx_state->cursors[map[idx].cursor] = glfwCreateStandardCursor(map[idx].id);
    }
  }
}

////////////////////////////////
//~ rjf: @os_hooks Graphics System Info (Implemented Per-OS)

internal OS_GfxInfo *
os_get_gfx_info(void)
{
  return &os_mac_gfx_state->gfx_info;
}

////////////////////////////////
//~ rjf: @os_hooks Clipboards (Implemented Per-OS)

internal void
os_set_clipboard_text(String8 string)
{
  OS_MAC_Window *os_window = os_mac_gfx_state->first_window;
  glfwSetClipboardString(os_window->window, (const char *)string.str);
}

internal String8
os_get_clipboard_text(Arena *arena)
{
  String8 result = {0};
  OS_MAC_Window *os_window = os_mac_gfx_state->first_window;
  const char *buffer = glfwGetClipboardString(os_window->window);
  if (buffer)
  {
      U64 size = cstring8_length(buffer);
      String8 string8 = str8(buffer, size);
      result = str8_copy(arena, string8);
  }

  return result;
}

////////////////////////////////
//~ rjf: @os_hooks Windows (Implemented Per-OS)

internal OS_Handle
os_window_open(Rng2F32 rect, OS_WindowFlags flags, String8 title)
{
  Vec2F32 resolution = dim_2f32(rect);
  
  //- rjf: allocate window
  OS_MAC_Window *w = os_mac_gfx_state->free_window;
  if(w)
  {
    SLLStackPop(os_mac_gfx_state->free_window);
  }
  else
  {
    w = push_array_no_zero(os_mac_gfx_state->arena, OS_MAC_Window, 1);
  }
  MemoryZeroStruct(w);
  DLLPushBack(os_mac_gfx_state->first_window, os_mac_gfx_state->last_window, w);
  
  //- rjf: attach name
  Temp scratch = scratch_begin(0, 0);
  String8 title_copy = push_str8_copy(scratch.arena, title);
  
  //- rjf: create window & equip with x11 info
  w->window = glfwCreateWindow(
                resolution.x,
                resolution.y,
                (char *)title_copy.str, 
                NULL, 
                NULL);
  scratch_end(scratch);
  glfwMakeContextCurrent(w->window);
  gladLoadGL(glfwGetProcAddress);
  glfwSwapInterval(1);
  glfwGetWindowContentScale(w->window, &OS_MAC_xscale, &OS_MAC_yscale);

  //- adr: attach handlers
  glfwSetKeyCallback(w->window, os_mac_key_callback);
  glfwSetCharCallback(w->window, os_mac_char_callback);
  glfwSetCharModsCallback(w->window, os_mac_char_mod_callback);
  glfwSetMouseButtonCallback(w->window, os_mac_mouse_button_callback);
  glfwSetCursorPosCallback(w->window, os_mac_cursor_pos_callback);
  glfwSetCursorEnterCallback(w->window, os_mac_cursor_enter_callback);
  glfwSetScrollCallback(w->window, os_mac_scroll_callback);
  glfwSetWindowFocusCallback(w->window, os_mac_focus_callback);
  glfwSetWindowCloseCallback(w->window, os_mac_close_callback);
  
  //- rjf: convert to handle & return
  OS_Handle handle = {(U64)w};
  return handle;
}

internal void
os_window_close(OS_Handle handle)
{
  if(os_handle_match(handle, os_handle_zero())) {return;}
  OS_MAC_Window *w = (OS_MAC_Window *)handle.u64[0];
  glfwDestroyWindow(w->window);
}

internal void
os_window_set_title(OS_Handle handle, String8 title)
{
  if(os_handle_match(handle, os_handle_zero())) {return;}
  Temp scratch = scratch_begin(0, 0);
  OS_MAC_Window *w = (OS_MAC_Window *)handle.u64[0];
  String8 title_copy = push_str8_copy(scratch.arena, title);
  glfwSetWindowTitle(w->window, (char *)title_copy.str);
  scratch_end(scratch);
}

internal void
os_window_first_paint(OS_Handle handle)
{
  if(os_handle_match(handle, os_handle_zero())) {return;}
}

internal void
os_window_focus(OS_Handle handle)
{
  if(os_handle_match(handle, os_handle_zero())) {return;}
  OS_MAC_Window *w = (OS_MAC_Window *)handle.u64[0];
  glfwFocusWindow(w->window);
}

internal B32
os_window_is_focused(OS_Handle handle)
{
  if(os_handle_match(handle, os_handle_zero())) {return 0;}
  OS_MAC_Window *w = (OS_MAC_Window *)handle.u64[0];
  B32 focused = glfwGetWindowAttrib(w->window, GLFW_FOCUSED);
  return focused;
}

internal B32
os_window_is_fullscreen(OS_Handle handle)
{
  if(os_handle_match(handle, os_handle_zero())) {return 0;}
  // TODO(rjf)
  return 0;
}

internal void
os_window_set_fullscreen(OS_Handle handle, B32 fullscreen)
{
  if(os_handle_match(handle, os_handle_zero())) {return;}
  // TODO(rjf)
}

internal B32
os_window_is_maximized(OS_Handle handle)
{
  if(os_handle_match(handle, os_handle_zero())) {return 0;}
  OS_MAC_Window *w = (OS_MAC_Window *)handle.u64[0];
  B32 maximized = glfwGetWindowAttrib(w->window, GLFW_MAXIMIZED);
  return maximized;
}

internal void
os_window_set_maximized(OS_Handle handle, B32 maximized)
{
  if(os_handle_match(handle, os_handle_zero())) {return;}
  // TODO(rjf)
}

internal B32
os_window_is_minimized(OS_Handle handle)
{
  if(os_handle_match(handle, os_handle_zero())) {return 0;}
  // TODO(rjf)
  return 0;
}

internal void
os_window_set_minimized(OS_Handle handle, B32 minimized)
{
  if(os_handle_match(handle, os_handle_zero())) {return;}
  // TODO(rjf)
}

internal void
os_window_bring_to_front(OS_Handle handle)
{
  if(os_handle_match(handle, os_handle_zero())) {return;}
  // TODO(rjf)
}

internal void
os_window_set_monitor(OS_Handle handle, OS_Handle monitor)
{
  if(os_handle_match(handle, os_handle_zero())) {return;}
  // TODO(rjf)
}

internal void
os_window_clear_custom_border_data(OS_Handle handle)
{
  if(os_handle_match(handle, os_handle_zero())) {return;}
  // TODO(rjf)
}

internal void
os_window_push_custom_title_bar(OS_Handle handle, F32 thickness)
{
  if(os_handle_match(handle, os_handle_zero())) {return;}
  // TODO(rjf)
}

internal void
os_window_push_custom_edges(OS_Handle handle, F32 thickness)
{
  if(os_handle_match(handle, os_handle_zero())) {return;}
  // TODO(rjf)
}

internal void
os_window_push_custom_title_bar_client_area(OS_Handle handle, Rng2F32 rect)
{
  if(os_handle_match(handle, os_handle_zero())) {return;}
  // TODO(rjf)
}

internal Rng2F32
os_rect_from_window(OS_Handle handle)
{
  if(os_handle_match(handle, os_handle_zero())) {return r2f32p(0, 0, 0, 0);}
  OS_MAC_Window *w = (OS_MAC_Window *)handle.u64[0];
  int xpos, ypos;
  glfwGetWindowPos(w->window, &xpos, &ypos);
  int width, height;
  glfwGetFramebufferSize(w->window, &width, &height);

  Rng2F32 result = r2f32p((F32)xpos, (F32)ypos, (F32)xpos + (F32)width, (F32)ypos + (F32)height);
  return result;
}

internal Rng2F32
os_client_rect_from_window(OS_Handle handle)
{
  OS_MAC_Window *w = (OS_MAC_Window *)handle.u64[0];
  int width, height;
  // glfwGetWindowSize(w->window, &width, &height);
  // printf("client_rect_from_window: win: %d %d\n", width, height);
  glfwGetFramebufferSize(w->window, &width, &height);
  Rng2F32 result = r2f32p(0, 0, (F32)width, (F32)height);
  return result;
}

internal F32
os_dpi_from_window(OS_Handle handle)
{
  // TODO(rjf)
  return 96.f;
}

////////////////////////////////
//~ rjf: @os_hooks Monitors (Implemented Per-OS)

internal OS_HandleArray
os_push_monitors_array(Arena *arena)
{
  OS_HandleArray result = {0};
  // TODO(rjf)
  return result;
}

internal OS_Handle
os_primary_monitor(void)
{
  OS_Handle result = {0};
  // TODO(rjf)
  return result;
}

internal OS_Handle
os_monitor_from_window(OS_Handle window)
{
  OS_Handle result = {0};
  // TODO(rjf)
  return result;
}

internal String8
os_name_from_monitor(Arena *arena, OS_Handle monitor)
{
  // TODO(rjf)
  return str8_zero();
}

internal Vec2F32
os_dim_from_monitor(OS_Handle monitor)
{
  // TODO(rjf)
  return v2f32(0, 0);
}

internal F32
os_dpi_from_monitor(OS_Handle monitor)
{
  // TODO(rjf)
  return 96.f;
}

////////////////////////////////
//~ rjf: @os_hooks Events (Implemented Per-OS)

internal void
os_send_wakeup_event(void)
{
  // TODO(rjf)
}

internal OS_EventList
os_get_events(Arena *arena, B32 wait)
{
  OS_EventList evts = {0};
  if (wait) {
    glfwWaitEvents();
  } else {
    glfwPollEvents();
  }
  for(OS_Event *s = os_mac_gfx_state->events.first; s != 0; s = s->next)
  {
    OS_Event *d = push_array(arena, OS_Event, 1);
    MemoryCopyStruct(d, s);
    d->strings = str8_list_copy(arena, &s->strings);
    DLLPushBack(evts.first, evts.last, d);
    evts.count += 1;
  }
  return evts;
}

internal OS_Modifiers
os_get_modifiers(void)
{
  // TODO(rjf)
  return 0;
}

internal B32
os_key_is_down(OS_Key key)
{
  // TODO(rjf)
  return 0;
}

internal Vec2F32
os_mouse_from_window(OS_Handle handle)
{
  if(os_handle_match(handle, os_handle_zero())) {return v2f32(0, 0);}
  OS_MAC_Window *w = (OS_MAC_Window *)handle.u64[0];
  Vec2F32 result = {0};
  {
    double xpos, ypos;
    glfwGetCursorPos(w->window, &xpos, &ypos);
    {
      result.x = xpos * OS_MAC_xscale;
      result.y = ypos * OS_MAC_yscale;
    }
  }
  return result;
}

////////////////////////////////
//~ rjf: @os_hooks Cursors (Implemented Per-OS)

internal void
os_set_cursor(OS_Cursor cursor)
{
  os_mac_gfx_state->last_set_cursor = cursor;
}

////////////////////////////////
//~ rjf: @os_hooks Native User-Facing Graphical Messages (Implemented Per-OS)

internal void
os_graphical_message(B32 error, String8 title, String8 message)
{
  if(error)
  {
    fprintf(stderr, "[X] ");
  }
  fprintf(stderr, "%.*s\n", str8_varg(title));
  fprintf(stderr, "%.*s\n\n", str8_varg(message));
}

internal String8
os_graphical_pick_file(Arena *arena, String8 initial_path)
{
  return str8_zero();
}

////////////////////////////////
//~ rjf: @os_hooks Shell Operations

internal void
os_show_in_filesystem_ui(String8 path)
{
  // TODO(rjf)
}

internal void
os_open_in_browser(String8 url)
{
  // TODO(rjf)
}
