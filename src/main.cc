#include <iostream>
#include "render.h"


bool firstMouse = true;
float lastX =  800.0f / 2.0;
float lastY =  600.0 / 2.0;

// timing
float deltaTime = 0.0f;	// time between current frame and last frame
float lastFrame = 0.0f;

fgi::EulerAngleCamera camera(glm::vec3(0.0f, 0.0f, 3.0f), glm::vec3(0.0f, 0.0f, -1.0f), 0.0f, -90.0f);
fgi::PerspProjGenerator proj_gen((float)800/(float)600, 45.0f, 0.1f, 100.0f);


class EventVisitor{
public:
    void operator()(fgi::ExitEvent& event_data){
        exit(0);
    }
    void operator()(fgi::MouseMoveEvent& event_data){
        float xpos = static_cast<float>(event_data.x);
        float ypos = static_cast<float>(event_data.y);
        if (firstMouse)
        {
            lastX = xpos;
            lastY = ypos;
            firstMouse = false;
        }
        float xoffset = xpos - lastX;
        float yoffset = lastY - ypos; // reversed since y-coordinates go from bottom to top
        lastX = xpos;
        lastY = ypos;

        float sensitivity = 0.1f; // change this value to your liking
        xoffset *= sensitivity;
        yoffset *= sensitivity;

        camera.AddAngles(xoffset, yoffset);
    }
    void operator()(fgi::MouseWheelEvent& event_data){
        std::cout << "MouseWheelEvent " << event_data.wheel_delta << std::endl;
        proj_gen.AddFov(-event_data.wheel_delta);
    }
    void operator()(fgi::PaintEvent& event_data){
        glViewport(0, 0, 800, 600);
    }
    template<typename T>
    void operator()(T& event_data){}
};


void process_keyboard(
    const fgi::WindowState* state_
);


int main(int argc, char** argv){
    fgi::WindowConfig config;
    config.name = "MAIN";
    config.width = 800;
    config.height = 600;
    config.show_mouse = false;

    auto window = fgi::CreateWindow(config);
    const fgi::WindowState* state = window->GetState();

    fgi::WindowState last_state;
    last_state.time_stamp = 0;

    fgi::Event event;

    bool is_first_mouse = true;

    Render render(argc, argv);
    render.camera = &camera;
    render.proj_gen = &proj_gen;
    glClearColor(0.05f, 0.05f, 0.05f, 1.0f);

    while(true){
        float currentFrame = fg::utils::GetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        process_keyboard(state);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        render.Draw();

        window->SwapBuffer();

        fgi::CollectEvents();
        while(fgi::PollEvent(&event)){
            std::visit(
                EventVisitor(),
                event.data
            );
        }


    }
}


void process_keyboard(
    const fgi::WindowState* state_
){
    float cameraSpeed = static_cast<float>(2.5 * deltaTime);
    if (state_->button_map[static_cast<unsigned int>(fgi::Button::ESC)]){
        exit(0);
    }

    if (state_->button_map[static_cast<unsigned int>(fgi::Button::LETTER_W)]){
        camera.AddPosition(cameraSpeed * camera.GetFront());
    }
    if (state_->button_map[static_cast<unsigned int>(fgi::Button::LETTER_S)]){
        camera.AddPosition(-cameraSpeed * camera.GetFront());
    }
    if (state_->button_map[static_cast<unsigned int>(fgi::Button::LETTER_A)]){
        camera.AddPosition(-cameraSpeed * camera.GetRight());
    }
    if (state_->button_map[static_cast<unsigned int>(fgi::Button::LETTER_D)]){
        camera.AddPosition(cameraSpeed * camera.GetRight());
    }
    if (state_->button_map[static_cast<unsigned int>(fgi::Button::LETTER_E)]){
        camera.AddPosition(cameraSpeed * camera.GetUp());
    }
    if (state_->button_map[static_cast<unsigned int>(fgi::Button::LETTER_Q)]){
        camera.AddPosition(-cameraSpeed * camera.GetUp());
    }

}

