#!/bin/bash

if [ ! ls "/usr/include/GL/glut.h" >/dev/null 2>&1 ]
then
	sudo apt install freeglut3-dev
fi
