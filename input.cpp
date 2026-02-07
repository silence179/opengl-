#include"input.h"
#include"Camera.hpp"
extern float mixvalue;
extern Camera camera;
extern float deltaTime;
extern float lastX;
extern float lastY;
extern bool firstMouse;
 void processInput(GLFWwindow* window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    //图层的渐变判断
    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS){
        mixvalue += 0.001f;
        if (mixvalue >= 1.0f)mixvalue = 1.0f;
    }
    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS){
        mixvalue -= 0.001f;
        if (mixvalue <= 0.0f)mixvalue = 0.0f;
    }

    //camera的移动判断
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        camera.ProcessKeyboardMovement(FORWARD, deltaTime);
    if(glfwGetKey(window,GLFW_KEY_A)==GLFW_PRESS)
        camera.ProcessKeyboardMovement(LEFT, deltaTime);
    if(glfwGetKey(window,GLFW_KEY_S)==GLFW_PRESS)
        camera.ProcessKeyboardMovement(BACKWARD, deltaTime);
    if(glfwGetKey(window,GLFW_KEY_D)==GLFW_PRESS)
        camera.ProcessKeyboardMovement(RIGHT, deltaTime);

}
void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
}
void mouse_callback(GLFWwindow* window, double xposIn, double yposIn) {
    float xpos = static_cast<float>(xposIn);
    float ypos = static_cast<float>(yposIn);

    if (firstMouse) {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos;

    lastX = xpos;
    lastY = ypos;

    camera.ProcessMouseMovement(xoffset, yoffset);
}
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset){//触控板有横向移动
    camera.ProcessMouseScroll(static_cast<float>(yoffset));
}
