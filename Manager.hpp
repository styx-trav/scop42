#ifndef MANAGER_HPP
# define MANAGER_HPP

# include "base.hpp"
# include "Shaders.hpp"
# include "Texture.hpp"
# include "Object.hpp"

class Manager {
  private:
    int window;
    bool status;
    bool istex;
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
    bool display();
    int getPgm();
};

#endif
