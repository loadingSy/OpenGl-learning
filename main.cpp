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
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);


//global values
int mainWinHeight = 0;
int mainWinWidth = 0;

bool smoothFov = false;
float sprintFovMultiplier = 1.3f;
float targetFov = 45.0f;

float innerAngle = 6;
float outerAngle = 10;
float angleDifference = outerAngle/innerAngle;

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
    glfwSetScrollCallback(mainWin, scroll_callback);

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
        getProjectPath("assets/textures/metalCrateAlbedo.png"), 4
    );
    Image boxSpecular = Image(
        getProjectPath("assets/textures/metalCrateSpecular.png"), 4
    );
    Image boxEmission = Image(
        getProjectPath("assets/textures/container_emission.jpg"), 4
    );
    
    boxImage.bind(GL_TEXTURE0);
    boxSpecular.bind(GL_TEXTURE1);
    boxEmission.bind(GL_TEXTURE2);

    Material boxMaterial(litShader, &boxImage, &boxSpecular);

    std::vector<Object> boxObjects;
    boxObjects.reserve(4);
    boxObjects.emplace_back(boxMesh, litShader, boxMaterial,
        Transform(vector3(0, 0, 0), vector3(0), vector3(1)));

    Material blueBoxMaterial = boxMaterial;
    blueBoxMaterial.hasColor = true;
    blueBoxMaterial.color = vector3(0.55f, 0.75f, 1.0f);
    boxObjects.emplace_back(boxMesh, litShader, blueBoxMaterial,
        Transform(vector3(0, 0, 2.5f), vector3(0, 20, 0), vector3(1)));

    Material redBoxMaterial = boxMaterial;
    redBoxMaterial.hasColor = true;
    redBoxMaterial.color = vector3(1.0f, 0.55f, 0.5f);
    boxObjects.emplace_back(boxMesh, litShader, redBoxMaterial,
        Transform(vector3(0, 0, -2.5f), vector3(0, -20, 0), vector3(1)));

    Material greenBoxMaterial = boxMaterial;
    greenBoxMaterial.hasColor = true;
    greenBoxMaterial.color = vector3(0.55f, 1.0f, 0.6f);
    boxObjects.emplace_back(boxMesh, litShader, greenBoxMaterial,
        Transform(vector3(0, 2.5f, 0), vector3(15, 0, 15), vector3(1)));

    Material directionalMarkerMaterial(unlitShader);
    directionalMarkerMaterial.hasColor = true;
    directionalMarkerMaterial.color = vector3(1.0f, 0.9f, 0.35f);
    Object lightSrcObj(boxMesh, unlitShader, directionalMarkerMaterial,
        Transform(vector3(0, 4, 0), vector3(0, 0, 0), vector3(0.25f)));

    struct PointLightSetup
    {
        vector3 position;
        vector3 color;
    };
    const std::vector<PointLightSetup> pointLightSetups = {
        {vector3(1.5f, 2.5f, 3.5f), vector3(1.0f, 0.25f, 0.2f)},
        {vector3(1.5f, 2.5f, -3.5f), vector3(0.2f, 0.4f, 1.0f)},
        {vector3(-2.0f, 1.0f, 0.0f), vector3(0.25f, 1.0f, 0.3f)},
        {vector3(2.5f, -1.5f, 0.0f), vector3(1.0f, 0.75f, 0.2f)}
    };
    std::vector<Object> pointLightSrcObjects;
    pointLightSrcObjects.reserve(pointLightSetups.size());
    for (const PointLightSetup& setup : pointLightSetups)
    {
        Material markerMaterial(unlitShader);
        markerMaterial.hasColor = true;
        markerMaterial.color = setup.color;
        pointLightSrcObjects.emplace_back(boxMesh, unlitShader, markerMaterial,
            Transform(setup.position, vector3(0), vector3(0.2f)));
    }

    Material spotLightMarkerMaterial(unlitShader);
    spotLightMarkerMaterial.hasColor = true;
    spotLightMarkerMaterial.color = vector3(0.3f, 0.9f, 1.0f);
    Object spotLightSrcObj(boxMesh, unlitShader, spotLightMarkerMaterial,
        Transform(vector3(0, 4, 0), vector3(-90, 0, 0), vector3(0.25f)));

    std::vector<Object*> sceneObjects;
    sceneObjects.reserve(boxObjects.size() + pointLightSrcObjects.size() + 2);
    for (Object& box : boxObjects)
        sceneObjects.push_back(&box);
    sceneObjects.push_back(&lightSrcObj);
    for (Object& pointLight : pointLightSrcObjects)
        sceneObjects.push_back(&pointLight);
    sceneObjects.push_back(&spotLightSrcObj);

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

        litShader->use();
        litShader->setUniform("directionalLight.lightDir",
            glm::quat(lightSrcObj.transform.rotation.radians()) * glm::vec3(vector3::Forward));
        litShader->setUniform("directionalLight.lightColor", lightSrcObj.material.color);
        litShader->setUniform("directionalLight.ambientIntensity", 0.2f);
        litShader->setUniform("directionalLight.lightIntensity", 0.3f);
        litShader->setUniform("cameraPos", mainCam.position);

        litShader->setUniform("pointLightsNumber", static_cast<int>(pointLightSrcObjects.size()));
        for (std::size_t i = 0; i < pointLightSrcObjects.size(); ++i)
        {
            const std::string prefix = "pointLights[" + std::to_string(i) + "].";
            const Object& pointLight = pointLightSrcObjects[i];
            litShader->setUniform((prefix + "ambientIntensity").c_str(), 0.15f);
            litShader->setUniform((prefix + "lightIntensity").c_str(), 2.0f);
            litShader->setUniform((prefix + "lightColor").c_str(), pointLight.material.color);
            litShader->setUniform((prefix + "lightPos").c_str(), pointLight.transform.position);
            litShader->setUniform((prefix + "constant").c_str(), 1.0f);
            litShader->setUniform((prefix + "linear").c_str(), 0.09f);
            litShader->setUniform((prefix + "quadratic").c_str(), 0.032f);
        }

        litShader->setUniform("spotLightsNumber", 1);
        litShader->setUniform("spotLights[0].ambientIntensity", 0.1f);
        litShader->setUniform("spotLights[0].lightIntensity", 0.8f);
        litShader->setUniform("spotLights[0].lightColor", spotLightSrcObj.material.color);
        litShader->setUniform("spotLights[0].lightPos", spotLightSrcObj.transform.position);
        litShader->setUniform("spotLights[0].lightDir",
            glm::quat(spotLightSrcObj.transform.rotation.radians()) * glm::vec3(vector3::Forward));
        litShader->setUniform("spotLights[0].innerAngle", cos(glm::radians(innerAngle)));
        litShader->setUniform("spotLights[0].outerAngle", cos(glm::radians(outerAngle)));

        if (renderBox)
        {
            for (Object& box : boxObjects)
            {
                box.mesh->getVAO()->bind();
                box.material.applyUniforms();
                box.shader->setUniform("mat.specularPow", box.material.specularPow);
                box.render(mainCam.getMatrix(), projection);
            }
        }

        lightSrcObj.mesh->getVAO()->bind();
        lightSrcObj.material.applyUniforms();
        lightSrcObj.render(mainCam.getMatrix(), projection);
        for (Object& pointLight : pointLightSrcObjects)
        {
            pointLight.mesh->getVAO()->bind();
            pointLight.material.applyUniforms();
            pointLight.render(mainCam.getMatrix(), projection);
        }
        spotLightSrcObj.mesh->getVAO()->bind();
        spotLightSrcObj.material.applyUniforms();
        spotLightSrcObj.render(mainCam.getMatrix(), projection);

        //Imgui Ui
        static std::string fpsCounter = "Fps: " + std::to_string(1/deltaTime);
        static const char* fpsCounterC_str = fpsCounter.c_str();


        if(newSecond)
        {
            fpsCounter = "Fps: " + std::to_string(1/deltaTime);
            fpsCounterC_str = fpsCounter.c_str();
        }

        for(int i = 0; i < sceneObjects.size(); i++)
        {
            Object *curBox = sceneObjects[i];
            
            ImGui::PushID(i); 
            std::string name = std::string("Object ") + std::to_string(i);
            if (ImGui::CollapsingHeader(name.c_str()))
            {
                ImGui::SliderFloat3("Position", &curBox->transform.position.x, -5, 5);
                ImGui::SliderFloat3("Rotation", &curBox->transform.rotation.x, -360, 360);
                ImGui::SliderFloat3("Scale", &curBox->transform.scale.x, 0.1, 4);
                ImGui::Checkbox("Render Image", &curBox->material.hasImage);
                ImGui::Checkbox("Has color", &curBox->material.hasColor);
                ImGui::Checkbox("Use Specular Map", &curBox->material.hasSpecularMap);
                ImGui::ColorEdit3("Color", &curBox->material.color.x);
                ImGui::SliderFloat("Specular", &curBox->material.specularPow, 8, 128);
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

void scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
{
    innerAngle += 0.1*yoffset;
    outerAngle = innerAngle * angleDifference;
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