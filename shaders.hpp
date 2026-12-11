#ifndef SHADERS_HPP
# define SHADERS_HPP

# include <stdlib.h>
# include <fstream>
# include <cstring>
# include <iostream>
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
    Shaders(char *vert_file, char *frag_file);
    ~Shaders();
    Shaders(Shaders &other);
    Shaders &operator=(Shaders &other);
    //members
    unsigned int shaderpgm;
    //functions
    bool set_shaderpgm(char *v, char *f);
};

//utils
bool read_file(char *filename, std::vector<std::string> &l);
bool strings_to_buffer(char **buffer, std::vector<std::string> &l);

#endif
