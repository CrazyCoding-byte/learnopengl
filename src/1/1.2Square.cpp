#include <iostream>

#include <glad/glad.h>
#include <GLFW/glfw3.h>

const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;
/**
 *
 * VBO 中的颜色
  → 顶点着色器输入 aColor
  → 顶点着色器输出 vertexColor
  → 光栅化时插值
  → 片段着色器输入 vertexColor
 */
// 顶点着色器：GPU 对每个顶点执行一次。
// location 0 接收位置，location 1 接收颜色；aPos/aColor 的数据来源由 VAO 配置。
const char *vertexShaderSource =
    "#version 330 core\n"
    "layout (location = 0) in vec3 aPos;\n"
    "layout (location = 1) in vec3 aColor;\n" // 顶点着色器的输入
    "layout(location=2 ) in vec2 aTexCoord;\n"
    "out vec3 vertexColor;\n" // 顶点着色器的输出 把这个颜色从顶点着色器传给下一阶段的接口变量。
    "out vec2 texCoord;\n"
    "void main()\n"
    "{\n"
    "    gl_Position = vec4(aPos, 1.0);\n"
    "    vertexColor = aColor;\n"
    "texCoord = aTexCoord;\n"
    "}\n";

// 片段着色器：对图形覆盖到的每个片段执行。
// vertexColor 是光栅化阶段根据顶点颜色插值得到的值；
// brightness 是 C++ 每次绘制时传入的统一亮度参数。
const char *fragmentShaderSource =
    "#version 330 core\n"
    "in vec3 vertexColor;\n"
    "uniform float brightness;\n"
    "out vec4 FragColor;\n"
    "void main()\n"
    "{\n"
    "    FragColor = vec4(vertexColor * brightness, 1.0);\n"
    "}\n";

// 每个顶点由 6 个 float 组成，顺序为：位置 x、y、z，然后颜色 r、g、b。
// 四个顶点按左上、左下、右上、右下排列，供 GL_TRIANGLE_STRIP 组成两个三角形。
const float vertices[] = {
    -0.375f, 0.5f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f,  // 左上
    -0.375f, -0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, // 左下
    0.375f, 0.5f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f,   // 右上
    0.375f, -0.5f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f   // 右下
};

// 函数声明：先告诉编译器这些函数的名称、参数和返回值类型，
// 函数实现放在 main() 后面。
void framebuffer_size_callback(GLFWwindow *window, int width, int height);
void processInput(GLFWwindow *window);
GLFWwindow *initializeWindow();
GLuint compileShader(GLenum shaderType, const char *source, const char *stageName);
GLuint createShaderProgram();
void createSquareGeometry(GLuint &VAO, GLuint &VBO);
void renderLoop(GLFWwindow *window, GLuint VAO, GLuint shaderProgram,
                GLint brightnessLocation);

int main()
{
    // 程序入口：按顺序初始化窗口、着色器和正方形，运行绘制循环，最后释放资源。
    // 第一步：创建窗口、OpenGL 上下文，并初始化 GLAD。
    GLFWwindow *window = initializeWindow();
    if (window == nullptr)
    {
        return -1;
    }

    // 第二步：分别编译顶点/片段着色器，再链接成绘制时使用的程序。
    GLuint shaderProgram = createShaderProgram();
    if (shaderProgram == 0)
    {
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    // uniform 变量名由着色器定义；查询它在此程序中的位置，之后才能从 C++ 传值。
    GLint brightnessLocation = glGetUniformLocation(shaderProgram, "brightness");
    if (brightnessLocation == -1)
    {
        std::cerr << "Uniform 'brightness' was not found\n";
        glDeleteProgram(shaderProgram);
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    // 第三步：创建正方形的 VAO/VBO，并配置位置和颜色两种顶点属性。
    // GLuint 是 OpenGL 对象编号；用引用参数让函数把生成的编号写回这里。
    GLuint VAO = 0;
    GLuint VBO = 0;
    createSquareGeometry(VAO, VBO);

    renderLoop(window, VAO, shaderProgram, brightnessLocation);

    // 第五步：释放本程序创建的 OpenGL 对象和 GLFW 窗口资源。
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteProgram(shaderProgram);
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}

GLFWwindow *initializeWindow()
{
    // 创建并配置 OpenGL 窗口。
    // 返回值：成功时返回窗口指针；任一步骤失败时返回 nullptr。
    // GLFW 管理窗口、OpenGL 上下文和输入事件；初始化失败就无法继续。
    if (!glfwInit())
    {
        std::cerr << "Failed to initialize GLFW\n";
        return nullptr;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // 创建窗口。最后两个 nullptr 表示窗口模式而非全屏，且不与其他窗口共享上下文。
    GLFWwindow *window =
        glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "OpenGL Square", nullptr, nullptr);
    if (window == nullptr)
    {
        std::cerr << "Failed to create GLFW window\n";
        glfwTerminate();
        return nullptr;
    }

    // 让此窗口的 OpenGL 上下文成为当前上下文，后续 OpenGL 调用作用于它。
    glfwMakeContextCurrent(window);
    // 注册回调：framebuffer 尺寸变化时，GLFW 会调用该函数更新视口。
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    // GLAD 根据当前上下文加载 OpenGL 函数指针；必须在上下文创建并设为当前之后。
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cerr << "Failed to initialize GLAD\n";
        glfwDestroyWindow(window);
        glfwTerminate();
        return nullptr;
    }

    // 回调处理之后的尺寸变化；这里单独设置启动时的初始视口。
    int framebufferWidth;
    int framebufferHeight;
    glfwGetFramebufferSize(window, &framebufferWidth, &framebufferHeight);
    glViewport(0, 0, framebufferWidth, framebufferHeight);

    return window;
}

GLuint compileShader(GLenum shaderType, const char *source, const char *stageName)
{
    // 编译一个 GLSL 着色器。
    // shaderType：着色器阶段，例如 GL_VERTEX_SHADER。
    // source：GLSL 源码；stageName：用于错误信息的阶段名称。
    // 返回值：成功时返回着色器对象编号，失败时返回 0。
    // 创建指定类型的着色器对象，把 GLSL 源码交给 OpenGL 并编译。
    GLuint shader = glCreateShader(shaderType);
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);

    GLint success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        // 编译失败时读取该着色器自己的日志，便于定位 GLSL 错误。
        char infoLog[512];
        glGetShaderInfoLog(shader, sizeof(infoLog), nullptr, infoLog);
        std::cerr << stageName << " shader compilation failed:\n"
                  << infoLog << '\n';
        glDeleteShader(shader);
        return 0;
    }

    return shader;
}

GLuint createShaderProgram()
{
    // 编译顶点/片段着色器并链接成可用于绘制的程序。
    // 返回值：成功时返回程序编号，失败时返回 0。
    // 顶点着色器负责处理顶点；片段着色器负责输出片段颜色。
    GLuint vertexShader =
        compileShader(GL_VERTEX_SHADER, vertexShaderSource, "Vertex");
    if (vertexShader == 0)
    {
        return 0;
    }

    GLuint fragmentShader =
        compileShader(GL_FRAGMENT_SHADER, fragmentShaderSource, "Fragment");
    if (fragmentShader == 0)
    {
        glDeleteShader(vertexShader);
        return 0;
    }

    // 两个阶段都编译成功后，才能将它们链接成一个绘制程序。
    GLuint shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);

    GLint success;
    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
    if (!success)
    {
        // 链接失败日志属于 program，而不是某个单独的 shader。
        char infoLog[512];
        glGetProgramInfoLog(shaderProgram, sizeof(infoLog), nullptr, infoLog);
        std::cerr << "Shader program linking failed:\n"
                  << infoLog << '\n';
        glDeleteProgram(shaderProgram);
        shaderProgram = 0;
    }

    // 链接成功后，程序对象已包含编译结果，可以删除临时 shader 对象。
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
    return shaderProgram;
}

void createSquareGeometry(GLuint &VAO, GLuint &VBO)
{
    // 创建正方形的 VAO/VBO，并配置位置与颜色属性。
    // VAO、VBO 通过引用传入，函数会把新创建的对象编号写回调用者的变量。
    // VAO 保存顶点属性的读取配置；VBO 保存实际的顶点数字。
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    // 将 CPU 数组复制到当前绑定的 VBO；sizeof 给出总字节数。
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    // 一个顶点包含 8 个 float：位置 3 个，颜色 3 个 2个纹理。
    // stride 是相邻顶点起点之间的字节数。
    const GLsizei stride = 8 * sizeof(float);

    // 属性 0 对应着色器的 aPos：从每组开头读取 3 个 float。
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, (void *)0);
    glEnableVertexAttribArray(0);

    // 属性 1 对应 aColor：跳过位置的 3 个 float，再读取颜色的 3 个 float。
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride,
                          (void *)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    // 属性2 对应纹理坐标;跳过位置和颜色共6个float，再读 u、v。
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, stride, (void *)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);
    // VAO 已记录配置，解除绑定便于避免后续误改；绘制前会重新绑定它。
    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void renderLoop(GLFWwindow *window, GLuint VAO, GLuint shaderProgram,
                GLint brightnessLocation)
{
    // 持续处理输入并绘制正方形，直到窗口收到关闭请求。
    // 参数分别是窗口、顶点配置、着色器程序和亮度 uniform 的位置。
    // 一帧一帧绘制，直到收到窗口关闭请求。
    while (!glfwWindowShouldClose(window))
    {
        // 处理按键等输入。
        processInput(window);

        // 设置清屏颜色，并清除上一帧的颜色缓冲区。
        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // 选择着色器程序，设置本次绘制统一使用的亮度。
        glUseProgram(shaderProgram);
        glUniform1f(brightnessLocation, 0.5f);
        // 绑定正方形顶点配置；三角形带使用 4 个顶点组成两个三角形。
        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

        // 显示后台缓冲区画好的图像，并处理窗口系统事件。
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
}

void processInput(GLFWwindow *window)
{
    // 处理本帧输入；当前只检测 ESC，并据此请求关闭窗口。
    // GLFW_PRESS 表示 ESC 当前处于按下状态；设置关闭标记后循环会结束。
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
    {
        glfwSetWindowShouldClose(window, true);
    }
}

void framebuffer_size_callback(GLFWwindow *window, int width, int height)
{
    // GLFW 在 framebuffer 尺寸变化时调用此回调。
    // width、height 是新的像素尺寸，用于同步 OpenGL 视口。
    // framebuffer 尺寸变化后，让 OpenGL 视口覆盖新的整个绘图区域。
    glViewport(0, 0, width, height);
}
