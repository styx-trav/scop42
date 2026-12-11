#include <unistd.h>
#include <iostream>
#include "Object.hpp"

float *projection_matrix(int w, int h);

int win = 0;
Object *obj = NULL;

void disp() {
  //obj->rotate();
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  glLoadIdentity();
  obj->display();
  glFlush();
  //usleep(3000);
}

void mykey(unsigned char key, int x, int y) {
  (void)x;
  (void)y;
  double a = 0.05;
  if (key == 'a' || key == 'A') {
    obj->rotatez(-a);
    disp();
  }
  else if (key == 'e' || key == 'E') {
    obj->rotatez(a);
    disp();
  }
  else if (key == 'w' || key == 'W') {
    obj->rotatex(-a);
    disp();
  }
  else if (key == 'c' || key == 'C') {
    obj->rotatex(a);
    disp();
  }
  else if (key == 't' || key == 'T') {
    obj->rotatey(-a);
    disp();
  }
  else if (key == 'u' || key == 'U') {
    obj->rotatey(a);
    disp();
  }
  else if (key == 'o' || key == 'O') {
    obj->tr_y(a);
    disp();
  }
  else if (key == 'l' || key == 'L') {
    obj->tr_y(-a);
    disp();
  }
  else if (key == 'k' || key == 'K') {
    obj->tr_x(-a);
    disp();
  }
  else if (key == 'm' || key == 'M') {
    obj->tr_x(a);
    disp();
  }
  else if (key == '+') {
    obj->tr_z(-a);
    disp();
  }
  else if (key == '-') {
    obj->tr_z(a);
    disp();
  }
  else if (key == 'h' || key == 'H') {
    //obj->tex = !obj->tex;
    if (!obj->texture_switch())
      { delete obj; exit(0); }
    disp();
  }
  else if (key == 'x' || key == 'X') { delete obj; glutDestroyWindow(win); exit(0); }
}

void  my_shaper(int w, int h) {
  glViewport(0, 0, w, h);
  float *mat = projection_matrix(w,h);
  if (mat) {
    glUniformMatrix4fv(glGetUniformLocation(obj->shaderpgm, "projection"), 1, GL_FALSE, mat);
    free(mat);
  }
  disp();
}

int main(int argc, char **argv) {
  obj = new Object((char *)"42.obj");
  if (obj->empty()) { printf("unsuccessful obj read\n"); return 0; }
  obj->adjust_range();
  obj->edge_sharpening();
  glutInit(&argc, argv);
  glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB | GLUT_DEPTH);
  glutInitWindowSize(600, 600);
  win = glutCreateWindow("Attempt1");
  glEnable(GL_CULL_FACE);
  glEnable(GL_DEPTH_TEST);
  glutReshapeFunc(&my_shaper);
  glutDisplayFunc(&disp);
  glutKeyboardFunc(&mykey);
  if (!obj->tester()) { delete obj; glutDestroyWindow(win); return 0; }
  obj->add_tex();
  //obj->read();
  glUseProgram(obj->shaderpgm);
  glUniform1i(glGetUniformLocation(obj->shaderpgm, "ourTex"), 0);
  glUniform1i(glGetUniformLocation(obj->shaderpgm, "istex"), 0);
  glutMainLoop();
}
