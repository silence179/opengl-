#include"gladcommon.h"
#include"input.h"
#include"Shader.h"
#include"stb_image.h"
#include"Camera.hpp"
#include"Model.hpp"

unsigned int loadTexture(char const* path);
const float SCR_WIDTH = 800.0f;
const float SCR_HEIGHT = 600.0f;

glm::vec3 pointLightPositions[] = {
    glm::vec3(0.7f,  0.2f,  2.0f),
    glm::vec3(2.3f, -3.3f, -4.0f),
    glm::vec3(-4.0f,  2.0f, -12.0f),
    glm::vec3(0.0f,  0.0f, -3.0f)
};

float mixvalue = 0.5;

// camera
Camera camera(glm::vec3(0.0f, 0.0f, 3.0f));
float lastX = SCR_WIDTH / 2.0f;
float lastY = SCR_HEIGHT / 2.0f;
bool firstMouse = true;

// timing
float deltaTime = 0.0f;	// time between current frame and last frame
float lastFrame = 0.0f;

int main()
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);//3.3 version
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);//core mode

    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "LearnOpenGL", NULL, NULL);//创建窗口指针，由于c风格函数，需要对返回指针进行判断

    if (window == NULL)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();//销毁资源从而返回
        return -1;
    }
    glfwMakeContextCurrent(window);//绑定到上下文

    if (!gladLoadGL(glfwGetProcAddress))//初始化glad
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }
    glViewport(0, 0, 800, 600);

    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);//锁定鼠标

    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);//注册函数，在每次调整窗口大小时，更改视口大小
    glfwSetCursorPosCallback(window, mouse_callback);//注册函数，在鼠标移动时调用
    glfwSetScrollCallback(window, scroll_callback);//注册函数，在鼠标滚轮时调用

    Shader shaderProgram("shader.vertex", "shader.frag");//这里必须运行时pwd是根目录而不是build里面不然找不到函数
    Shader lightShader("shader.vertex", "lightshader.frag");

    Model ourmodel("package/backpack.obj");

    glEnable(GL_DEPTH_TEST);

    shaderProgram.setVec3("objectColor", 1.0f, 0.5f, 0.31f);
    shaderProgram.setVec3("lightColor", 1.0f, 1.0f, 1.0f);

    //渲染循环render
    while (!glfwWindowShouldClose(window))
    {
        //处理时间找到渲染帧时间
        float currentTime = glfwGetTime();
        deltaTime = currentTime - lastFrame;
        lastFrame = currentTime;
        //处理键盘输入
        processInput(window);
        
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);

        shaderProgram.use();
        glm::vec3 lightPos(1.2f, 1.0f, 2.0f);
 
        glm::mat4 projection = glm::mat4(1.0f);
        projection = glm::perspective(glm::radians(camera.Zoom), (800.0f / 600.0f), 0.1f, 100.0f);
        glm::mat4 model = glm::mat4(1.0f); 
        model = glm::translate(model, glm::vec3(0.0f,0.0f,0.0f));            
        model = glm::rotate(model, 0.f, glm::vec3(0.5f, 1.0f, 0.0f));    

        shaderProgram.setVec3("viewPos",camera.Position);

        
        glm::vec3 lightColor = glm::vec3(1.0f,1.0f,1.0f);

        glm::vec3 diffuseColor = lightColor * glm::vec3(0.5f); // 降低影响
        glm::vec3 ambientColor = diffuseColor * glm::vec3(0.2f); // 很低的影响
        
        //四个灯的光照系数
        for (int i = 0; i < 4; i++) {
            shaderProgram.setVec3("pointlights[" + std::to_string(i) + "].ambient", ambientColor);
            shaderProgram.setVec3("pointlights[" + std::to_string(i) + "].diffuse", diffuseColor);
            shaderProgram.setVec3("pointlights[" + std::to_string(i) + "].specular", 1.0f,1.0f,1.0f);
            shaderProgram.setFloat("pointlights[" + std::to_string(i) + "].constant", 1.0f);
            shaderProgram.setFloat("pointlights[" + std::to_string(i) + "].linear",
              0.22f);
            shaderProgram.setFloat("pointlights[" + std::to_string(i) + "].quadratic",  0.2f);
            shaderProgram.setVec3("pointlights[" + std::to_string(i) + "].position", pointLightPositions[i]);
        }
        //直射光的光照系数
        shaderProgram.setVec3("dirlight.direction", -0.2f, -1.0f, -0.3f);
        shaderProgram.setVec3("dirlight.diffuse",diffuseColor);
        shaderProgram.setVec3("dirlight.ambient",ambientColor);
        shaderProgram.setVec3("dirlight.specular", 1.0f, 1.0f, 1.0f);
        //手电筒的光照系数
        shaderProgram.setVec3("spotlight.position", camera.Position);
        shaderProgram.setVec3("spotlight.ambient", ambientColor);
        shaderProgram.setVec3("spotlight.diffuse", diffuseColor);
        shaderProgram.setVec3("spotlight.specular", 1.0f, 1.0f, 1.0f);
        shaderProgram.setFloat("spotlight.constant", 1.0f);
        shaderProgram.setFloat("spotlight.linear", 0.09f);
        shaderProgram.setFloat("spotlight.quadratic", 0.032f);
        shaderProgram.setVec3("spotlight.direction", camera.Front);
        shaderProgram.setFloat("spotlight.cutOff", glm::cos(glm::radians(12.5f)));

        shaderProgram.setFloat("material.shininess", 32.0f);

        shaderProgram.setMat4("view",camera.GetCameraViewMatrix());//设置变换参数
        shaderProgram.setMat4("projection",projection);//设置变换参数
        shaderProgram.setMat4("model", model);

        for (int i = 0; i < 4; i++) {

        }

        ourmodel.Draw(shaderProgram);
        glfwSwapBuffers(window);
        glfwPollEvents();

    }
    shaderProgram.del();

    glfwTerminate();

    return 0;
}
unsigned int loadTexture(char const * path)
{
    std::cout<<"Texture path sent to stbi:"<<path<<std::endl;
    unsigned int textureID;
    glGenTextures(1, &textureID);

    int width, height, nrComponents;
    unsigned char *data = stbi_load(path, &width, &height, &nrComponents, 0);
    if (data)
    {
        GLenum format;
        if (nrComponents == 1)
            format = GL_RED;
        else if (nrComponents == 3)
            format = GL_RGB;
        else if (nrComponents == 4)
            format = GL_RGBA;

        glBindTexture(GL_TEXTURE_2D, textureID);
        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        stbi_image_free(data);
    }
    else
    {
        std::cout << "Texture failed to load at path: " << path << std::endl;
        stbi_image_free(data);
    }

    return textureID;
}
