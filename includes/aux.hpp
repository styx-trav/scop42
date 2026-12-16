#ifndef AUX_HPP
# define AUX_HPP

# include "base.hpp"
# include <unistd.h>
# include "Manager.hpp"

//global manager
extern Manager *m;

void exit_all();
void disp();
void mykey(unsigned char key, int x, int y);
void reshaper(int w, int h);

#endif
