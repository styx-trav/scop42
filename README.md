_This project has been created as part of the 42 curriculum by naorakot._

# Scop

## Description

This project consists of a single program which displays a 3D object - stored in a .obj file - into a window. This object can then be manipulated through keyboard inputs to :
- rotate the object around its axes x, y and z ;
- translate the object on the on the x-, y- and z-axes ;
- add or remove a given texture from its faces.

The goal of this endeavor is to get familiar with the concepts pertaining to 3D graphics : perspective matrices, GPU buffers, textures etc. In this particular implementation, the APIs used to accomplish this goal are OpenGL and freeGLUT. OpenGL for its Linux-system compatibility, and freeGLUT as a personal preference.

## Instructions

If you are running this project on a Linux-based system, the OpenGL and glut C headers and library objects will likely already be available. If not, the installation is as easy as running `sudo apt install freeglut3-dev`.
> For an automatic check, you can simply run `make config` from your terminal at the root of this repository.
	
Once freeGLUT is installed, this project can easily be used by running the command `make` followed by `./scop [obj filepath] [texture filepath]` in the terminal. You will find default files in the objs/ and textures/ folders.
	
### Available commands for compilation
- make : to compile to project
- make clean : to delete the resulting program
- make fclean : to delete the resulting program
- make re : to delete the resulting program and re-compile it
	
### Available customizations for the program
- argument one : this is the relative path to the .obj file which the program will display. Feel free to use your own files and see the results !
- argument two : This is the relative path to the image the program will use as its texture. When the texture is toggled on, that image will be displayed on every visible face of the object.
> Note : not all images will be compatible with the stbi version provided with this project. Supported formats are listed in the file stb_images.h and include both .jpeg and .png.
		
While the program is running, to manipulate the object, use the following keys :
- (a,d) -> rotation (back,forth) around its z-axis
- (t,u) -> rotation (left,right) around its y-axis
- (z,c) -> rotation (top,bottom) around its x-axis
- 'i' -> move up
- 'j' -> move left
- 'k' -> move down
- 'l' -> move right
- '-' -> move back
- '+' -> move forward
- 'h' -> toggle texture on/off the object's faces

### Bonus version

The bonus version of this project has a couple of added/differing quirks :
- the texture will be wrapped around the object instead of stretched upon every face of it ;
- face edges will be softened when possible during the rendering ;
- the 'h' key will now cycle through gray-scale faces, texture, and a uniform orange color ;
- the position of the light source will be affected by keyboard input.

To compile this version of the project, you can use :
- make bonus : to compile the program ;
- make bonus_clean : to delete the compiled program ;
- make bonus_re : to delete the compiled program and re-compile it.

To manipulate the light source, use the following keys :
- '8' -> move up
- '4' -> move left
- '2' -> move down
- '6' -> move right

All the interactions and features available in the core of the project are still present in this extended version. It should be noted that the gray-scale mode is not as well rendered (blurry) as a result of the edge softening when calculating the normal of an object's vertices. Every other feature transfers just as well.
	
## Instructions

- [freeGLUT API documentation](https://freeglut.sourceforge.net)
- [openGL API documentation](https://wikis.khronos.org)
- [more openGL/glut documentation](https://opengl.org)
- [stbi image reader source](https://github.com/nothings/stb)
	
> AI was not used in the making of this project.
