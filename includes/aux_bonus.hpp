#ifndef AUX_BONUS_HPP
# define AUX_BONUS_HPP

# include "base.hpp"
# include <unistd.h>
# include "Manager_bonus.hpp"

//global manager
extern Manager *m;

void exit_all();
void disp();
void mykey(unsigned char key, int x, int y);
void reshaper(int w, int h);

#endif
