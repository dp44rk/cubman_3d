#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <iostream>

#include "Shader.h"
#include "Cube.h"
#include "Node.h"
#include "Pose.h"
#include "Animator.h"
#include "Skeleton.h"
#include "Cubeman.h"
#include "Camera.h"

static Camera gCam;
int cameraMode = 1; // 0: side, 1: over-the-shoulder, 2: front

static void framebuffer_size_callback(GLFWwindow*, int w, int h) {
    glViewport(0, 0, w, h);
    gCam.setViewport(w, h);
}

static void keyCallback(GLFWwindow* win, int key, int sc, int action, int mods) {
    if (action != GLFW_PRESS && action != GLFW_REPEAT) return;

    // camera preset
    if (key == GLFW_KEY_1) { // side
        gCam.ortho = false;
        gCam.lookAt({ 0, -5.0f, 0 }, { 0,0,0 }, { 0,0,1.0f });
        cameraMode = 0;
    }
	if (key == GLFW_KEY_2) { // over-the-shoulder view
		gCam.ortho = false;
		gCam.lookAt(
			{ +4.0f, +0.0f, +3.0f }, { 0.0f,  0.0f, 0.0f }, { 0.0f,  0.0f, 0.2f }
		);
        cameraMode = 1;
	}
    if (key == GLFW_KEY_3) { // front
        gCam.ortho = false;
        gCam.lookAt({ -4.0f, +0.0f, +2.0f }, { 0.0f,  0.0f, 0.0f }, { 0.0f,  0.0f, 0.2f });
        cameraMode = 2;
    }

    // zoom
    if (key == GLFW_KEY_EQUAL) { // +
        if (gCam.ortho) gCam.orthoSize = std::max(0.1f, gCam.orthoSize * 0.85f);
        else            gCam.fovDeg = std::max(20.0f, gCam.fovDeg - 4.0f);
    }
    if (key == GLFW_KEY_MINUS) { // -
        if (gCam.ortho) gCam.orthoSize = std::min(20.0f, gCam.orthoSize * 1.15f);
        else            gCam.fovDeg = std::min(90.0f, gCam.fovDeg + 4.0f);
    }

    // Move camera
    const float step = 0.2f;
    if (cameraMode == 0) {
		if (key == GLFW_KEY_W ) gCam.move({ 0.0f, 0, +step }); // up
		if (key == GLFW_KEY_S) gCam.move({ 0.0f, 0, -step }); // down
		if (key == GLFW_KEY_A) gCam.move({ -step, 0.0f, 0.0f }); // left
		if (key == GLFW_KEY_D) gCam.move({ +step, 0.0f, 0.0f }); // right
    }
    else if (cameraMode == 1) {
		if (key == GLFW_KEY_W ) gCam.move({ 0, 0.0f, +step }); // up
		if (key == GLFW_KEY_S) gCam.move({ 0, 0.0f, -step }); // down
		if (key == GLFW_KEY_A) gCam.move({ 0, -step,  0.0f}); // left
		if (key == GLFW_KEY_D) gCam.move({ 0, +step, 0.0f }); // right
    }
    else if (cameraMode == 2) {
		if (key == GLFW_KEY_A ) gCam.move({ 0.0f, +step, 0.0f });
		if (key == GLFW_KEY_D) gCam.move({ 0.0f, -step, 0.0f });
		if (key == GLFW_KEY_W) gCam.move({ 0, 0.0f, +step });
		if (key == GLFW_KEY_S) gCam.move({ 0, 0.0f, -step });
    }


    if (key == GLFW_KEY_ESCAPE) glfwSetWindowShouldClose(win, true);
}

int main() {
    // GLFW/Window
    if (!glfwInit()) return -1;
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    int W = 800, H = 600;
    GLFWwindow* window = glfwCreateWindow(W, H, "Cubeman Swimming", nullptr, nullptr);
    if (!window) { glfwTerminate(); return -1; }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetKeyCallback(window, keyCallback);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Failed to init GLAD\n";
        return -1;
    }

    // Camera preset (start from over-the-shoulder)
    gCam.setViewport(W, H);
    gCam.ortho = false;
    gCam.lookAt({ +4.0f, +0.0f, +3.0f }, { 0.0f,  0.0f, 0.0f }, { 0.0f,  0.0f, 0.2f });


    // Shader / Cube / Skeleton
    Shader shader("basic.vert", "basic.frag");
    Cube   cube;  cube.create();

    Skeleton skel;
    skel.buildCubeman();

    // Body를 Z축 +90° 회전 → 머리(-X), 몸 길이축 = X축
    skel.rig["Body"]->setRotXYZ({ 0.0f, 0.0f, +glm::half_pi<float>() });

    // 4-frame freestyle cycle (t = 0, 0.33, 0.66, 1.0)
    Animator freestyle;
    freestyle.duration = 1.0f;  // 1 cycle = 1s (원하면 바꿔도 됨)
    freestyle.keys = {
        {0.0f, Pose{}
            .setRot("R_Arm",      { 0.0f, 0, 0 })
            .setRot("L_Arm",      { -glm::pi<float>(), 0, 0 })
            .setRot("R_Forearm",  { 0.0f, 0, 0 })
            .setRot("L_Forearm",  { -glm::pi<float>(), 0, 0})
            .setRot("R_UpperLeg", {  glm::radians(+15.f), 0, 0 })
            .setRot("L_UpperLeg", {  glm::radians(-15.f), 0, 0 })
            .setRot("R_LowerLeg", {  glm::radians(-9.f),  0, 0 })
            .setRot("L_LowerLeg", {  glm::radians(+9.f),  0, 0 })
        },
        {0.33f, Pose{}
            .setRot("R_Arm",      { -glm::radians(90.f), 0, 0 })
            .setRot("L_Arm",      { -glm::radians(270.f), 0, 0 })
            .setRot("R_Forearm",  { -glm::radians(80.f), 0, 0 })
            .setRot("L_Forearm",  { -glm::radians(30.f), 0, 0 })
            .setRot("R_UpperLeg", {  glm::radians(-10.f), 0, 0 })
            .setRot("L_UpperLeg", {  glm::radians(+10.f), 0, 0 })
            .setRot("R_LowerLeg", {  glm::radians(+6.f),  0, 0 })
            .setRot("L_LowerLeg", {  glm::radians(-6.f),  0, 0 })
        },
        {0.66f, Pose{}
            .setRot("R_Arm",      { -glm::radians(180.f), 0, 0 })
            .setRot("L_Arm",      { -glm::radians(360.f), 0, 0})
            .setRot("R_Forearm",  { -glm::radians(25.f), 0, 0 })
            .setRot("L_Forearm",  { -glm::radians(60.f), 0, 0 })
            .setRot("R_UpperLeg", {  glm::radians(+12.f), 0, 0 })
            .setRot("L_UpperLeg", {  glm::radians(-12.f), 0, 0 })
            .setRot("R_LowerLeg", {  glm::radians(-7.f),  0, 0 })
            .setRot("L_LowerLeg", {  glm::radians(+7.f),  0, 0 })
        },
        {1.0f, Pose{}
            .setRot("R_Arm",      { -glm::two_pi<float>(), 0, 0 })
            .setRot("L_Arm",      { -glm::radians(540.f),0,0})
            .setRot("R_Forearm",  { -glm::radians(55.f), 0, 0 })
            .setRot("L_Forearm",  { -glm::radians(20.f), 0, 0 })
            .setRot("R_UpperLeg", {  glm::radians(0.f),  0, 0 })
            .setRot("L_UpperLeg", {  glm::radians(0.f),  0, 0 })
            .setRot("R_LowerLeg", {  glm::radians(0.f),  0, 0 })
            .setRot("L_LowerLeg", {  glm::radians(0.f),  0, 0 })
        },
    };

    freestyle.sortKeys();
    freestyle.rebuildChannelsFromKeys(); // (옵션) 캐시


    Animator backstroke;
    backstroke.duration = 1.0f;  // 1 cycle = 1s
    backstroke.keys = {
        {0.0f, Pose{}
            .setRot("R_Arm",      {  0.0f, 0, 0 })
            .setRot("L_Arm",      {  glm::pi<float>(), 0, 0 })
            .setRot("R_Forearm",  {  glm::radians(25.f), 0, 0 })
            .setRot("L_Forearm",  {  glm::radians(55.f), 0, 0 })

            .setRot("R_UpperLeg", {  glm::radians(+12.f), 0, 0 })
            .setRot("L_UpperLeg", {  glm::radians(-12.f), 0, 0 })
            .setRot("R_LowerLeg", {  glm::radians(-7.f),  0, 0 })
            .setRot("L_LowerLeg", {  glm::radians(+7.f),  0, 0 })
        },
        {0.33f, Pose{}
            .setRot("R_Arm",      {  glm::radians(+90.f), 0, 0 })
            .setRot("L_Arm",      {  glm::radians(+270.f), 0, 0 })
            .setRot("R_Forearm",  {  glm::radians(35.f), 0, 0 })
            .setRot("L_Forearm",  {  glm::radians(25.f), 0, 0 })

            .setRot("R_UpperLeg", {  glm::radians(-10.f), 0, 0 })
            .setRot("L_UpperLeg", {  glm::radians(+10.f), 0, 0 })
            .setRot("R_LowerLeg", {  glm::radians(+6.f),  0, 0 })
            .setRot("L_LowerLeg", {  glm::radians(-6.f),  0, 0 })
        },
        {0.66f, Pose{}
            .setRot("R_Arm",      {  glm::radians(+180.f), 0, 0 })
            .setRot("L_Arm",      {  glm::radians(+360.f), 0, 0})
            .setRot("R_Forearm",  {  glm::radians(20.f), 0, 0 })
            .setRot("L_Forearm",  {  glm::radians(45.f), 0, 0 })

            .setRot("R_UpperLeg", {  glm::radians(+11.f), 0, 0 })
            .setRot("L_UpperLeg", {  glm::radians(-11.f), 0, 0 })
            .setRot("R_LowerLeg", {  glm::radians(-6.f),  0, 0 })
            .setRot("L_LowerLeg", {  glm::radians(+6.f),  0, 0 })
        },
        {1.0f, Pose{}
            .setRot("R_Arm",      {  glm::two_pi<float>(), 0, 0 })
            .setRot("L_Arm",      {  glm::two_pi<float>()+glm::radians(180.f), 0, 0 })
            .setRot("R_Forearm",  {  glm::radians(30.f), 0, 0 })
            .setRot("L_Forearm",  {  +glm::radians(25.f), 0, 0 })

            .setRot("R_UpperLeg", {  glm::radians(0.f),  0, 0 })
            .setRot("L_UpperLeg", {  glm::radians(0.f),  0, 0 })
            .setRot("R_LowerLeg", {  glm::radians(0.f),  0, 0 })
            .setRot("L_LowerLeg", {  glm::radians(0.f),  0, 0 })
        },
    };

    backstroke.sortKeys();
    backstroke.rebuildChannelsFromKeys();  // (옵션)



    // Loop
    double prev = glfwGetTime();
    while (!glfwWindowShouldClose(window)) {
        double now = glfwGetTime();
        float dt = float(now - prev); prev = now;

        freestyle.update(dt);
        freestyle.apply(skel.rig);

        glEnable(GL_DEPTH_TEST);
        glClearColor(0.08f, 0.11f, 0.15f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glm::mat4 VP = gCam.vp();
        shader.use();
        skel.draw(VP, shader, cube);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}
