#include "Texture.hpp"

Texture::Texture() {
  t = 0;
  status = false;
}

Texture::~Texture() {
  if (status)
    glDeleteTextures(1, &t);
}

Texture::Texture(Texture &other) { if (this == &other) { t = -1; } }

Texture &Texture::operator=(Texture &other) { if (this != &other) { t = -1; } return *this; }

# ifndef STB_IMAGE_IMPLEMENTATION
#  define STB_IMAGE_IMPLEMENTATION //to activate the stbi header lib
#  include "stb_image.h"
# endif
bool Texture::init(char *filename) {
  glGenTextures(1, &t);
  if (glGetError() != GL_NO_ERROR) {
    std::cout << "error gen texture\n";
    return false;
  }
  glActiveTexture(GL_TEXTURE0);
  glBindTexture(GL_TEXTURE_2D, t);
  if (glGetError() != GL_NO_ERROR) {
    std::cout << "error bind texture\n";
    return false;
  }
  
  //texture parameters :: if a pixel is out of image, repeat
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
  //pixelated extrapolation upon stretching
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  //other parameters are kept default
  
  int w,h,n;
  unsigned char *data = stbi_load(filename, &w, &h, &n, 0);
  if (!data) {
    std::cout << "error texture read\n";
    return false;
  }
  if (n < 3) {
    std::cout << "texture has less than rgb channels\n";
    stbi_image_free(data);
    return false;
  }
  if (n == 4)
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, w, h-2, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
  else
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, w, h-2, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
  stbi_image_free(data);
  if (glGetError() != GL_NO_ERROR) {
    std::cout << "error texparameters, teximage2d\n";
    return false;
  }
  glGenerateMipmap(GL_TEXTURE_2D);
  if (glGetError() != GL_NO_ERROR) {
    std::cout << "error generate mipmap\n";
    return false;
  }
  
  std::cout << "texture minmap successfully activated\n";
  return true;
}
