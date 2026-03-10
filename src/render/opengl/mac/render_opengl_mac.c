// Copyright (c) Epic Games Tools
// Licensed under the MIT license (https://opensource.org/license/mit/)

internal VoidProc *
r_ogl_os_load_procedure(char *name)
{
  VoidProc *result = (VoidProc *)glfwGetProcAddress(name);
  return NULL;
}

internal void
r_ogl_os_mac_error_callback(int error, const char* description)
{
    fprintf(stderr, "Error: %s\n", description);
}

internal void
r_ogl_os_init(CmdLine *cmdln)
{
  // Arena *arena = arena_alloc();
  // r_ogl_mac_state = push_array(arena, R_OGL_State, 1);
  // r_ogl_mac_state->arena = arena;

  glfwSetErrorCallback(r_ogl_os_mac_error_callback);
  if (!glfwInit()) {
    Temp scratch = scratch_begin(0, 0);
    String8 message = push_str8f(scratch.arena, "Could not execute glfwInit");
    os_graphical_message(1, str8_lit("Fatal Error"), message);
    os_abort(1);
    scratch_end(scratch);
  }
  glfwWindowHint (GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint (GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint (GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
  glfwWindowHint (GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
  glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
  //- adr: needed because of fuckyness
  // glfwWindowHint(GLFW_COCOA_RETINA_FRAMEBUFFER, GL_FALSE);

  glfwWindowHint(GLFW_VISIBLE, GLFW_FALSE);

  GLFWwindow* offscreen_context = glfwCreateWindow(640, 480, "", NULL, NULL);
  glfwMakeContextCurrent(offscreen_context);
  gladLoadGL(glfwGetProcAddress);
  glfwWindowHint(GLFW_VISIBLE, GLFW_TRUE);
}

internal R_Handle
r_ogl_os_window_equip(OS_Handle os)
{
  printf("call equip\n");
  OS_MAC_Window *w = (OS_MAC_Window *)os.u64[0];
  glfwMakeContextCurrent(w->window);
  gladLoadGL(glfwGetProcAddress);
  glfwSwapInterval(1);

  //- rjf: build all shaders
  for EachEnumVal(R_OGL_ShaderKind, k)
  {
    // rjf: compile
    struct {GLenum type; String8 *src; GLuint out; String8 errors;} stages[] =
    {
      {GL_VERTEX_SHADER,   r_ogl_shader_kind_vshad_src_table[k]},
      {GL_FRAGMENT_SHADER, r_ogl_shader_kind_pshad_src_table[k]},
    };
    for EachElement(idx, stages)
    {
      stages[idx].out = glCreateShader(stages[idx].type);
      GLint src_size = stages[idx].src->size;
      glShaderSource(stages[idx].out, 1, (char **)&stages[idx].src->str, &src_size);

      glCompileShader(stages[idx].out);
      GLint info_log_length = 0;
      GLint status = 0;
      glGetShaderiv(stages[idx].out, GL_COMPILE_STATUS, &status);
      glGetShaderiv(stages[idx].out, GL_INFO_LOG_LENGTH, &info_log_length);
      if(info_log_length != 0)
      {
        stages[idx].errors.str = push_array(r_ogl_state->arena, U8, info_log_length+1);
        stages[idx].errors.size = info_log_length;
        glGetShaderInfoLog(stages[idx].out, info_log_length, 0, (char *)stages[idx].errors.str);
        printf("ERROR: %s\n", stages[idx].errors.str);
      }
      raddbg_pin(text(stages[idx].errors.str));
    }
    
    // rjf: attach compilations to program
    GLuint program = glCreateProgram();
    for EachElement(idx, stages)
    {
      glAttachShader(program, stages[idx].out);
    }
    
    // rjf: bind inputs
    R_OGL_AttributeArray inputs = r_ogl_shader_kind_input_attributes_table[k];
    for EachIndex(idx, inputs.count)
    {
      glBindAttribLocation(program, inputs.v[idx].index, (char *)inputs.v[idx].name.str);
    }
    
    // rjf: bind outputs
    R_OGL_AttributeArray outputs = r_ogl_shader_kind_output_attributes_table[k];
    for EachIndex(idx, outputs.count)
    {
      glBindFragDataLocation(program, outputs.v[idx].index, (char *)outputs.v[idx].name.str);
    }
    
    // rjf: link / validate / store
    glLinkProgram(program);
    glValidateProgram(program);
    r_ogl_state->shaders[k] = program;
  }
  
  //- rjf: set up built-in resources
  glGenVertexArrays(1, &r_ogl_state->all_purpose_vao);
  glGenBuffers(1, &r_ogl_state->scratch_buffer_64kb);
  glBindBuffer(GL_ARRAY_BUFFER, r_ogl_state->scratch_buffer_64kb);
  glBufferData(GL_ARRAY_BUFFER, KB(64), 0, GL_DYNAMIC_DRAW);
  glBindBuffer(GL_ARRAY_BUFFER, 0);
  glGenTextures(1, &r_ogl_state->white_texture);
  glBindTexture(GL_TEXTURE_2D, r_ogl_state->white_texture);
  U32 white_pixel = 0xffffffff;
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, &white_pixel);
  glEnable(GL_FRAMEBUFFER_SRGB);

  R_Handle result = {0};
  return result;
}

internal void
r_ogl_os_window_unequip(OS_Handle os, R_Handle r)
{
  
}

internal void
r_ogl_os_select_window(OS_Handle os, R_Handle r)
{
  OS_MAC_Window *w = (OS_MAC_Window *)os.u64[0];
}

internal void
r_ogl_os_window_swap(OS_Handle os, R_Handle r)
{

  OS_MAC_Window *w = (OS_MAC_Window *)os.u64[0];
  glfwSwapBuffers(w->window);
}
