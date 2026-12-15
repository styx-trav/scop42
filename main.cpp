#include "aux.hpp"

Manager *m = NULL;

int main(int argc, char **argv) {
  if (argc != 3) {
    std::cout << "Please provide exactly two arguments ::\nThe .obj object file name, and the texture image file name.\n";
    return 0;
  }
  glutInit(&argc, argv);
  if (glGetError() != GL_NO_ERROR) {
    std::cout << "error glut init\n";
    return 0;
  }
  //create a window :: "scop" (600x600), renders RGB and depth of field
  glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB | GLUT_DEPTH);
  glutInitWindowSize(600, 600);
  //pass the window to our manager for creation
  m = new Manager(glutCreateWindow("scop"));
  //cull face means counter clockwise faces are not rendered to the window (optimisation)
  glEnable(GL_CULL_FACE);
  //depth test is for foreground > background display
  glEnable(GL_DEPTH_TEST);
  //initial display
  glutDisplayFunc(&disp);
  //when the window widens/narrows/full-screens
  glutReshapeFunc(&reshaper);
  //key catch events
  glutKeyboardFunc(&mykey);
  //ELEPHANT :: couldnt fix
  //  clicking on the window 'x' button
  //  glutCloseFunc(&exit_al);
  //management init :: obj, shaders, texture
  if (!m->init(argv[1], (char*)"vertshader.glsl", (char*)"fragshader.glsl", argv[2]))
    exit_all();
  //start the loop
  glutMainLoop();
}
