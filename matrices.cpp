#include <cmath>
#include <iostream>

//we're going to consider all matrices as float*, and read them as so
  // mat[i]fv, read mat[2][0] as matrix[2*i+0]
//ELEPHANT i think maybe we write them horizontally ?? fix later if not
//for now we'll consider all matrices as 4fv, calculating accordingly

float *projection_matrix(int w, int h) {
  float lr[2]; //left-right
  float bt[2]; //bottom-top
  float nf[2]; //near-far
  float ww = (float)w;
  float hh = (float)h;
  //first init our otho values
  lr[0] = -7.0f;
  lr[1] = 7.0f;
  bt[0] = -7.0f * hh / ww;
  bt[1] = 7.0f * hh / ww;
  nf[0] = -7.0f;
  nf[1] = 7.0f;
  //now ortho values are set up, we allocate our ortho float *
    //matrix 4fv, so size 4*4
  float *res = (float*)calloc(sizeof(float), 4*4);
  if (!res) { return NULL; }
  //and now we use those values to create our matrix !
    //below based on glOrtho explanation
  res[0] = 2.0f / (lr[1] - lr[0]);
  res[3] = - ((lr[0] + lr[1]) / (lr[1] - lr[0]));
  res[1 + 1*4] = 2.0f / (bt[1] - bt[0]);
  res[1 + 3*4] = - ((bt[0] + bt[1]) / (bt[1] - bt[0]));
  res[2 + 2*4] = -2.0f / (nf[1] - nf[0]);
  res[2 + 3*4] = - ((nf[0] + nf[1]) / (nf[1] - nf[0]));
  res[3 + 3*4] = 1.0f;
  return res;
}
