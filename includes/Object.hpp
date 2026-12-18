#ifndef OBJECT_HPP
# define OBJECT_HPP

# include "utils.hpp"
# include <vector>
# include <list>
# include <map>
# include <sstream>
# include <fstream>

typedef std::vector<float *> lister;
typedef std::list<std::vector<unsigned int> > liste;
typedef std::map<unsigned int, std::vector<unsigned int> > mymap;

class Object {
  private:
    int status;
    //vertices and indices, container ver.
    std::vector<float*> verts;
    std::map<unsigned int, std::vector<unsigned int> > duper;
    std::list<std::vector<unsigned int> > l;
    //actual buffers
    float *vertices;
    unsigned int *indices;
    //opengl buffers
    unsigned int vert_buf;
    unsigned int ind_buf;
    //center vertex of our object
    float midx;
    float midy;
    float midz;
    //functions
      //inits
    bool add_vert(std::string line);
    bool face_dup();
    void find_center();
    bool init_buffers();
      //recalls
    void update_normals();
  public:
    //canonicals
    Object(char *filename);
    ~Object();
    Object(Object &other);
    Object &operator=(Object &other);
    //functions
    bool init();
      //our rotates
    void rotatez(double);
    void rotatex(double);
    void rotatey(double);
      //our translates (+zoom)
    void tr_x(float d);
    void tr_y(float d);
    void tr_z(float d);
      //our coord switchers (tex, greyscale)
    void add_greycoords();
    void add_texcoords();
      //update opengl buffer, drawelements()
    bool display();
      //checkers
    bool empty();
};


#endif
