#ifndef OBJECT_HPP
# define OBJECT_HPP
# include <vector>
# include <list>
# define GL_GLEXT_PROTOTYPES //to include glext.h functions
# include <GL/gl.h>
# include <GL/glut.h>
# include <sstream>
# include <fstream>
# include <iostream>
# include <cmath>
# include <cstring>

typedef std::vector<float *> lister;
typedef std::list<std::vector<unsigned int> > liste;

class Object {
  private:
    int status;
    //vertices and indices, container ver.
    std::vector<float*> verts;
    std::list<std::vector<unsigned int> > l;
    //center vertex of our object
    float midx;
    float midy;
    float midz;
    //texture address
    unsigned int t;
    void add_vert(std::string line);
    void adjust_normals();
  public:
    //tester relevant members ::
    bool tex;
    //actual buffers
    unsigned int *indices;
    float *vertices;
    //opengl buffers
    unsigned int ind_buf;
    unsigned int vert_buf;
    //canonicals
    Object(char *filename);
    ~Object();
    Object(Object &other);
    Object &operator=(Object &other);
    //currently a full duplicator (for textures), previously an edge softener/sharpener
    bool edge_sharpening();
    //init indices and array buffers
    bool init_buffers();
    void add_tex();
    //inits our midx, midy, midz values
    void adjust_range();
    //our rotates
    void rotatez(double);
    void rotatex(double);
    void rotatey(double);
    //our translaters
    void tr_x(float d);
    void tr_y(float d);
    void tr_z(float d);
    //update normals, update opengl buffer, drawelements()
    void display();
    //checkers
    bool texture_switch();
    bool empty();
    void read();
    //ELEPHANT REDISP
    void redisp_adjust(float w, float h);
};


#endif
