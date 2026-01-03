#include <fg/fg.h>

namespace fg_gl=fg::graphics::opengl;

struct Render{
private:
    fg_gl::ShaderProgram program;
    fg_gl::ShaderProgram program_light;
    fg_gl::VAO vao;
    fg_gl::VAO vao_light;
    fg_gl::VBO vbo;
    std::unordered_map<std::string, std::shared_ptr<fg_gl::Texture2D>> tex;

    int type;
public:
    Render(int argc, char** argv);
    ~Render();
    void Draw();
    
    fgi::EulerAngleCamera* camera;
    fgi::PerspProjGenerator* proj_gen;
};
