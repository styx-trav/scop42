#ifndef MANAGER_BONUS_HPP
# define MANAGER_BONUS_HPP

# include "base.hpp"
# include "Shaders.hpp"
# include "Texture.hpp"
# include "Object.hpp"

class Manager {
  private:
    int window;
    bool status;
    int istex;
    float light_source[3];
    //our pointers
    Shaders *shader;
    Texture *tex;
  public:
    Object *obj;
    //canonicals
    Manager(int);
    ~Manager();
    Manager(Manager &other);
    Manager &operator=(Manager &other);
    //functions
    bool init(char *, char *, char *, char *);
    bool texture_switch();
    bool light_switch(int dir, float step);
    bool display();
    int getPgm();
};

#endif
