#include "scop.hpp"
//ELEPHANT include
#ifndef STB_IMAGE_IMPLEMENTATION
# define STB_IMAGE_IMPLEMENTATION //to activate the stbi header lib
# include "stb_image.h"
#endif

void normals(float *n, float *u, float *v) {
  int x = 0;
  int y = 1;
  int z = 2;
  n[x] = u[y] * v[z] - u[z] * v[y];
  n[y] = u[z] * v[x] - u[x] * v[z];
  n[z] = u[x] * v[y] - u[y] * v[x];
  return ;
}

void normalize(float *n) {
  float sizer = sqrt(n[0] * n[0] + n[1] * n[1] + n[2] * n[2]);
  if (sizer > 0.0f) {
    n[0] /= sizer;
    n[1] /= sizer;
    n[2] /= sizer;
  }
  return ;
}

bool set_texture(int *t, char *filename) {
  unsigned int err;
  glGenTextures(1, t);
  err = glGetError();
  if (err != GL_NO_ERROR) {
    std::cout << "error gen texture ";
    if (err == GL_INVALID_VALUE) { std::cout << "1\n"; }
    else if (err == GL_INVALID_OPERATION) { std::cout << "2\n"; }
    return false;
  }
  glActiveTexture(GL_TEXTURE0);
  glBindTexture(GL_TEXTURE_2D, *t);
  err = glGetError();
  if (err != GL_NO_ERROR) {
    std::cout << "error bind texture ";
    if (err == GL_INVALID_VALUE) { std::cout << "1\n"; }
    else if (err == GL_INVALID_OPERATION) { std::cout << "2\n"; }
    return false;
  }
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  int w,h,n;
  unsigned char *data = stbi_load(filename, &w, &h, &n, 0);
  if (!data) { std::cout << "error texture read\n"; return false; }
  std::cout << "texture loaded into data, nc == " << n << std::endl;
  if (n == 4)
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
  else
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, w, h-2, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
  stbi_image_free(data);
  err = glGetError();
  if (err != GL_NO_ERROR) {
    std::cout << "error texparameter -> teximage2d ";
    if (err == GL_INVALID_VALUE) { std::cout << "1\n"; }
    else if (err == GL_INVALID_OPERATION) { std::cout << "2\n"; }
    return false;
  }
  glGenerateMipmap(GL_TEXTURE_2D);
  err = glGetError();
  if (err != GL_NO_ERROR) {
    std::cout << "error generate mipmap ";
    if (err == GL_INVALID_VALUE) { std::cout << "1\n"; }
    else if (err == GL_INVALID_OPERATION) { std::cout << "2\n"; }
    return false;
  }
  
  std::cout << "minmap activated\n";
  return true;
}

bool set_vaps() {
  unsigned int err;
  //position first
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *)0);
  err = glGetError();
  if (err != GL_NO_ERROR) {
    std::cout << "error vap ";
    if (err == GL_INVALID_ENUM) { std::cout << "0\n"; }
    else if (err == GL_INVALID_VALUE) { std::cout << "1\n"; }
    else if (err == GL_INVALID_OPERATION) { std::cout << "2\n"; }
    return false;
  }
  glEnableVertexAttribArray(0);
  err = glGetError();
  if (err != GL_NO_ERROR) {
    std::cout << "error enable vap ";
    if (err == GL_INVALID_VALUE) { std::cout << "1\n"; }
    else if (err == GL_INVALID_OPERATION) { std::cout << "2\n"; }
    return false;
  }
  
  std::cout << "shader position attributed\n";
  
  //then the normal
  glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *) (3*sizeof(float)));
  err = glGetError();
  if (err != GL_NO_ERROR) {
    std::cout << "error vap ";
    if (err == GL_INVALID_ENUM) { std::cout << "0\n"; }
    else if (err == GL_INVALID_VALUE) { std::cout << "1\n"; }
    else if (err == GL_INVALID_OPERATION) { std::cout << "2\n"; }
    return false;
  }
  glEnableVertexAttribArray(1);
  err = glGetError();
  if (err != GL_NO_ERROR) {
    std::cout << "error enable vap ";
    if (err == GL_INVALID_VALUE) { std::cout << "1\n"; }
    else if (err == GL_INVALID_OPERATION) { std::cout << "2\n"; }
    return false;
  }
  
  std::cout << "shader normal attributed\n";
  
  //and then the texture
  glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void *) (6*sizeof(float)));
  err = glGetError();
  if (err != GL_NO_ERROR) {
    std::cout << "error vap ";
    if (err == GL_INVALID_ENUM) { std::cout << "0\n"; }
    else if (err == GL_INVALID_VALUE) { std::cout << "1\n"; }
    else if (err == GL_INVALID_OPERATION) { std::cout << "2\n"; }
    return false;
  }
  glEnableVertexAttribArray(2);
  err = glGetError();
  if (err != GL_NO_ERROR) {
    std::cout << "error enable vap ";
    if (err == GL_INVALID_VALUE) { std::cout << "1\n"; }
    else if (err == GL_INVALID_OPERATION) { std::cout << "2\n"; }
    return false;
  }
  
  std::cout << "shader texcoord attributed\n";
  return true;
}
