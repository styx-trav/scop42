#include "utils.hpp"

//get the vector size between two vertices
float vec_size(float *a, float *b) {
  float x,y,z;
  x = b[0] - a[0];
  y = b[1] - a[1];
  z = b[2] - a[2];
  return (sqrt(x*x+y*y+z*z));
}

//divides a vector by its length so now vec.length == 1
void normalize(float *n) {
  float sizer = sqrt(n[0] * n[0] + n[1] * n[1] + n[2] * n[2]);
  if (sizer > 0.0f) {
    n[0] /= sizer;
    n[1] /= sizer;
    n[2] /= sizer;
  }
  return ;
}

//calculates a triangle face normal based on its three vertices
void normal_calc(float *n, float *a, float *b, float *c, bool norm) {
  unsigned int x = 0;
  unsigned int y = 1;
  unsigned int z = 2;
  float u[3];
  float v[3];
  //set up the u = b-a and v = c-a vectors
  u[x] = b[x] - a[x];
  u[y] = b[y] - a[y];
  u[z] = b[z] - a[z];
  v[x] = c[x] - a[x];
  v[y] = c[y] - a[y];
  v[z] = c[z] - a[z];
  //then the normal vector calculation
  n[x] = u[y] * v[z] - u[z] * v[y];
  n[y] = u[z] * v[x] - u[x] * v[z];
  n[z] = u[x] * v[y] - u[y] * v[x];
  //and normalization
  if (norm)
    normalize(n);
}

float *vecdup(float *v) {
  float *res = (float*)calloc(sizeof(float), 3);
  if (!res) { return res; }
  for (int i = 0; i != 3; i++) {
    res[i] = v[i];
  }
  return res;
}

void normals(float *n, float *u, float *v) {
  int x = 0;
  int y = 1;
  int z = 2;
  n[x] = u[y] * v[z] - u[z] * v[y];
  n[y] = u[z] * v[x] - u[x] * v[z];
  n[z] = u[x] * v[y] - u[y] * v[x];
  return ;
}

void free_tab(char **tab) {
  unsigned int i = 0;
  while (tab && tab[i]) {
    free(tab[i]);
    i++;
  }
  if (tab) { free(tab); }
}
