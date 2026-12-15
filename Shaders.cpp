#include "Shaders.hpp"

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

static bool read_file(char *filename, std::vector<std::string> &l) {
  std::ifstream reader(filename);
  std::string line;
  if (!reader.is_open()) {
    std::cout << "here0\n";
    return false;
  }
  while (!reader.eof()) {
    getline(reader, line);
    if (line.empty()) { break ; }
    l.push_back(line + "\n");
  }
  reader.close();
  if (l.empty()) { std::cout << "here2\n"; return false; }
  return true;
}

static bool strings_to_buffer(char **buffer, std::vector<std::string> &l) {
  unsigned int i = 0;
  for (std::vector<std::string>::iterator it = l.begin(); it != l.end(); it++) {
    buffer[i] = strdup(it->c_str());
    if (!buffer[i]) { return false; }
    i++;
  }
  buffer[i] = NULL;
  return true;
}

bool Shaders::set_shaders(char *vert_file, char *frag_file) {
  //first, we read the files
  if (!read_file(vert_file, this->vert)) {
    std::cout << "error :: reading vertshader file\n";
    return false;
  }
  if (!read_file(frag_file, this->frags)) {
    std::cout << "error :: reading fragshader file\n";
    return false;
  }
  
  //compilation checker
  int res = -1;
  
  //then we assign our vert shader
  //first the buffer
  vertexx = (char **)malloc(sizeof(char *) * (vert.size() + 1));
  if (!vertexx) {
    std::cout << "error : malloc\n";
    return false;
  }
  if (!strings_to_buffer(vertexx, vert)) {
    std::cout << "error : malloc\n";
    return false;
  }
  
  //then the actual shader object
  vertshader = glCreateShader(GL_VERTEX_SHADER);
  if (glGetError() != GL_NO_ERROR) {
    std::cout << "error createShader\n";
    return false;
  }
  status++;
  glShaderSource(vertshader, vert.size(), vertexx, NULL);
  if (glGetError() != GL_NO_ERROR) {
    std::cout << "error shaderSource\n";
    return false;
  }
  glCompileShader(vertshader);
  if (glGetError() != GL_NO_ERROR) {
    std::cout << "error compileShader\n";
    return false;
  }
  glGetShaderiv(vertshader, GL_COMPILE_STATUS, &res);
  if (res == GL_FALSE) {
    std::cout << "error : vertshader compilation\n";
    return false;
  }
  if (glGetError() != GL_NO_ERROR) {
    std::cout << "error getshaderiv\n";
    return false;
  }
  
  //free free
  free_tab(vertexx);
  vertexx = NULL;
  std::cout << "vertshader compilation successful\n";
  
  //and then our frag shader
  //buffer
  frag = (char **)malloc(sizeof(char *) * (frags.size() + 1));
  if (!frag) {
    std::cout << "error : malloc\n";
    return false;
  }
  if (!strings_to_buffer(frag, frags)) {
    std::cout << "error : malloc\n";
    return false;
  }
  
  //shader object
  fragshader = glCreateShader(GL_FRAGMENT_SHADER);
  if (glGetError() != GL_NO_ERROR) {
    std::cout << "error createShader\n";
    return false;
  }
  status++;
  glShaderSource(fragshader, frags.size(), frag, NULL);
  if (glGetError() != GL_NO_ERROR) {
    std::cout << "error shaderSource\n";
    return false;
  }
  glCompileShader(fragshader);
  if (glGetError() != GL_NO_ERROR) {
    std::cout << "error compileShader\n";
    return false;
  }
  glGetShaderiv(fragshader, GL_COMPILE_STATUS, &res);
  if (glGetError() != GL_NO_ERROR) {
    std::cout << "error getshaderiv\n";
    return false;
  }
  if (res == GL_FALSE) {
    std::cout << "error : fragshader compilation\n";
    return false;
  }
  
  //free free
  free_tab(frag);
  frag = NULL;
  std::cout << "fragshader compilation successful\n";
  
  return true;
}

bool Shaders::set_shaderpgm(char *v, char *f) {
  //first initialize the shaders
  if (!this->set_shaders(v, f))
    return false;
  //then link them to the program ::
  shaderpgm = glCreateProgram();
  if (glGetError() != GL_NO_ERROR) {
    std::cout << "error create program\n";
    return false;
  }
  status++;
  glAttachShader(shaderpgm, vertshader);
  if (glGetError() != GL_NO_ERROR) {
    std::cout << "error attach vertshader\n";
    return false;
  }
  glAttachShader(shaderpgm, fragshader);
  if (glGetError() != GL_NO_ERROR) {
    std::cout << "error attach fragshader\n";
    return false;
  }
  glLinkProgram(shaderpgm);
  if (glGetError() != GL_NO_ERROR) {
    std::cout << "error linkProgram\n";
    return false;
  }
  
  std::cout << "shader program setup and link successful\n";
  
  return true;
}

bool Shaders::use() {
  glUseProgram(shaderpgm);
  if (glGetError() != GL_NO_ERROR) {
    std::cout << "error use shader program\n";
    return false;
  }
  //and finally, our uniform setters/inits
  glUniform1i(glGetUniformLocation(shaderpgm, "ourTex"), 0);
  if (glGetError() != GL_NO_ERROR) {
    std::cout << "error uniform setter (ourTex)\n";
    return false;
  }
  glUniform1i(glGetUniformLocation(shaderpgm, "istex"), 0);
  if (glGetError() != GL_NO_ERROR) {
    std::cout << "error uniform setter (ourTex)\n";
    return false;
  }
  return true;
}
