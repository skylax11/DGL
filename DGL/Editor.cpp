#include "Editor.h"
#include "imgui/imgui.h"
#include "imgui/imgui_impl_glfw.h"
#include "imgui/imgui_impl_opengl3.h"

Editor::Editor(GLFWwindow* window, DirectionalLight& sun_) : window(window), sun(sun_)
{
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();                       // ImGui's own state
    ImGui_ImplGlfw_InitForOpenGL(window, true);   // true: install its input callbacks, chaining ours
    ImGui_ImplOpenGL3_Init("#version 330");       // GLSL version for its shaders

    // start the sliders from the light's current direction
    azimuth = glm::degrees(glm::atan(sun.direction.z, sun.direction.x));
    elevation = glm::degrees(glm::asin(sun.direction.y));
}

Editor::~Editor()
{
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
}

void Editor::draw(CameraController* camCt)
{
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    if (ImGui::IsKeyPressed(ImGuiKey_F1, false))
        camCt->toggleCursor(window);

    ImGui::SetNextWindowPos(ImVec2(0,0),ImGuiCond_Always);

    ImGui::Begin("Gunes", nullptr, ImGuiWindowFlags_AlwaysAutoResize);

    bool changed = ImGui::SliderFloat("Yatay aci", &azimuth, -180.0f, 180.0f, "%.0f");
    changed |= ImGui::SliderFloat("Yukseklik", &elevation, 5.0f, 85.0f, "%.0f");
    if (changed)
    {
        // angles instead of raw x/y/z: the direction always stays unit length
        float a = glm::radians(azimuth);
        float e = glm::radians(elevation);
        sun.direction = glm::vec3(glm::cos(e) * glm::cos(a), glm::sin(e), glm::cos(e) * glm::sin(a));
    }

    ImGui::SliderFloat("Golge alani", &sun.halfSize, 5.0f, 50.0f);
    ImGui::SliderFloat("Ortam isigi", &sun.ambient, 0.0f, 1.0f);
    ImGui::SliderFloat("Bias", &sun.shadowBias, 0.0f, 0.02f, "%.4f");

    ImGui::End();

    ImGui::Render();                                          // build the draw lists
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());   // the actual glDraw calls
}
