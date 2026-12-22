#include "aux_bonus.hpp"

//to exit
void exit_all() {
  if (m) { delete m; }
  exit(0);
}

//automatic redisplay
void disp() {
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  if (!m->display())
    exit_all();
  glFlush();
}

//key handling tree
void mykey(unsigned char key, int x, int y) {
  (void)x;
  (void)y;
  Object *obj = m->obj;
  double a = 0.05;
  switch (key) {
    case 'a':
      obj->rotatez(-a);
      break ;
    case 'd':
      obj->rotatez(a);
      break ;
    case 'z':
      obj->rotatex(-a);
      break ;
    case 'c':
      obj->rotatex(a);
      break ;
    case 't':
      obj->rotatey(-a);
      break ;
    case 'u':
      obj->rotatey(a);
      break ;
    case 'i':
      obj->tr_y(a);
      break ;
    case 'k':
      obj->tr_y(-a);
      break ;
    case 'j':
      obj->tr_x(-a);
      break ;
    case 'l':
      obj->tr_x(a);
      break ;
    case '+':
      obj->tr_z(-a);
      break ;
    case '-':
      obj->tr_z(a);
      break ;
    case 'h':
      if (!m->texture_switch())
        exit_all();
      break ;
    case '4':
      m->light_switch(0, -a);
      break ;
    case '6':
      m->light_switch(0, a);
      break ;
    case '8':
      m->light_switch(1, a);
      break ;
    case '2':
      m->light_switch(1, -a);
      break ;
    case 'x':
      exit_all();
    default:
      break ;
  }
  disp();
}

static float *projection_matrix(int w, int h) {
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

//updates screen size
void reshaper(int w, int h) {
  //resizes the screen to (w,h)
  glViewport(0, 0, w, h);
  //updates the projection matrix
  //to map our environment (-7,7->x,y,z) to our new screen size
  float *mat = projection_matrix(w,h);
  if (!mat) {
    std::cout << "error malloc\n";
    exit_all();
  }
  glUniformMatrix4fv(glGetUniformLocation(m->getPgm(), "projection"), 1, GL_FALSE, mat);
  free(mat);
  if (glGetError() != GL_NO_ERROR) {
    std::cout << "error uniform matrix\n";
    exit_all();
  }
  disp();
}
