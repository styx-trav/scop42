#include "Manager_bonus.hpp"

Manager::Manager(int win) {
  shader = NULL;
  tex = NULL;
  obj = NULL;
  window = win;
  status = false;
  istex = 0;
  light_source[0] = 0.0f;
  light_source[1] = 0.0f;
  light_source[2] = 1.0f;
}

Manager::~Manager() {
  if (shader)
    delete shader;
  if (tex)
    delete tex;
  if (obj)
    delete obj;
  if (window != -1)
    glutDestroyWindow(window);
}

Manager::Manager(Manager &other) { if (this == &other) { window = -1; } }

Manager &Manager::operator=(Manager &other) { if (this != &other) { window = -1; } return *this; }

static bool set_vaps() {
  //position first
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)0);
  if (glGetError() != GL_NO_ERROR) {
    std::cout << "error vap\n";
    return false;
  }
  glEnableVertexAttribArray(0);
  if (glGetError() != GL_NO_ERROR) {
    std::cout << "error enable vap\n";
    return false;
  }
  
  std::cout << "shader position attributed\n";
  
  //then the normal
  glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *) (3*sizeof(float)));
  if (glGetError() != GL_NO_ERROR) {
    std::cout << "error vap\n";
    return false;
  }
  glEnableVertexAttribArray(1);
  if (glGetError() != GL_NO_ERROR) {
    std::cout << "error enable vap\n";
    return false;
  }
  
  std::cout << "shader normal attributed\n";
  
  //and then the texture
  glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *) (6*sizeof(float)));
  if (glGetError() != GL_NO_ERROR) {
    std::cout << "error vap\n";
    return false;
  }
  glEnableVertexAttribArray(2);
  if (glGetError() != GL_NO_ERROR) {
    std::cout << "error enable vap\n";
    return false;
  }
  
  std::cout << "shader texcoord attributed\n";
  return true;
}

bool Manager::init(char *objfile, char *v_sfile, char *f_sfile, char *texfile) {
  if (window <= 0)
    return false;
  tex = new Texture;
  if (!tex->init(texfile))
    return false;
  obj = new Object(objfile);
  if (obj->empty()) {
    std::cout << "no vertices or indexes read in the obj file\n";
    return false;
  }
  if (!obj->init())
    return false;
  if (!set_vaps())
    return false;
  shader = new Shaders;
  if (!shader->set_shaderpgm(v_sfile, f_sfile))
    return false;
  shader->use();
  glUniform3fv(glGetUniformLocation(shader->shaderpgm, "light"), 1, this->light_source);
  if (glGetError() != GL_NO_ERROR) {
    std::cout << "error light setup (gluniform)\n";
    return false;
  }
  return true;
}

//texture to color to gray-scale
bool Manager::texture_switch() {
  istex++;
  if (istex == 3)
    istex = 0;
  switch (istex) {
    case 0:
      obj->add_greycoords();
      glUniform1i(glGetUniformLocation(shader->shaderpgm, "istex"), 0);
      break ;
    case 1:
      obj->add_texcoords();
      glUniform1i(glGetUniformLocation(shader->shaderpgm, "istex"), 1);
      break ;
    case 2:
      glUniform1i(glGetUniformLocation(shader->shaderpgm, "istex"), 2);
      break ;
    default:
      break ;
  }
  if (glGetError() != GL_NO_ERROR) {
    std::cout << "error tex switch (gluniform)\n";
    return false;
  }
  return true;
}

//to move the light source left, right, up or down
bool Manager::light_switch(int dir, float step) {
  light_source[dir] += 4 * step;
  glUniform3fv(glGetUniformLocation(shader->shaderpgm, "light"), 1, this->light_source);
  if (glGetError() != GL_NO_ERROR) {
    std::cout << "error light update (gluniform)\n";
    return false;
  }
  return true;
}

bool Manager::display() { return obj->display(); }

int Manager::getPgm() { return shader->shaderpgm; }
