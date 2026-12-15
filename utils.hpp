#ifndef UTILS_HPP
# define UTILS_HPP

# include "base.hpp"
# include <cmath>

void normalize(float *n);
void normal_calc(float *n, float *a, float *b, float *c);
float *vecdup(float *v);
void normals(float *n, float *u, float *v);
void free_tab(char **tab);

#endif
