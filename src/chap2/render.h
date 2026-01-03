#include <fg/fg.h>

namespace fg_gl=fg::graphics::opengl;

struct Render{
private:
    int type;
    fg::graphics::gl_scene::GLScene scene;
    fg_gl::ShaderProgram program;
public:
    Render(int argc, char** argv);
    ~Render();
    void Draw();
    fgi::EulerAngleCamera* camera;
    fgi::PerspProjGenerator* proj_gen;
};
