#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>

/**
 顶点（vertex）：图形上的一个点。一个三角形有三个顶点。
顶点属性（vertex attribute）：描述顶点的数据。位置、颜色、纹理坐标都可以是属性。你现在先只使用位置 x、y、z。
VBO：存放这些顶点数据的缓冲区。
VAO：记录 OpenGL 应该如何读取这些数据，例如“属性 0 是 3 个 float”。
顶点着色器：GPU 对每个顶点执行的小程序。你代码里的 aPos 是它接收的顶点位置，gl_Position 是处理后的输出位置。
光栅化：把几何图形转换成屏幕上需要着色的一批像素位置。
片段着色器：决定每个片段的颜色。你写的橙色 FragColor 就是在这里输出的。
 *
 * C++ 准备顶点数据
    ↓
  VBO 保存数据，VAO 描述如何读取
    ↓
  顶点着色器处理每个顶点的位置
    ↓
  OpenGL 按三角形规则连接顶点
    ↓
  光栅化：找出三角形覆盖了哪些屏幕像素
    ↓
  片段着色器决定这些像素是什么颜色
    ↓
  画面显示到窗口
 *
 */

void framebuffer_size_callback(GLFWwindow *window, int width, int height);
void processInput(GLFWwindow *window);
// settings
const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;

const char *vertexShaderSource = "#version 330 core\n"
                                 "layout (location = 0) in vec3 aPos;\n"
                                 "void main()\n"
                                 "{\n"
                                 "   gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
                                 "}\0";
const char *fragmentShaderSource = "#version 330 core\n"
                                   "out vec4 FragColor;\n"
                                   "void main()\n"
                                   "{\n"
                                   "   FragColor = vec4(1.0f, 0.5f, 0.2f, 1.0f);\n"
                                   "}\n\0";
float vertices[] = {
  -0.5f,0.5f, 0.0f, // 第一个顶点:x,y,z
    0.5f, 0.5f, 0.0f,   // 第二个顶点
    0.0f, -0.5f, 0.0f    // 第三个顶点
};
unsigned int VAO; //  负责记录顶点数据怎么解释 顶点数组对象 保存一份读取说明 及VAO会记住属性0是vec3从对应的VBO里按指定的格式读取
unsigned int VBO; // 负责存顶点数据   顶点缓冲对象
/**
 * VBO：实际的数据  [x0, y0, z0, x1, y1, z1, ...]
VAO：解释数据的规则 location=0、3个float、步长是多少……
 */
int main()
{

    // 初始化GLFW库
    glfwInit();
    // 设置GLFW相关配置（指定OpenGL版本和配置文件）
    // 设置OpenGL主版本为3
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    // 设置OpenGL次版本为3（即使用OpenGL 3.3）
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    // 设置使用核心模式（Core Profile），只包含现代OpenGL功能
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    // 苹果系统可能需要开启此行（启用向前兼容模式），此处注释掉
    // glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    // 创建GLFW窗口对象
    // 参数：宽度、高度、窗口标题、全屏模式（NULL为窗口模式）、共享上下文（NULL为不共享）
    GLFWwindow *window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "LearnOpenGL", NULL, NULL);

    // 检测窗口是否创建成功
    if (window == NULL)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate(); // 终止GLFW库，释放资源
        return -1;
    }

    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    // glad: load all OpenGL function pointers
    // ---------------------------------------
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }
    int framebufferWidth;
    int framebufferHeight;
    glfwGetFramebufferSize(window, &framebufferWidth, &framebufferHeight);
    glViewport(0, 0, framebufferWidth, framebufferHeight);
    // 创建 VAO和VBO
    glGenVertexArrays(1, &VAO); // 要创建几个,把新编号写到哪里
    glGenBuffers(1, &VBO);      // 要创建几个把新编号写
    // 绑定VAO和VBO,并把顶点数据复制到VBO
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO); // GL_ARRAY_BUFFER:告诉 glBindBuffer，要绑定的是“顶点属性数据缓冲区”这个类型。
    /**
     * glBufferData  把数据装进VBO
     * GL_ARRAY_BUFFER：要填充当前绑定的顶点缓冲区。
      sizeof(vertices)：数据大小，单位是字节。
      vertices：数据从哪里来；这里是 C++ 数组。
      GL_STATIC_DRAW：告诉 OpenGL 这批数据大致会被反复绘制、很少修改。这是用途提示，不是禁止修改的开关。
     */
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    // 告诉opengl 如何把VBO中的数据交给着色器的aPos glVertexAttribPointer：说明如何从 VBO 里取数据
    /**
     * 0：属性编号 0，对应着色器里的 layout (location = 0)。
       3：每个顶点属性读 3 个数，对应 vec3，也就是 x、y、z。
       GL_FLOAT：每个数的类型是 float。
       GL_FALSE：不对读出的数值做归一化处理。
       3 * sizeof(float)：相邻两个顶点的起始位置相差多少字节；这里每个顶点正好是 3 个 float。
       (void *)0：从 VBO 的第 0 个字节开始读取。这里表示缓冲区内的偏移量，不是去读取 C++ 地址 0
     */
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void *)0);
    // 它启用属性 0，也就是让着色器的 aPos 能收到顶点数据。你文件里已经有这行，把它从后面挪到 glVertexAttribPointer 后面即可。
    glEnableVertexAttribArray(0);
    // create vertex shader 创建一个顶点着色器对象
    unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
    // attach shader source code to the shader object and compile the shader
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);
    int success;
    char infoLog[512];
    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
    // compile error check
    if (!success)
    {
        glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n"
                  << infoLog << std::endl;
    }
    // create fragement shader 创建一个片段着色器对象
    unsigned int fragementsShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragementsShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragementsShader);
    // create shader program 创建一个着色器程序对象
    unsigned int shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, fragementsShader);
    glAttachShader(shaderProgram, vertexShader);
    // 它负责把顶点着色器和片段着色器链接成可用的着色器程序。
    glLinkProgram(shaderProgram);
    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
    if (!success)
    {
        glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n"
                  << infoLog << std::endl;
    }
    // 链接成功后，着色器对象可以删除；shaderProgram 仍然可用
    glDeleteShader(vertexShader);
    glDeleteShader(fragementsShader);
    // 是 C++ 的 while 循环：只要窗口还没被标记为关闭，就不断执行循环体。这样程序才能持续刷新窗口，而不是运行一瞬间就退出。
    while (!glfwWindowShouldClose(window))
    {
        // 检测输入,比如按esc关闭窗口
        processInput(window);
        // 设置清屏颜色,并清除上一帧的画面 设置下一次清屏用的背景色。
        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        // ：真正清除上一帧的颜色画面。glClearColor 是设置颜色，glClear 才执行清除。
        glClear(GL_COLOR_BUFFER_BIT);
        // 选择本次绘制要用的着色器程序和顶点数据
        glUseProgram(shaderProgram); // 告诉opengl这次绘制使用那个着色器程序
        glBindVertexArray(VAO);      // 选择记录了顶点读取规则的VAO
        // 用3个顶点画一个三角形 ：开始绘制。GL_TRIANGLES 表示按三角形组装顶点；0 是从第 0 个顶点开始；最后的 3 是绘制 3 个顶点。
        glDrawArrays(GL_TRIANGLES, 0, 3);
        // 显示刚画好的画面,并处理窗口事件 把后台绘制好的画面切换到窗口显示。
        glfwSwapBuffers(window);
        // 处理键盘、窗口关闭等事件。
        glfwPollEvents();
    }
    // 释放创建的 OpenGL 和 GLFW 资源
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteProgram(shaderProgram);
    glfwTerminate();
    return 0;
}

// process all input: query GLFW whether relevant keys are pressed/released this frame and react accordingly
// ---------------------------------------------------------------------------------------------------------
void processInput(GLFWwindow *window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}

// glfw: whenever the window size changed (by OS or user resize) this callback function executes
// ---------------------------------------------------------------------------------------------
void framebuffer_size_callback(GLFWwindow *window, int width, int height)
{
    // make sure the viewport matches the new window dimensions; note that width and
    // height will be significantly larger than specified on retina displays.
    glViewport(0, 0, width, height);
}