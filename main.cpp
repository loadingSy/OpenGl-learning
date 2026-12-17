#include "imgui.h"
#include "imgui/backends/imgui_impl_opengl3.h"
#include "imgui/backends/imgui_impl_glfw.h"
#include "glad/glad.h"
#include "glfw/include/GLFW/glfw3.h"
#include <GL/gl.h>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <math.h>
#include <memory>
#include <minwindef.h>
#include <string.h>
#include <string>
#include "imgui/imgui.h"
#include "include/Camera.hpp"
#include "include/EBO.hpp"
#include "include/FilePaths.hpp"
#include "include/FileReader.hpp"
#include "include/Material.hpp"
#include "include/Mesh.hpp"
#include "include/Object.hpp"
#include "include/Shader.hpp"
#include "include/VAO.hpp"
#include "include/VBO.hpp"
#include "include/Vector.hpp"
#include "stb/stb_image.h"
#include "include/Image.hpp"
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <vector>
#include "Vector.hpp"
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/string_cast.hpp>
#include "Object.hpp"
#include "FileReader.hpp"
#define DEBUG_UNIFORM_LOGS









template <typename T>
void lerpValue(T &current, T target, T a);


//glfw
void windowScaleChanged(GLFWwindow* window, int width, int height);
void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods);
void glfwInputPolling(GLFWwindow* window);
void mouse_callback(GLFWwindow* window, double xPos, double yPos);


//global values
int mainWinHeight = 0;
int mainWinWidth = 0;

bool smoothFov = false;
float sprintFovMultiplier = 1.3f;
float targetFov = 45.0f;

Camera mainCam;

vector3 inputVector(0,0,0);
vector2 mouseInput(0,0);

int main()
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* mainWin = glfwCreateWindow(800, 800, "Open gl", NULL, NULL);
    if(mainWin == NULL)
    {
        std::cout << "Main Win failed to be initialized";
        return -1;
    }
    glfwGetWindowSize(mainWin, &mainWinWidth, &mainWinHeight);
    glfwMakeContextCurrent(mainWin);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD";
        return -1;
    }

    glViewport(0, 0, 800,800);

    glfwSetWindowSizeCallback(mainWin, windowScaleChanged);
    glfwSetKeyCallback(mainWin, key_callback);
    glfwSetCursorPosCallback(mainWin, mouse_callback);

    // Setup Dear ImGui context
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
    ImGui_ImplGlfw_InitForOpenGL(mainWin, true);
    ImGui_ImplOpenGL3_Init();

    std::vector<float> boxVertices = readFileToVector<float>(getProjectPath("assets/data/fullBoxVerticesData.txt"), ',');
    std::vector<GLuint> boxIndices = readFileToVector<GLuint>(getProjectPath("assets/data/boxIndices.txt"), ',');

    std::shared_ptr<Mesh> boxMesh = std::make_shared<Mesh>(
        Mesh(
                boxVertices.data(), boxVertices.size() * sizeof(float),
                boxIndices.data(), boxIndices.size() * sizeof(GLuint)
            )
    );

    std::shared_ptr<Shader> unlitShader = std::make_shared<Shader>(
        Shader(
            getProjectPath("assets/Shaders/unlit/defaultVertex.glsl"),
            getProjectPath("assets/Shaders/unlit/defaultFragment.glsl")
        )
    );

    std::shared_ptr<Shader> litShader = std::make_shared<Shader>(
        Shader(
            getProjectPath("assets/Shaders/unlit/defaultVertex.glsl"),
            getProjectPath("assets/Shaders/lit/litFragment.glsl")
        )
    );

    Image boxImage = Image(
        getProjectPath("assets/textures/container.png"), 4
    );
    Image boxSpecular = Image(
        getProjectPath("assets/textures/container_specular.png"), 4
    );
    Image boxEmission = Image(
        getProjectPath("assets/textures/container_emission.jpg"), 4
    );
    
    boxImage.bind(GL_TEXTURE0);
    boxSpecular.bind(GL_TEXTURE1);
    boxEmission.bind(GL_TEXTURE2);

    Material boxMaterial(litShader, &boxImage, &boxSpecular, &boxEmission);
    Material lightSrcMaterial(unlitShader);
    lightSrcMaterial.hasColor = true;
    lightSrcMaterial.color = vector3(1,1,1);

    Object boxObj(boxMesh, litShader, boxMaterial);
    Object lightSrcObj(boxMesh, unlitShader, lightSrcMaterial, Transform(vector3(0,4,0), vector3(0), vector3(1)));
    Object pointLightSrcObj(boxMesh, unlitShader, lightSrcMaterial, Transform(vector3(0,4,0), vector3(0), vector3(1)));

    std::vector<Object*> sceneBoxes;

    sceneBoxes.push_back(&boxObj);
    sceneBoxes.push_back(&lightSrcObj);
    sceneBoxes.push_back(&pointLightSrcObj);

    linkFloatAttributes(boxMesh->getVAO(), boxMesh->getVBO(), boxMesh->attribsList);
    
    
    
    //View Setup
    glm::mat4 projection(1.0f);
    float fov = 45.0f;

    mainCam.updateCameraVectors();
    mainCam.changePos(vector3(-6,0,0));
    mainCam.changeRotation(90,0);

    projection = glm::perspective(glm::radians(45.0f), (float)mainWinWidth/mainWinHeight, 0.01f, 10000.0f);


    bool renderBox = true;
    
    GLdouble lastTime = 0;
    GLdouble deltaTime = glfwGetTime();

    glEnable(GL_DEPTH_TEST);
    glClearColor(0.1,0.1,0.1, 0);
    
    while (!glfwWindowShouldClose(mainWin)) 
    {
        //DT calculation
        bool newSecond = false;
        static int lastSecond = glfwGetTime();
        

        if(lastSecond != static_cast<int>(glfwGetTime()))
        {
            newSecond = true;
            lastSecond = static_cast<int>(glfwGetTime());
        }

        double time = glfwGetTime();
        deltaTime = time - lastTime;
        
        lastTime = time;

        //Open gl
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        //Glfw
        glfwPollEvents();
        glfwInputPolling(mainWin);  

        //Imgui Setting
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();
        ImGui::DockSpaceOverViewport(0, ImGui::GetMainViewport(), ImGuiDockNodeFlags_PassthruCentralNode);
        ImGui::Begin("Editor");

        //Camera 
        mainCam.rotate(mouseInput.x, mouseInput.y);
        mainCam.move(inputVector*deltaTime);
        
        if(smoothFov)
        {
            lerpValue(fov, targetFov, 0.05f);
            if(fov == targetFov)
                smoothFov = false;
        }

        projection = glm::perspective(glm::radians(fov), (float)mainWinWidth/mainWinHeight, 0.01f, 10000.0f);

        boxObj.shader->setUniform("directionalLight.lightDir", glm::quat(lightSrcObj.transform.rotation.radians()) * glm::vec3(vector3::Forward), true);
        boxObj.shader->setUniform("directionalLight.lightColor", lightSrcObj.material.color);
        boxObj.shader->setUniform("cameraPos", mainCam.position);
        boxObj.shader->setUniform("directionalLight.ambientIntensity", 0.2f);
        boxObj.shader->setUniform("directionalLight.lightIntensity", 0.3f);
        boxObj.shader->setUniform("mat.specularPow", boxObj.material.specularPow);
        boxObj.mesh->getVAO()->bind();
        boxObj.material.applyUniforms();
        boxObj.render(mainCam.getMatrix(), projection);

        boxObj.shader->setUniform("pointLightsNumber", 1);
        boxObj.shader->setUniform("pointLights[0].ambientIntensity", 0.2f);
        boxObj.shader->setUniform("pointLights[0].lightIntensity", 1.0f);
        boxObj.shader->setUniform("pointLights[0].lightColor", pointLightSrcObj.material.color);
        boxObj.shader->setUniform("pointLights[0].lightPos", pointLightSrcObj.transform.position , true);
        boxObj.shader->setUniform("pointLights[0].constant", 1.0f, true);
        boxObj.shader->setUniform("pointLights[0].linear", 	0.09f, true);
        boxObj.shader->setUniform("pointLights[0].quadratic", 	0.032f, true);
        boxObj.shader->setUniform("cameraPos", mainCam.position);
        boxObj.shader->setUniform("mat.specularPow", boxObj.material.specularPow);
        boxObj.mesh->getVAO()->bind();
        boxObj.material.applyUniforms();
        boxObj.render(mainCam.getMatrix(), projection);

        lightSrcObj.mesh->getVAO()->bind();
        lightSrcObj.material.applyUniforms();
        lightSrcObj.render(mainCam.getMatrix(), projection);

        pointLightSrcObj.mesh->getVAO()->bind();
        pointLightSrcObj.material.applyUniforms();
        pointLightSrcObj.render(mainCam.getMatrix(), projection);

        //Imgui Ui
        static std::string fpsCounter = "Fps: " + std::to_string(1/deltaTime);
        static const char* fpsCounterC_str = fpsCounter.c_str();


        if(newSecond)
        {
            fpsCounter = "Fps: " + std::to_string(1/deltaTime);
            fpsCounterC_str = fpsCounter.c_str();
        }

        for(int i = 0; i < sceneBoxes.size(); i++)
        {
            Object *curBox = sceneBoxes[i];
            
            ImGui::PushID(i); 
            std::string name = std::string("Box") + std::to_string(i);
            if (ImGui::CollapsingHeader(name.c_str()))
            {
                ImGui::SliderFloat3("Position", &curBox->transform.position.x, -5, 5);
                ImGui::SliderFloat3("Rotation", &curBox->transform.rotation.x, -360, 360);
                ImGui::SliderFloat3("Scale", &curBox->transform.scale.x, 0.1, 4);
                ImGui::Checkbox("Render Image", &curBox->material.hasImage);
                ImGui::Checkbox("Has color", &curBox->material.hasColor);
                ImGui::ColorEdit3("Color", &curBox->material.color.x);
                ImGui::SliderFloat("Specular", &curBox->material.specularPow, 30, 180);
            } 

            ImGui::PopID();
        }

        ImGui::Checkbox("Render Box", &renderBox);
        ImGui::Separator();
        if (ImGui::CollapsingHeader("Camera")) 
        {
            ImGui::Text("Camera");
            ImGui::SliderFloat("X Sensitivity", &mainCam.sensitivity.x, 0.01f, 1.0f);
            ImGui::SliderFloat("Y Sensitivity", &mainCam.sensitivity.y, 0.01f, 1.0f);
            ImGui::SliderFloat("Fov", &fov, 5, 120);
            ImGui::Separator();
            ImGui::Text("%s", fpsCounterC_str);
        }
        
        
        
        
        //Imgui End
        ImGui::End();
        ImGui::Render();
        ImGui::UpdatePlatformWindows();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(mainWin);



        mouseInput = vector2(0,0);
    }

    

    glUseProgram(0);
    glfwTerminate();
}

void windowScaleChanged(GLFWwindow* window, int width, int height)
{
    glViewport(0,0, width, height);
    glfwGetWindowSize(window, &mainWinWidth, &mainWinHeight);
}

void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
    if(key == GLFW_KEY_SLASH && action == GLFW_PRESS)
    {
        bool cursorLocked = glfwGetInputMode(window, GLFW_CURSOR) ==  GLFW_CURSOR_DISABLED;
        if(cursorLocked)
            glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
        else
            glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    }
    if(key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
    {
        glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
    }
    if(key == GLFW_KEY_LEFT_SHIFT && action == GLFW_PRESS)
    {
        mainCam.speed = 10;
        smoothFov = true;
        targetFov *= sprintFovMultiplier;
    }
    if(key == GLFW_KEY_LEFT_SHIFT && action == GLFW_RELEASE)
    {
        mainCam.speed = 4;
        smoothFov = true;
        targetFov /= sprintFovMultiplier;
    }
}

void glfwInputPolling(GLFWwindow* window)
{
    if(glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        inputVector.z = 1;
    else if(glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        inputVector.z = -1;
    else
        inputVector.z = 0;
    if(glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        inputVector.x = 1;
    else if(glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        inputVector.x = -1;
    else
        inputVector.x = 0;
    if(glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS)
        inputVector.y = 1;
    else if(glfwGetKey(window, GLFW_KEY_CAPS_LOCK) == GLFW_PRESS)
        inputVector.y = -1;
    else
        inputVector.y = 0;

    //camera

    // if(glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS)
    //     mouseInput.x = 1;
    // else if(glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)
    //     mouseInput.x = -1;
    // else
    //     mouseInput.x = 0;
    // if(glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
    //     mouseInput.y = 1;
    // else if(glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
    //     mouseInput.y = -1;
    // else
    //     mouseInput.y = 0;

    }


void mouse_callback(GLFWwindow* window, double xPos, double yPos)
{
    static bool firstMouse = true;
    static float lastX = 0;
    static float lasyY = 0;

    if(glfwGetInputMode(window, GLFW_CURSOR) == GLFW_CURSOR_NORMAL || firstMouse)
    {
        lastX = xPos;
        lasyY = yPos;
        firstMouse = false;
        return;
    }
    mouseInput = vector2(xPos-lastX, lasyY-yPos);

    lastX = xPos;
    lasyY = yPos;
}




template <typename T>
void lerpValue(T &current, T target, T a)
{
    current = current + (target - current) * a;
}