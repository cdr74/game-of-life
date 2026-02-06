#include "ui.h"
#include "game_logic.h"
#include "renderer.h"
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

void UI::applyDarkTheme() {
    ImGuiStyle& style = ImGui::GetStyle();

    // Colors
    ImVec4* colors = style.Colors;
    colors[ImGuiCol_Text] = ImVec4(0.95f, 0.96f, 0.98f, 1.00f);
    colors[ImGuiCol_TextDisabled] = ImVec4(0.50f, 0.50f, 0.50f, 1.00f);
    colors[ImGuiCol_WindowBg] = ImVec4(0.10f, 0.10f, 0.18f, 0.90f);
    colors[ImGuiCol_ChildBg] = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);
    colors[ImGuiCol_PopupBg] = ImVec4(0.08f, 0.08f, 0.08f, 0.94f);
    colors[ImGuiCol_Border] = ImVec4(0.20f, 0.20f, 0.30f, 0.50f);
    colors[ImGuiCol_BorderShadow] = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);
    colors[ImGuiCol_FrameBg] = ImVec4(0.15f, 0.15f, 0.25f, 0.54f);
    colors[ImGuiCol_FrameBgHovered] = ImVec4(0.20f, 0.20f, 0.35f, 0.40f);
    colors[ImGuiCol_FrameBgActive] = ImVec4(0.25f, 0.25f, 0.40f, 0.67f);
    colors[ImGuiCol_TitleBg] = ImVec4(0.10f, 0.10f, 0.18f, 1.00f);
    colors[ImGuiCol_TitleBgActive] = ImVec4(0.15f, 0.15f, 0.25f, 1.00f);
    colors[ImGuiCol_TitleBgCollapsed] = ImVec4(0.00f, 0.00f, 0.00f, 0.51f);
    colors[ImGuiCol_MenuBarBg] = ImVec4(0.14f, 0.14f, 0.14f, 1.00f);
    colors[ImGuiCol_ScrollbarBg] = ImVec4(0.02f, 0.02f, 0.02f, 0.53f);
    colors[ImGuiCol_ScrollbarGrab] = ImVec4(0.31f, 0.31f, 0.31f, 1.00f);
    colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.41f, 0.41f, 0.41f, 1.00f);
    colors[ImGuiCol_ScrollbarGrabActive] = ImVec4(0.51f, 0.51f, 0.51f, 1.00f);
    colors[ImGuiCol_CheckMark] = ImVec4(0.00f, 0.83f, 1.00f, 1.00f);
    colors[ImGuiCol_SliderGrab] = ImVec4(0.00f, 0.83f, 1.00f, 0.78f);
    colors[ImGuiCol_SliderGrabActive] = ImVec4(0.00f, 0.53f, 1.00f, 1.00f);
    colors[ImGuiCol_Button] = ImVec4(0.20f, 0.20f, 0.35f, 0.40f);
    colors[ImGuiCol_ButtonHovered] = ImVec4(0.25f, 0.25f, 0.45f, 1.00f);
    colors[ImGuiCol_ButtonActive] = ImVec4(0.15f, 0.15f, 0.30f, 1.00f);
    colors[ImGuiCol_Header] = ImVec4(0.20f, 0.20f, 0.35f, 0.55f);
    colors[ImGuiCol_HeaderHovered] = ImVec4(0.25f, 0.25f, 0.45f, 0.80f);
    colors[ImGuiCol_HeaderActive] = ImVec4(0.30f, 0.30f, 0.50f, 1.00f);
    colors[ImGuiCol_Separator] = ImVec4(0.20f, 0.20f, 0.30f, 0.50f);
    colors[ImGuiCol_SeparatorHovered] = ImVec4(0.30f, 0.30f, 0.45f, 0.78f);
    colors[ImGuiCol_SeparatorActive] = ImVec4(0.40f, 0.40f, 0.60f, 1.00f);
    colors[ImGuiCol_ResizeGrip] = ImVec4(0.00f, 0.83f, 1.00f, 0.20f);
    colors[ImGuiCol_ResizeGripHovered] = ImVec4(0.00f, 0.83f, 1.00f, 0.67f);
    colors[ImGuiCol_ResizeGripActive] = ImVec4(0.00f, 0.83f, 1.00f, 0.95f);
    colors[ImGuiCol_Tab] = ImVec4(0.20f, 0.20f, 0.35f, 0.86f);
    colors[ImGuiCol_TabHovered] = ImVec4(0.25f, 0.25f, 0.45f, 0.80f);
    colors[ImGuiCol_TabActive] = ImVec4(0.25f, 0.25f, 0.40f, 1.00f);
    colors[ImGuiCol_TabUnfocused] = ImVec4(0.15f, 0.15f, 0.25f, 0.97f);
    colors[ImGuiCol_TabUnfocusedActive] = ImVec4(0.20f, 0.20f, 0.35f, 1.00f);

    // Style
    style.WindowRounding = 8.0f;
    style.FrameRounding = 4.0f;
    style.GrabRounding = 4.0f;
    style.ScrollbarRounding = 4.0f;
    style.WindowPadding = ImVec2(12.0f, 12.0f);
    style.FramePadding = ImVec2(8.0f, 4.0f);
    style.ItemSpacing = ImVec2(12.0f, 8.0f);
    style.ItemInnerSpacing = ImVec2(8.0f, 6.0f);
    style.IndentSpacing = 25.0f;
    style.ScrollbarSize = 15.0f;
    style.GrabMinSize = 10.0f;
}

bool UI::initialize(GLFWwindow* window) {
    // Setup Dear ImGui context
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

    // Increase font size for better readability
    io.FontGlobalScale = 1.5f;

    // Setup Platform/Renderer backends
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");

    // Apply dark theme
    applyDarkTheme();

    return true;
}

void UI::beginFrame() {
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
}

void UI::render(GameLogic& gameLogic, Renderer* renderer) {
    // Control panel window (top-left corner)
    ImGui::SetNextWindowPos(ImVec2(20, 20), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2(320, 0), ImGuiCond_FirstUseEver);

    ImGui::Begin("Conway's Game of Life", nullptr, ImGuiWindowFlags_NoCollapse);

    ImGui::Text("Conway's Game of Life");
    ImGui::Separator();

    // Generation and population display
    ImGui::Text("Generation: %d", gameLogic.getGeneration());
    ImGui::Text("Population: %d", gameLogic.getPopulation());
    ImGui::Text("Grid: %dx%d", gameLogic.getGridWidth(), gameLogic.getGridHeight());

    ImGui::Separator();

    // Pause/Resume button
    if (gameLogic.isPaused()) {
        if (ImGui::Button("Resume", ImVec2(-1, 0))) {
            gameLogic.togglePause();
        }
    } else {
        if (ImGui::Button("Pause", ImVec2(-1, 0))) {
            gameLogic.togglePause();
        }
    }

    ImGui::Separator();

    // Speed slider
    GameLogic::Parameters& params = gameLogic.getParameters();
    ImGui::SliderFloat("Speed", &params.generationsPerSecond, 1.0f, 60.0f, "%.0f gen/s");

    ImGui::Separator();

    // Grid size slider
    int prevGridSize = gridSize_;
    ImGui::SliderInt("Grid Size", &gridSize_, 10, 1000, "%d");
    if (gridSize_ != prevGridSize) {
        gameLogic.resize(gridSize_);
        if (renderer) {
            renderer->onGridResize(gridSize_, gridSize_);
        }
    }

    ImGui::Separator();

    // Initial percentage slider
    ImGui::SliderFloat("Initial %", &activePercentage_, 5.0f, 95.0f, "%.0f%%");

    // Restart button
    if (ImGui::Button("Restart", ImVec2(-1, 0))) {
        gameLogic.reset(activePercentage_);
    }

    ImGui::Separator();

    // Info
    ImGui::TextWrapped("Watch patterns emerge from chaos!");

    ImGui::End();
}

void UI::endFrame() {
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

void UI::shutdown() {
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
}
