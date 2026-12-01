#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
using namespace std;

const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;
void framebuffer_size_callback();
void processInput(GLFWwindow *window);
// 顶点着色器:接受每个顶点的位置
const char *vertxShaderSource =
    "#version 330 core\n"
    "layout (location=0) in vec3 apos;\n"
    "void main\n"
    "{\n"
    "   gl_Position=vec4(aPos,1.0);\n"
    "}\n";
const char *fragmentShaderSource =
    "#version 330 core\n"
    "out vec4 FragColor;\n"
    "void main()\n"
    "{\n"
    "FragColor=vec4(1.0,0.5,0.2,1.0);\n"
    "}\n";
float vertices[] = {
    -0.375f, 0.5f, 0.0f,  // 左上
    -0.375f, -0.5f, 0.0f, // 左下
    0.375f, 0.5f, 0.0f,   // 右上
    0.375f, -0.5f, 0.0f   // 右下
};
int main()
{
    // 初始化GLFW 它负责创建窗口和处理窗口事件
    if (!glfwInit())
    {
    std:
        cerr << "Failed to initialize GLFW\n";
        return -1;
    }
    // 请求创建OpenGL3.3 CoreProfile 窗口
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    GLFWwindow *window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "OpenGL Square", nullptr, nullptr);
    if (window == nullptr)
    {
        std::cerr << "Failed to create GLFW window\n";
        glfwTerminate();
        return -1;
    }
    // 让这个窗口的opengl上下文成为当前上下文
    glfwMakeContextCurrent(window);
    // 注册窗口尺寸变化回调
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    // 加载 OpenGL 函数
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cerr << "Failed to initialize GLAD\n";
        glfwTerminate();
        return -1;
    }
    // 设置初始绘图区域,使用framebuffer的实际像素尺寸
    int framebufferWidth;
    int framebufferHeight;
    glfwGetFramebufferSize(window, &framebufferWidth, &framebufferHeight);
    glViewport(0, 0, framebufferWidth, framebufferHeight);
    // 创建VAO和VBO
    unsigned int VAO;
    unsigned int VBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    // 把顶点数组数据复制到VBO,并记录读取格式
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    // 属性0,对应aPos:每个顶点读3个float
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);

    // 创建并编译顶点着色器
    unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertxShaderSource, nullptr);
    glCompileShader(vertexShader);
    int success;
    char infoLog[512];
    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
}
void framebuffer_size_callback(GLFWwindow *window, int width, int height)
{
    glViewport(0, 0, width, height);
}