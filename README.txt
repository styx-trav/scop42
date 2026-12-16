_This project has been created as part of the 42 curriculum by naorakot._

### Scop

## Description

This project consists of a single program which displays a 3D object - stored in a .obj file - into a window. This object can then be manipulated through keyboard inputs to :
- rotate the object around its axes x, y and z ;
- translate the object on the on the x-, y- and z-axes ;
- add or remove a given texture from its faces.

	the goal of this endeavor is to familiarize oneself with the concepts pertaining to 3D graphics :: projection matrices, vertices, faces, perspective etc. in this particular implementation, the APIs used to accomplish this goal are OpenGL and freeGLUT. OpenGL for its Linux-system compatibility, and freeGLUT as a personal preference.

instructions ::
	if you are running this project on a Linux-based system, OpenGL C headers will already be available. freeGLUT installation is as easy as running sudo apt-install freeglut3. if you do not have root or sudo access, the freeglut library can be downloaded directly into this project's root folder and linked to the compiler like so [ELEPHANT].
	
	once the above dependencies are installed/downloaded, this project can easily be used by running the command "make" followed by "./scop [obj_file] [texture_file]" in the terminal.
	
	available commands for compilation ::
		make :: to compile to project
		make clean :: to delete the resulting program
		make fclean :: to delete the resulting program
		make re :: to delete the resulting program and re-compile it
	
	available customization for the program ::
		argument one :: this is the relative path to the .obj file which the program will display. feel free to use your own files and see the results !
		argument two :: this is the relative path to the image the program will use as its texture. when the texture is toggled on, this image will be displayed on every visible face of the object. !!not all images will be compatible with the stbi version provided with this project. supported formats are listed in the file stb_images.h and include both .jpeg and .png.
		
		while the program is running, to manipulate the object
			(a,e) -> rotation (back,forth) around its z-axis
			(t,u) -> rotation (left,right) around its y-axis
			(w,c) -> rotation (top,bottom) around its x-axis
			o -> move up
			k -> move left
			l -> move down
			m -> move right
			- -> move back
			+ -> move forward
			h -> toggle texture on/off the object's faces
	
resources ::
	freeGLUT API documentation [https://freeglut.sourceforge.net]
	openGL API documentation [https://wikis.khronos.org]
	more openGL/GLUT documentation [https://opengl.org]
	the stbi header source [https://github.com/nothings/stb]
	
	AI was not used in the making of this project.
