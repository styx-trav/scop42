#ifndef SHADERS_HPP
# define SHADERS_HPP

# include "utils.hpp"
# include <fstream>
# include <vector>

class Shaders {
  private:
    int status;
    //our shaders in glsl
    char **vertexx;
    char **frag;
    //our shaders addresses
    unsigned int fragshader;
    unsigned int vertshader;
    //our shaders, vec<string> ver.
    std::vector<std::string> vert;
    std::vector<std::string> frags;
    //functions
    bool set_shaders(char *vert_file, char *frag_file);
  public:
    //canonicals
    Shaders();
    ~Shaders();
    Shaders(Shaders &other);
    Shaders &operator=(Shaders &other);
    //members
    unsigned int shaderpgm;
    //functions
    bool set_shaderpgm(char *v, char *f);
    bool use();
};

#endif
