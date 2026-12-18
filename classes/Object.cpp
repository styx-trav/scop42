#include "Object.hpp"

bool Object::add_vert(std::string line) {
  std::stringstream s(line);
  std::string str;
  getline(s, str, ' ');
  if (str == "v") {
    float *mat = (float*)calloc(3, sizeof(float));
    if (!mat) { std::cout << "malloc error\n"; return false; }
    for (int i = 0; i != 3; i++) {
      getline(s, str, ' ');
      if (str == "|" || str == ",")
        getline(s, str, ' ');
      try {
        mat[i] = std::stof(str);
      } catch (std::exception &e) {
        free(mat);
        return false;
      }
    }
    verts.push_back(mat);
  }
  else if (str == "f") {
    std::vector<unsigned int> mat;
    std::vector<unsigned int> mat1;
    for (int i = 0; i != 3; i++) {
      getline(s, str, ' ');
      if (str == "|" || str == ",")
        getline(s, str, ' ');
      try {
        mat.push_back(std::stoi(str) -1);
      } catch (std::exception &e) {
        return false;
      }
      if (std::stoi(str) -1 < 0 || mat[i] >= verts.size())
        return false;
    }
    if (!s.eof()) {
      getline(s, str, ' ');
      if (str == "|" || str == ",")
        getline(s, str, ' ');
      if (!str.empty()) {
        mat1.push_back(mat[0]);
        mat1.push_back(mat[2]);
        try {
          mat1.push_back(std::stoi(str) -1);
        } catch (std::exception &e) {
          return false;
        }
        if (std::stoi(str) -1 < 0 || mat1[2] >= verts.size())
          return false;
      }
    }
    l.push_back(mat);
    if (mat1.size() != 0)
      l.push_back(mat1);
  }
  return true;
}

Object::Object(char *filename) {
  std::ifstream reader(filename);
  std::string line;
  if (reader.is_open()) {
    while (!reader.eof()) {
      getline(reader, line);
      if (line.empty()) { break ; }
      if (!this->add_vert(line)) {
        for (lister::iterator it = verts.begin(); it != verts.end(); it++) {
          free(*it);
        }
        while (!verts.empty()) { verts.pop_back(); }
        std::cout << "error .obj file parsing\n";
        break ;
      }
    }
    reader.close();
  }
  else
    std::cout << "error .obj file reading\n";
  status = 0;
  indices = NULL;
  vertices = NULL;
  midx = 0.0f;
  midy = 0.0f;
  midz = 0.0f;
  ind_buf = 0;
  vert_buf = 0;
}

Object::~Object() {
  for (lister::iterator it = verts.begin(); it != verts.end(); it++) {
    free(*it);
  }
  if (indices) { free(indices); }
  if (vertices) { free(vertices); }
  if (status >= 1)
    glDeleteBuffers(1, &ind_buf);
  if (status >= 2)
    glDeleteBuffers(1, &vert_buf);
}

Object::Object(Object &other) { if (this == &other) { midx = 0.0f; } }

Object &Object::operator=(Object &other) { if (this != &other) { midx = 0.0f; } return *this; }

//initial°/value checkup :: center, duplications, buffer inits, texcoords setup
bool Object::init() {
  this->find_center();
  if (!this->face_dup()) { return false; }
  if (!this->init_buffers()) { return false; }
  this->add_greycoords();
  this->update_normals();
  return true;
}

//non-object static function to decide how sharp the edge is ::
bool small_angle(float *n, float *v) {
  unsigned int x = 0;
  unsigned int y = 1;
  unsigned int z = 2;
  //finding the angle between two vectors is easily described through
  //cos(angle) == (dot(a,b)) / (|a| * |b|)
  float dot = n[x]*v[x] + n[y]*v[y] + n[z]*v[z];
  float a = sqrt(n[x]*n[x] + n[y]*n[y] + n[z]*n[z]);
  float b = sqrt(v[x]*v[x] + v[y]*v[y] + v[z]*v[z]);
  float angle = acos(dot/(a*b));
  if (angle <= 1.4) { return true; }
  return false;
}

//face duplication function (one face per vertex)
bool Object::face_dup() {
  std::vector<bool> dupes;
  std::vector<float*> normals;
  unsigned int a, b, c, s;
  float *n;
  //first, normals setup (initialize at false)
  for (lister::iterator it = verts.begin(); it != verts.end(); it++) {
    n = (float*)calloc(sizeof(float), 3);
    if (!n) { std::cout << "malloc error\n"; break ; }
    dupes.push_back(false);
    normals.push_back(n);
  }
  if (verts.size() == normals.size())
    n = (float*)calloc(sizeof(float), 3);
  else
    n = NULL;
  //in case of malloc error, n will be NULL here
  if (!n) {
    std::cout << "malloc error\n";
    for (lister::iterator it = normals.begin(); it != normals.end(); it++) {
      free(*it);
    }
    return false ;
  }
  //now we start actually calculating
  for (liste::iterator it = l.begin(); it != l.end(); it++) {
    a = (*it)[0];
    b = (*it)[1];
    c = (*it)[2];
    //store the face normal in n
    normal_calc(n, verts[a], verts[b], verts[c]);
    //if this vertex is already in use, we duplicate (one for each face)
    if (dupes[a]) {
      verts.push_back(vecdup(verts[a]));
      s = verts.size() -1;
      (*it)[0] = s;
      //if the angle is small enough to soften the edge, we add it to our map
      if (small_angle(n, normals[a])) {
        if (duper.count(a))
          duper[a].push_back(s);
        else
          duper.insert(std::pair<unsigned int, std::vector<unsigned int> >(a, { s }));
        //and we average out the current normal for an accurate future reading
        normals[a][0] += n[0];
        normals[a][1] += n[1];
        normals[a][2] += n[2];
        normalize(normals[a]);
      }
    }
    //else its the first pass
    else {
      dupes[a] = true;
      normals[a][0] = n[0];
      normals[a][1] = n[1];
      normals[a][2] = n[2];
    }
    //then repeat for edges on vertex b, c
    if (dupes[b]) {
      verts.push_back(vecdup(verts[b]));
      s = verts.size() -1;
      (*it)[1] = s;
      if (small_angle(n, normals[b])) {
        if (duper.count(b))
          duper[b].push_back(s);
        else
          duper.insert(std::pair<unsigned int, std::vector<unsigned int> >(b, { s }));
        normals[b][0] += n[0];
        normals[b][1] += n[1];
        normals[b][2] += n[2];
        normalize(normals[b]);
      }
    }
    else {
      dupes[b] = true;
      normals[b][0] = n[0];
      normals[b][1] = n[1];
      normals[b][2] = n[2];
    }
    if (dupes[c]) {
      verts.push_back(vecdup(verts[c]));
      s = verts.size() -1;
      (*it)[2] = s;
      if (small_angle(n, normals[c])) {
        if (duper.count(c))
          duper[c].push_back(s);
        else
          duper.insert(std::pair<unsigned int, std::vector<unsigned int> >(c, { s }));
        normals[c][0] += n[0];
        normals[c][1] += n[1];
        normals[c][2] += n[2];
        normalize(normals[c]);
      }
    }
    else {
      dupes[c] = true;
      normals[c][0] = n[0];
      normals[c][1] = n[1];
      normals[c][2] = n[2];
    }
  }
  //then free our normals (calculated for this setup only)
  free(n);
  for (lister::iterator it = normals.begin(); it != normals.end(); it++) {
    free(*it);
  }
  return true;
}

//inits our midx, midy, midz values
void Object::find_center() {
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

//                                ROTATION FUNCTIONS

void Object::rotatez(double a) {
  //create rotation matrix around z-axis
  std::vector<std::vector<float> > tabz;
  tabz.push_back({(float)cos(a), (float)sin(a), 0});
  tabz.push_back({-(float)sin(a), (float)cos(a), 0});
  tabz.push_back({0, 0, 1});
  //apply matrix to all vertices, relative to the center of the object
  float x, y, z;
  for(lister::iterator it = verts.begin(); it != verts.end(); it++) {
    x = tabz[0][0] * ((*it)[0] -midx) + tabz[0][1] * ((*it)[1] -midy) + tabz[0][2] * (*it)[2];
    y = tabz[1][0] * ((*it)[0] -midx) + tabz[1][1] * ((*it)[1] -midy) + tabz[1][2] * (*it)[2];
    z = tabz[2][0] * ((*it)[0] -midx) + tabz[2][1] * ((*it)[1] -midy) + tabz[2][2] * (*it)[2];
    (*it)[0] = x + midx;
    (*it)[1] = y + midy;
    (*it)[2] = z;
  }
  //re-calculate normals
  this->update_normals();
}

void Object::rotatex(double a) {
  std::vector<std::vector<float> > tabx;
  tabx.push_back({1, 0, 0});
  tabx.push_back({0, (float)cos(a), -(float)sin(a)});
  tabx.push_back({0, (float)sin(a), (float)cos(a)});
  float x, y, z;
  for(lister::iterator it = verts.begin(); it != verts.end(); it++) {
    x = tabx[0][0] * (*it)[0] + tabx[0][1] * ((*it)[1] -midy) + tabx[0][2] * ((*it)[2] -midz);
    y = tabx[1][0] * (*it)[0] + tabx[1][1] * ((*it)[1] -midy) + tabx[1][2] * ((*it)[2] -midz);
    z = tabx[2][0] * (*it)[0] + tabx[2][1] * ((*it)[1] -midy) + tabx[2][2] * ((*it)[2] -midz);
    (*it)[0] = x;
    (*it)[1] = y + midy;
    (*it)[2] = z + midz;
  }
  //re-calculate normals
  this->update_normals();
}

void Object::rotatey(double a) {
  std::vector<std::vector<float> > taby;
  taby.push_back({(float)cos(a), 0, (float)sin(a)});
  taby.push_back({0, 1, 0});
  taby.push_back({-(float)sin(a), 0, (float)cos(a)});
  float x, y, z;
  for(lister::iterator it = verts.begin(); it != verts.end(); it++) {
    x = taby[0][0] * ((*it)[0] - midx) + taby[0][1] * (*it)[1] + taby[0][2] * ((*it)[2] -midz);
    y = taby[1][0] * ((*it)[0] - midx) + taby[1][1] * (*it)[1] + taby[1][2] * ((*it)[2] -midz);
    z = taby[2][0] * ((*it)[0] - midx) + taby[2][1] * (*it)[1] + taby[2][2] * ((*it)[2] -midz);
    (*it)[0] = x + midx;
    (*it)[1] = y;
    (*it)[2] = z + midz;
  }
  //re-calculate normals
  this->update_normals();
}

//                                TRANSLATION FUNCTIONS

void Object::tr_x(float d) {
  for(lister::iterator it = verts.begin(); it != verts.end(); it++) {
    (*it)[0] += d *4;
  }
  midx += d*4;
  //this one doesn't need a normal readjustment cause the light is 0,0,1
}

void Object::tr_y(float d) {
  for(lister::iterator it = verts.begin(); it != verts.end(); it++) {
    (*it)[1] += d*4;
  }
  midy += d*4;
}

void Object::tr_z(float d) {
  //this is a zooming function. it is not enough to add or substract from z
  //the eye goes one step forward to / backward from the center of the screen
  //(perspective based on (0,0,0) vanishing point)
  for(lister::iterator it = verts.begin(); it != verts.end(); it++) {
    (*it)[2] *= (1-d*4);
    (*it)[0] *= (1-d*4);
    (*it)[1] *= (1-d*4);
  }
  midz *= (1-d*4);
  midx *= (1-d*4);
  midy *= (1-d*4);
  //re-calculate normals
  this->update_normals();
}

void Object::update_normals() {
  unsigned int a, b, c;
  unsigned int x = 0;
  unsigned int y = 1;
  unsigned int z = 2;
  float n[3];
  for(liste::iterator it = l.begin(); it != l.end(); it++) {
    a = (*it)[0];
    b = (*it)[1];
    c = (*it)[2];
    normal_calc(n, verts[a], verts[b], verts[c]);
    //adjusting a,b,c for normal placement
    a = a * 8 + 3;
    b = b * 8 + 3;
    c = c * 8 + 3;
    //adding to a
    vertices[a + x] = n[x];
    vertices[a + y] = n[y];
    vertices[a + z] = n[z];
    //adding to b
    vertices[b + x] = n[x];
    vertices[b + y] = n[y];
    vertices[b + z] = n[z];
    //and to c
    vertices[c + x] = n[x];
    vertices[c + y] = n[y];
    vertices[c + z] = n[z];
  }
  //and now we soften according to our map like so, by averaging our chosen normals
  for (mymap::iterator it = duper.begin(); it != duper.end(); it++) {
    a = it->first * 8 + 3;
    for (std::vector<unsigned int>::iterator itt = it->second.begin(); itt != it->second.end(); itt++) {
      vertices[a + x] += vertices[*itt * 8 + 3 + x];
      vertices[a + y] += vertices[*itt * 8 + 3 + y];
      vertices[a + z] += vertices[*itt * 8 + 3 + z];
      normalize(&vertices[a]);
    }
    for (std::vector<unsigned int>::iterator itt = it->second.begin(); itt != it->second.end(); itt++) {
      vertices[*itt * 8 + 3 + x] = vertices[a + x];
      vertices[*itt * 8 + 3 + y] = vertices[a + y];
      vertices[*itt * 8 + 3 + z] = vertices[a + z];
    }
  }
}

bool Object::init_buffers() {
  //testing depth buffer
  int res = -1;
  glGetIntegerv(GL_DEPTH_BITS, &res);
  if (res <= 0) {
    std::cout << "error depth bits\n";
    return false;
  }
  
  //create the indices buffer ::
  indices = (unsigned int*)calloc(l.size(), sizeof(unsigned int) * 3);
  if (!indices) { std::cout << "malloc error\n"; return false; }
  unsigned int i = 0;
  for(liste::iterator it = l.begin(); it != l.end(); it++) {
    for(std::vector<unsigned int>::iterator itt = (*it).begin(); itt != (*it).end(); itt++) {
      indices[i] = *itt;
      i++;
    }
  }
  std::cout << "indices buffer successfully created\n";
  
  //now lets bind this buffer to the correct gl spot :: element array buffer
  glGenBuffers(1, &ind_buf);
  if (glGetError() != GL_NO_ERROR) {
    std::cout << "error genbuffer ";
    return false;
  }
  status++;
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ind_buf);
  if (glGetError() != GL_NO_ERROR) {
    std::cout << "error bindbuffer\n";
    return false;
  }
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, l.size() * 3 * sizeof(unsigned int), indices, GL_STATIC_DRAW);
  if (glGetError() != GL_NO_ERROR) {
    std::cout << "error bufferdata\n";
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
  if (glGetError() != GL_NO_ERROR) {
    std::cout << "error genbuffer\n";
    return false;
  }
  status++;
  glBindBuffer(GL_ARRAY_BUFFER, vert_buf);
  if (glGetError() != GL_NO_ERROR) {
    std::cout << "error bindbuffer\n";
    return false;
  }
  glBufferData(GL_ARRAY_BUFFER, verts.size() * (8 * sizeof(float)), vertices, GL_DYNAMIC_DRAW);
  if (glGetError() != GL_NO_ERROR) {
    std::cout << "error bufferdata\n";
    return false;
  }
  
  std::cout << "verts buffer successfully written to GL_ARRAY_BUFFER\n";
  return true;
}

void Object::add_texcoords() {
  for(liste::iterator it = l.begin(); it != l.end(); it++) {
    vertices[(*it)[0] * 8 + 6] = 0.0;
    vertices[(*it)[0] * 8 + 7] = 0.0;
    vertices[(*it)[1] * 8 + 6] = 1.0;
    vertices[(*it)[1] * 8 + 7] = 0.0;
    vertices[(*it)[2] * 8 + 6] = 0.5;
    vertices[(*it)[2] * 8 + 7] = 1.0;
  }
}

void Object::add_greycoords() {
  float c = 0.4f;
  for(liste::iterator it = l.begin(); it != l.end(); it++) {
    vertices[(*it)[0] * 8 + 6] = c;
    vertices[(*it)[1] * 8 + 6] = c;
    vertices[(*it)[2] * 8 + 6] = c;
    if (c >= 0.6f)
      c = 0.4f;
    else
      c += 0.15f;
  }
}

bool Object::display() {
  unsigned int i = 0;
  for(lister::iterator it = verts.begin(); it != verts.end(); it++) {
    vertices[i] = (*it)[0];
    vertices[i + 1] = (*it)[1];
    vertices[i + 2] = (*it)[2];
    i += 8;
  }
  //write updates vertices buffer into the opengl array buffer
  glBufferData(GL_ARRAY_BUFFER, verts.size() * (8 * sizeof(float)), vertices, GL_DYNAMIC_DRAW);
  if (glGetError() != GL_NO_ERROR) {
    std::cout << "error bufferdata\n";
    return false;
  }
  glDrawElements(GL_TRIANGLES, l.size() *3, GL_UNSIGNED_INT, NULL);
  if (glGetError() != GL_NO_ERROR) {
    std::cout << "error bufferdata\n";
    return false;
  }
  return true;
}

bool Object::empty() { return (verts.empty() || l.empty()); }
