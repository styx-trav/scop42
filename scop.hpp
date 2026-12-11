#ifndef SCOP_HPP
# define SCOP_HPP
# include <cmath>
# include <iostream>




void normals(float *n, float *u, float *v);
  //takes u, v and fills n their normal vec3f
void normalize(float *n); //cmath
  //takes a vec3f and normalizes it (vec.length == 1)

bool set_vaps(); //gl
  //vertex attrib pointers setup
bool set_texture(int *t, char *filename); //gl, sbti
  //sets the image from filename to the GL_2D_TEXTURE through t

#endif
