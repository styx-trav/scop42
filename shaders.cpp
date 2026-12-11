#include "shaders.hpp"

Shaders::Shaders() {
  vertexx = NULL;
  frag = NULL;
  fragshader = 0;
  vertshader = 0;
  shaderpgm = 0;
  status = 0;
}

Shaders::~Shaders() {
  if (vertexx) { free_tab(vertexx); }
  if (frag) { free_tab(frag); }
  if (status >= 3)
    glDeleteProgram(shaderpgm);
  if (status >= 2)
    glDeleteShader(fragshader);
  if (status >= 1)
    glDeleteShader(vertshader);
}

Shaders::Shaders(Shaders &other) { if (this == &other) { status = -1; } }

Shaders &Shaders::operator=(Shaders &other) { if (this != &other) { status = -1; } return *this; }

bool read_file(char *filename, std::vector<std::string> &l) {
  std::ifstream file(filename);
  std::string line;
  if (!file.is_open()) {
    return false;
  }
  while (file.eof()) {
    getline(file, line);
    if (line.empty()) { break ; }
    l.push_back(line);
  }
  file.close();
  if (l.empty()) { return false; }
  return true;
}

bool strings_to_buffer(char **buffer, std::vector<std::string> &l) {
  unsigned int i = 0;
  for (std::vector<std::string>::iterator it = l.begin(); it != l.end(); it++) {
    buffer[i] = strdup(it->c_str());
    if (!buffer[i]) { return false; }
    i++;
  }
  buffer[i] = NULL;
  return true;
}

void free_tab(char **tab) {
  unsigned int i = 0;
  while (tab && tab[i]) {
    free(tab[i]);
    i++;
  }
  if (tab) { free(tab); }
}

bool Shaders::set_shaders(char *vert_file, char *frag_file) {
  unsigned int err;
  //first, we read the files
  if (!read_file(vert_file, this->vert)) {
    std::cout << "error :: reading vertshader file\n";
    return false;
  }
  if (!read_file(frag_file, this->frags)) {
    std::cout << "error :: reading fragshader file\n";
    return false;
  }
  
  //then we assign our vert shader
  vertexx = (char **)malloc(sizeof(char *) * (vert.size() + 1));
  if (!vertexx) {
    std::cout << "error : malloc\n";
    return false;
  }
  if (!strings_to_buffer(vertexx, vert)) {
    std::cout << "error : malloc\n";
    return false;
  }
  
  vertshader = glCreateShader(GL_VERTEX_SHADER);
  err = glGetError();
  if (err != GL_NO_ERROR) { std::cout << "error createShader\n"; return false; }
  glShaderSource(vertshader, vert.size(), vertexx, NULL);
  err = glGetError();
  if (err != GL_NO_ERROR) {
    std::cout << "error shaderSource ";
    if (err == GL_INVALID_VALUE) { std::cout << "0\n"; }
    else if (err == GL_INVALID_OPERATION) { std::cout << "1\n"; }
    return false;
  }
  glCompileShader(vertshader);
  err = glGetError();
  if (err != GL_NO_ERROR) {
    std::cout << "error compileShader ";
    if (err == GL_INVALID_VALUE) { std::cout << "0\n"; }
    else if (err == GL_INVALID_OPERATION) { std::cout << "1\n"; }
    return false;
  }
  glGetShaderiv(vertshader, GL_COMPILE_STATUS, &res);
  if (res == GL_FALSE) { std::cout << "error : vertshader compilation\n"; return false; }
  err = glGetError();
  if (err != GL_NO_ERROR) {
    std::cout << "error getshaderiv ";
    if (err == GL_INVALID_VALUE) { std::cout << "0\n"; }
    else if (err == GL_INVALID_OPERATION) { std::cout << "1\n"; }
    else if (err == GL_INVALID_ENUM) { std::cout << "2\n"; }
    return false;
  }
  
  free_tab(vertexx);
  vertexx = NULL;
  std::cout << "vertshader compilation successful\n";
  status++;
  
  //and then our frag shader
  frags = (char **)malloc(sizeof(char *) * (frags.size() + 1));
  if (!frag) {
    std::cout << "error : malloc\n";
    return false;
  }
  if (!strings_to_buffer(frag, frags)) {
    std::cout << "error : malloc\n";
    return false;
  }
  
  fragshader = glCreateShader(GL_FRAGMENT_SHADER);
  if (err != GL_NO_ERROR) { std::cout << "error createShader\n"; return false; }
  if (!fragshader) { std::cout << "error creating frag shader\n"; return false; }
  glShaderSource(fragshader, 7, frag, NULL);
  err = glGetError();
  if (err != GL_NO_ERROR) {
    std::cout << "error shaderSource ";
    if (err == GL_INVALID_VALUE) { std::cout << "0\n"; }
    else if (err == GL_INVALID_OPERATION) { std::cout << "1\n"; }
    return false;
  }
  glCompileShader(fragshader);
  err = glGetError();
  if (err != GL_NO_ERROR) {
    std::cout << "error compileShader ";
    if (err == GL_INVALID_VALUE) { std::cout << "0\n"; }
    else if (err == GL_INVALID_OPERATION) { std::cout << "1\n"; }
    return false;
  }
  glGetShaderiv(fragshader, GL_COMPILE_STATUS, &res);
  err = glGetError();
  if (err != GL_NO_ERROR) {
    std::cout << "error getshaderiv ";
    if (err == GL_INVALID_VALUE) { std::cout << "0\n"; }
    else if (err == GL_INVALID_OPERATION) { std::cout << "1\n"; }
    else if (err == GL_INVALID_ENUM) { std::cout << "2\n"; }
    return false;
  }
  if (res == GL_FALSE) {
    std::cout << "error : fragshader compilation\n";
    int length;
    char bufferee[200];
    glGetShaderInfoLog(fragshader, 199, &length, (char *)bufferee);
    bufferee[length] = '\0';
    std::cout << bufferee << std::endl;
    return false;
  }
  
  free_tab(frag);
  frag = NULL;
  std::cout << "fragshader compilation successful\n";
  status++;
  return true;
}

bool Shaders::set_shaderpgm(char *v, char *f) {
  //first initialize the shaders
  if (!this->set_shaders(v, f))
    return false;
  //then link them to the program ::
  shaderpgm = glCreateProgram();
  glAttachShader(shaderpgm, vertshader);
  err = glGetError();
  if (err != GL_NO_ERROR) {
    std::cout << "error attach vertshader ";
    if (err == GL_INVALID_VALUE) { std::cout << "0\n"; }
    else if (err == GL_INVALID_OPERATION) { std::cout << "1\n"; }
    return false;
  }
  glAttachShader(shaderpgm, fragshader);
  err = glGetError();
  if (err != GL_NO_ERROR) {
    std::cout << "error attach fragshader ";
    if (err == GL_INVALID_VALUE) { std::cout << "0\n"; }
    else if (err == GL_INVALID_OPERATION) { std::cout << "1\n"; }
    return false;
  }
  glLinkProgram(shaderpgm);
  err = glGetError();
  if (err != GL_NO_ERROR) {
    std::cout << "error linkProgram ";
    if (err == GL_INVALID_OPERATION) { std::cout << "0\n"; }
    return false;
  }
  
  std::cout << "shader program setup and link successful\n";
  status++;
  return true;
}
