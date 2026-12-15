#ifndef TEXTURE_HPP
# define TEXTURE_HPP

# include "base.hpp"

class Texture {
  private:
    unsigned int t;
    bool status;
  public:
    //canonicals
    Texture();
    ~Texture();
    Texture(Texture &other);
    Texture &operator=(Texture &other);
    //init
    bool init(char *filename);
};

#endif
