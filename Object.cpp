#include "Object.hpp"

void Object::add_vert(std::string line) {
  std::stringstream s(line);
  std::string str;
  getline(s, str, ' ');
  if (str == "v") {
    float *mat = (float*)calloc(3, sizeof(float));
    for (int i = 0; i != 3; i++) {
      getline(s, str, ' ');
      mat[i] = std::stof(str);
    }
    verts.push_back(mat);
  }
  else if (str == "f") {
    std::vector<unsigned int> mat;
    std::vector<unsigned int> mat1;
    for (int i = 0; i != 3; i++) {
      getline(s, str, ' ');
      mat.push_back(std::stoi(str) -1);
    }
    if (!s.eof()) {
      getline(s, str, ' ');
      if (!str.empty() && std::stoi(str) != 0) {
        mat1.push_back(mat[0]);
        mat1.push_back(mat[2]);
        mat1.push_back(std::stoi(str) -1);
      }
    }
    l.push_back(mat);
    if (mat1.size() != 0)
      l.push_back(mat1);
  }
}

Object::Object(char *filename) {
  try {
    std::ifstream reader(filename);
    std::string line;
    if (reader.is_open()) {
      while (!reader.eof()) {
        getline(reader, line);
        if (line.empty()) { break ; }
        this->add_vert(line);
      }
    }
    status = 0;
    tex = false;
    indices = NULL;
    vertices = NULL;
    midx = 0.0f;
    midy = 0.0f;
    midz = 0.0f;
    ind_buf = 0;
    vert_buf = 0;
    std::cout << "object created\n";
  }
  catch (std::exception &e) {}
}

Object::~Object() {
  for (lister::iterator it = verts.begin(); it != verts.end(); it++) {
    free(*it);
  }
  if (frag) {
    for (unsigned int i = 0; frag[i] != NULL; i++) { free(frag[i]); }
    free(frag);
  }
  if (vertexx) {
    for (unsigned int i = 0; vertexx[i] != NULL; i++) { free(vertexx[i]); }
    free(vertexx);
  }
  if (indices) { free(indices); }
  if (vertices) { free(vertices); }
  if (status >= 1)
    glDeleteBuffers(1, &ind_buf);
  if (status >= 2)
    glDeleteBuffers(1, &vert_buf);
  if (status >= 3)
    glDeleteTextures(1, &t);
}

Object::Object(Object &other) { if (this == &other) { midx = 0.0f; } }

Object &Object::operator=(Object &other) { if (this != &other) { midx = 0.0f; } return *this; }

//non object static func for normal calculation
static float* normal_calc(float *a, float *b, float *c) {
  unsigned int x = 0;
  unsigned int y = 1;
  unsigned int z = 2;
  float u[3];
  float v[3];
  float *n = (float *)calloc(sizeof(float), 3);
  //set up the u = b-a and v = c-a vectors
  u[x] = b[x] - a[x];
  u[y] = b[y] - a[y];
  u[z] = b[z] - a[z];
  v[x] = c[x] - a[x];
  v[y] = c[y] - a[y];
  v[z] = c[z] - a[z];
  //then the normal vector calculation
  n[x] = u[y] * v[z] - u[z] * v[y];
  n[y] = u[z] * v[x] - u[x] * v[z];
  n[z] = u[x] * v[y] - u[y] * v[x];
  return n;
}

//non-object static function to decide how sharp the edge is ::
bool tall_angle(float *n, float *v) {
  //finding the angle between two vectors is easily described through
  //cos(angle) == (dot(a,b)) / (|a| * |b|)
  unsigned int x = 0;
  unsigned int y = 1;
  unsigned int z = 2;
  //false if v uninitialized
  if (v[x] == 0.0 && v[y] == 0.0 && v[z] == 0.0) { return false; }
  //ELEPHANT, WE FIXING THE TEXTURE REAL QUICK
  return true;
  float dot = n[x]*v[x] + n[y]*v[y] + n[z]*v[z];
  float a = sqrt(n[x]*n[x]+n[y]*n[y]+n[z]*n[z]);
  float b = sqrt(v[x]*v[x]+v[y]*v[y]+v[z]*v[z]);
  float angle = acos(dot/(a*b));
  if (angle > 1.5) { return true; }
  return false;
}

float *vecdup(float *v) {
  float *res = (float*)calloc(sizeof(float), 3);
  if (!res) { return res; }
  for (int i = 0; i != 3; i++) {
    res[i] = v[i];
  }
  return res;
}

void free_vec(std::vector<float *> &obj) {
  for (lister::iterator it = obj.begin(); it != obj.end(); it++) {
    free(*it);
  }
}

//and here, the sharpening of edges through the face normal calculation
// + the adding of duplicate vertices and adjustment of face vertex
bool Object::edge_sharpening() {
  std::vector<float*> normals;
  float *n;
  unsigned int a, b, c;
  unsigned int x = 0;
  unsigned int y = 1;
  unsigned int z = 2;
  //first, normals setup (initialize at 0)
  for (lister::iterator it = verts.begin(); it != verts.end(); it++) {
    n = (float *)calloc(sizeof(float), 3);
    if (!n) { free_vec(normals); return false; }
    normals.push_back(n);
  }
  for (liste::iterator it = l.begin(); it != l.end(); it++) {
    a = (*it)[0];
    b = (*it)[1];
    c = (*it)[2];
    n = normal_calc(verts[a], verts[b], verts[c]);
    //we have the face normal, now if an edge needs sharpening
    if (tall_angle(n, normals[a])) {
    //we duplicate the vertex (one for each face of the sharp edge)
      verts.push_back(vecdup(verts[a]));
      (*it)[0] = verts.size()-1;
      normals.push_back(vecdup(n));
    }
    else {
    //or we just add normally
      normals[a][x] += n[x];
      normals[a][y] += n[y];
      normals[a][z] += n[z];
    }
    //then repeat for edges on vertex b, c
    if (tall_angle(n, normals[b])) {
      verts.push_back(vecdup(verts[b]));
      (*it)[1] = verts.size()-1;
      normals.push_back(vecdup(n));
    }
    else {
      normals[b][x] += n[x];
      normals[b][y] += n[y];
      normals[b][z] += n[z];
    }
    if (tall_angle(n, normals[c])) {
      verts.push_back(vecdup(verts[c]));
      (*it)[2] = verts.size()-1;
      normals.push_back(vecdup(n));
    }
    else {
      normals[c][x] += n[x];
      normals[c][y] += n[y];
      normals[c][z] += n[z];
    }
    free(n);
  }
  //and then delete the temporary normals
  free_vec(normals);
  return true;
}


void Object::adjust_range() {
  if (verts.empty()) { return ; }
  for (lister::iterator it = ++verts.begin(); it != verts.end(); it++) {
    midx += (*it)[0];
    midy += (*it)[1];
    midz += (*it)[2];
  }
  midx /= (float)verts.size();
  midy /= (float)verts.size();
  midz /= (float)verts.size();
}

void Object::rotatez(double a) {
  std::vector<std::vector<float> > tabz;
  tabz.push_back({(float)cos(a), (float)sin(a), 0});
  tabz.push_back({-(float)sin(a), (float)cos(a), 0});
  tabz.push_back({0, 0, 1});
  for(lister::iterator it = verts.begin(); it != verts.end(); it++) {
    float x, y, z;
    x = tabz[0][0] * ((*it)[0] -midx) + tabz[0][1] * ((*it)[1] -midy) + tabz[0][2] * (*it)[2];
    y = tabz[1][0] * ((*it)[0] -midx) + tabz[1][1] * ((*it)[1] -midy) + tabz[1][2] * (*it)[2];
    z = tabz[2][0] * ((*it)[0] -midx) + tabz[2][1] * ((*it)[1] -midy) + tabz[2][2] * (*it)[2];
    (*it)[0] = x + midx;
    (*it)[1] = y + midy;
    (*it)[2] = z;
  }
}

void Object::rotatex(double a) {
  std::vector<std::vector<float> > tabz;
  tabz.push_back({1, 0, 0});
  tabz.push_back({0, (float)cos(a), -(float)sin(a)});
  tabz.push_back({0, (float)sin(a), (float)cos(a)});
  for(lister::iterator it = verts.begin(); it != verts.end(); it++) {
    float x, y, z;
    x = tabz[0][0] * (*it)[0] + tabz[0][1] * ((*it)[1] -midy) + tabz[0][2] * ((*it)[2] -midz);
    y = tabz[1][0] * (*it)[0] + tabz[1][1] * ((*it)[1] -midy) + tabz[1][2] * ((*it)[2] -midz);
    z = tabz[2][0] * (*it)[0] + tabz[2][1] * ((*it)[1] -midy) + tabz[2][2] * ((*it)[2] -midz);
    (*it)[0] = x;
    (*it)[1] = y + midy;
    (*it)[2] = z + midz;
  }
}

void Object::rotatey(double a) {
  std::vector<std::vector<float> > tabz;
  tabz.push_back({(float)cos(a), 0, (float)sin(a)});
  tabz.push_back({0, 1, 0});
  tabz.push_back({-(float)sin(a), 0, (float)cos(a)});
  for(lister::iterator it = verts.begin(); it != verts.end(); it++) {
    float x, y, z;
    x = tabz[0][0] * ((*it)[0] - midx) + tabz[0][1] * (*it)[1] + tabz[0][2] * ((*it)[2] -midz);
    y = tabz[1][0] * ((*it)[0] - midx) + tabz[1][1] * (*it)[1] + tabz[1][2] * ((*it)[2] -midz);
    z = tabz[2][0] * ((*it)[0] - midx) + tabz[2][1] * (*it)[1] + tabz[2][2] * ((*it)[2] -midz);
    (*it)[0] = x + midx;
    (*it)[1] = y;
    (*it)[2] = z + midz;
  }
}

void Object::tr_x(float d) {
  for(lister::iterator it = verts.begin(); it != verts.end(); it++) {
    (*it)[0] += d *4;
  }
  midx += d*4;
}

void Object::tr_y(float d) {
  for(lister::iterator it = verts.begin(); it != verts.end(); it++) {
    (*it)[1] += d*4;
  }
  midy += d*4;
}

void Object::tr_z(float d) {
  //float min, max;
  for(lister::iterator it = verts.begin(); it != verts.end(); it++) {
    (*it)[2] *= (1-d*4);
    (*it)[0] *= (1-d*4);
    (*it)[1] *= (1-d*4);
  }
  midz *= (1-d*4);
  midx *= (1-d*4);
  midy *= (1-d*4);
}

void Object::adjust_normals() {
  unsigned int a, b, c;
  unsigned int x = 0;
  unsigned int y = 1;
  unsigned int z = 2;
  float *n;
  for(liste::iterator it = l.begin(); it != l.end(); it++) {
    a = (*it)[0];
    b = (*it)[1];
    c = (*it)[2];
    n = normal_calc(verts[a], verts[b], verts[c]);
    //adjusting a,b,c for normal placement
    a = a * 8 + 3;
    b = b * 8 + 3;
    c = c * 8 + 3;
    //adding to a
    vertices[a + x] += n[x];
    vertices[a + y] += n[y];
    vertices[a + z] += n[z];
    //adding to b
    vertices[b + x] += n[x];
    vertices[b + y] += n[y];
    vertices[b + z] += n[z];
    //and to c
    vertices[c + x] += n[x];
    vertices[c + y] += n[y];
    vertices[c + z] += n[z];
    free(n);
  }
}

bool Object::init_buffers() {
  //for checking statuses
  unsigned int err;
  int res = -1;
  //testing depth buffer
  glGetIntegerv(GL_DEPTH_BITS, &res);
  std::cout << "depth bit " << res << std::endl;
  
  //create the indices buffer ::
  indices = (unsigned int*)calloc(l.size(), sizeof(unsigned int) * 3);
  if (!indices) { std::cout << "malloc error\n"; return false; }
  i = 0;
  for(liste::iterator it = l.begin(); it != l.end(); it++) {
    for(std::vector<unsigned int>::iterator itt = (*it).begin(); itt != (*it).end(); itt++) {
      indices[i] = *itt;
      i++;
    }
  }
  std::cout << "indices buffer successfully created\n";
  
  //now lets bind this buffer to the correct gl spot :: element array buffer
  glGenBuffers(1, &ind_buf);
  err = glGetError();
  if (err != GL_NO_ERROR) {
    std::cout << "error genbuffer ";
    return false;
  }
  status++;
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ind_buf);
  err = glGetError();
  if (err != GL_NO_ERROR) {
    std::cout << "error bindbuffer ";
    if (err == GL_INVALID_ENUM) { std::cout << "0\n"; }
    else if (err == GL_INVALID_VALUE) { std::cout << "1\n"; }
    return false;
  }
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, l.size() * 3 * sizeof(unsigned int), indices, GL_STATIC_DRAW);
  err = glGetError();
  if (err != GL_NO_ERROR) {
    std::cout << "error bufferdata ";
    if (err == GL_INVALID_ENUM) { std::cout << "0\n"; }
    else if (err == GL_INVALID_VALUE) { std::cout << "1\n"; }
    else if (err == GL_INVALID_OPERATION) { std::cout << "2\n"; }
    return false;
  }
  
   std::cout << "indices buffer successfully written to GL_ELEMENT_ARRAY_BUFFER\n";
   
  //indices done, now our vertices buffer
  vertices = (float *)calloc(verts.size(), sizeof(float) * 8);
  if (!vertices) { std::cout << "malloc error\n"; return false; }
  i = 0;
  for(lister::iterator it = verts.begin(); it != verts.end(); it++) {
    vertices[i + 0] = (*it)[0];
    vertices[i + 1] = (*it)[1];
    vertices[i + 2] = (*it)[2];
    for(int n = 3; n != 8; n++) {
      vertices[i + n] = 0.0f;
    }
    i += 8;
  }
  
  std::cout << "verts buffer successfully created\n";
  
  //and let's bind it to the array buffer ::
  glGenBuffers(1, &vert_buf);
  status++;
  err = glGetError();
  if (err != GL_NO_ERROR) {
    std::cout << "error genbuffer ";
    return false;
  }
  glBindBuffer(GL_ARRAY_BUFFER, vert_buf);
  err = glGetError();
  if (err != GL_NO_ERROR) {
    std::cout << "error bindbuffer ";
    if (err == GL_INVALID_ENUM) { std::cout << "0\n"; }
    else if (err == GL_INVALID_VALUE) { std::cout << "1\n"; }
    return false;
  }
  glBufferData(GL_ARRAY_BUFFER, verts.size() * (8 * sizeof(float)), vertices, GL_DYNAMIC_DRAW);
  err = glGetError();
  if (err != GL_NO_ERROR) {
    std::cout << "error bufferdata ";
    if (err == GL_INVALID_ENUM) { std::cout << "0\n"; }
    else if (err == GL_INVALID_VALUE) { std::cout << "1\n"; }
    else if (err == GL_INVALID_OPERATION) { std::cout << "2\n"; }
    return false;
  }
  
  std::cout << "verts buffer successfully written to GL_ARRAY_BUFFER\n";
  
  //okay, so we've now established both of our verts and indices
  //next up, the attrib pointers ::
  if (!set_vaps()) { return false; }
  //and finally, the texture initialization !
  if (!set_texture(&t)) { return false; }
  status++;
  return true;
}

void Object::add_tex() {
  for(liste::iterator it = l.begin(); it != l.end(); it++) {
    vertices[(*it)[0] * 8 + 6] = 0.0;
    vertices[(*it)[0] * 8 + 7] = 0.0;
    vertices[(*it)[1] * 8 + 6] = 1.0;
    vertices[(*it)[1] * 8 + 7] = 0.0;
    vertices[(*it)[2] * 8 + 6] = 0.5;
    vertices[(*it)[2] * 8 + 7] = 1.0;
  }
}

bool Object::texture_switch() {
  tex = !tex;
  unsigned err = 0;
  if (!tex)
    glUniform1i(glGetUniformLocation(shaderpgm, "istex"), 0);
  else
    glUniform1i(glGetUniformLocation(shaderpgm, "istex"), 1);
  err = glGetError();
  if (err != GL_NO_ERROR) {
    std::cout << "error tex switch (gluniform) ";
    if (err == GL_INVALID_ENUM) { std::cout << "0\n"; }
    else if (err == GL_INVALID_VALUE) { std::cout << "1\n"; }
    else if (err == GL_INVALID_OPERATION) { std::cout << "2\n"; }
    return false;
  }
  std::cout << "tex switch done\n";
  return true;
}
  

void Object::display() {
  unsigned int i = 0;
  float sizer = 0.0f;
  for(lister::iterator it = verts.begin(); it != verts.end(); it++) {
    vertices[i] = (*it)[0];
    vertices[i + 1] = (*it)[1];
    vertices[i + 2] = (*it)[2];
    //empty out the normal vertices
    vertices[i +3] = 0.0;
    vertices[i +4] = 0.0;
    vertices[i +5] = 0.0;
    //then i to the next vertex
    i += 8;
  }
  //now that normals have been cleared, re-calculate
  this->adjust_normals();
  //vertex drawn, time to normalize the normal (divide by its length)
  i = 3;
  for(lister::iterator it = verts.begin(); it != verts.end(); it++) {
    sizer = std::sqrt(vertices[i] * vertices[i] + vertices[i+1] * vertices[i+1] + vertices[i+2] * vertices[i+2]);
    if (sizer > 0.0f) {
      vertices[i] /= sizer;
      vertices[i+1] /= sizer;
      vertices[i+2] /= sizer;
    }
    i += 8;
  }
  glBufferData(GL_ARRAY_BUFFER, verts.size() * (8 * sizeof(float)), vertices, GL_DYNAMIC_DRAW);
  unsigned int err = glGetError();
  if (err != GL_NO_ERROR) {
    std::cout << "error bufferdata ";
    if (err == GL_INVALID_ENUM) { std::cout << "0\n"; }
    else if (err == GL_INVALID_VALUE) { std::cout << "1\n"; }
    else if (err == GL_INVALID_OPERATION) { std::cout << "2\n"; }
    return ;
  }
  glDrawElements(GL_TRIANGLES, l.size() *3, GL_UNSIGNED_INT, NULL);
  //std::cout << "drawing\n";
}

bool Object::empty() { return verts.empty(); }

void Object::read() {
  std::cout << "--------------------------------------\n";
  std::cout << "faces\n";
  for(liste::iterator it = l.begin(); it != l.end(); it++) {
    for(std::vector<unsigned int>::iterator itt = (*it).begin(); itt != (*it).end(); itt++) {
      std::cout << *itt << " ";
    }
    std::cout << std::endl;
  }
  std::cout << "--------------------------------------\n";
}


//ELEPHANT :: REDISP TESTING
void Object::redisp_adjust(float w, float h) {
  float ratiow = w/oldw;
  float ratioh = h/oldh;
  float ratioz = (w*h)/(oldw*oldh);
  for(lister::iterator it = verts.begin(); it != verts.end(); it++) {
    (*it)[0] /= ratiow;// * (*it)[0];// - midx) + midx;
    (*it)[1] /= ratioh;// * (*it)[1];// - midy) + midy;
    (*it)[2] /= ratioz;
  }
  midx /= ratiow;
  midy /= ratioh;
  midz /= ratioz;
  oldh = h;
  oldw = w;
}
