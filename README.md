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
- (a,e) -> rotation (back,forth) around its z-axis
- (t,u) -> rotation (left,right) around its y-axis
- (w,c) -> rotation (top,bottom) around its x-axis
- 'o' -> move up
- 'k' -> move left
- 'l' -> move down
- 'm' -> move right
- '-' -> move back
- '+' -> move forward
- 'h' -> toggle texture on/off the object's faces
	
## Instructions

- [freeGLUT API documentation](https://freeglut.sourceforge.net)
- [openGL API documentation](https://wikis.khronos.org)
- [more openGL/glut documentation](https://opengl.org)
- [stbi image reader source](https://github.com/nothings/stb)
	
> AI was not used in the making of this project.
