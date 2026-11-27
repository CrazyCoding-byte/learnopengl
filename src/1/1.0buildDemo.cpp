#include <iostream>   // 包含标准输入输出流库，用于输出错误信息等
#include <GLFW/glfw3.h>  // 包含GLFW库头文件，用于窗口创建、输入处理等

// 函数声明：窗口大小变化时的回调函数（用于调整视口）
void framebuffer_size_callback(GLFWwindow *window, int width, int height);
// 函数声明：处理用户输入的函数（如按键操作）
void processInput(GLFWwindow *window);

// 窗口设置
const unsigned int SCR_WIDTH = 800;  // 窗口初始宽度
const unsigned int SCR_HEIGHT = 600; // 窗口初始高度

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
    // 检查窗口是否创建成功
    if (window == NULL)
    {
        std::cout << "Failed to create GLFW window" << std::endl;  // 输出错误信息
        glfwTerminate();  // 终止GLFW库，释放资源
        return -1;  // 返回错误码
    }

    // 将创建的窗口上下文设置为当前线程的主上下文（OpenGL需要上下文才能工作）
    glfwMakeContextCurrent(window);
    // 注册窗口大小变化的回调函数（当窗口大小改变时自动调用该函数）
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    // 渲染循环（程序主循环，持续运行直到窗口关闭）
    // 循环条件：窗口未被标记为"应该关闭"
    while (!glfwWindowShouldClose(window))
    {
        // 输入处理：检测并处理用户输入（如按键、鼠标等）
        processInput(window);

        // glfw：交换前后缓冲区（双缓冲机制，避免画面闪烁）
        // 前缓冲区用于显示，后缓冲区用于渲染，渲染完成后交换二者
        glfwSwapBuffers(window);
        // glfw：轮询并处理所有待处理的事件（如按键按下、鼠标移动、窗口大小变化等）
        glfwPollEvents();
    }

    // glfw：终止GLFW库，清理所有之前分配的GLFW资源（窗口、上下文等）
    glfwTerminate();
    return 0;  // 程序正常退出
}

// 处理用户输入的函数
void processInput(GLFWwindow *window)
{
    // 检测ESC键是否被按下（GLFW_PRESS表示按下状态）
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);  // 若按下ESC，标记窗口为"应该关闭"
}

// 窗口大小变化时的回调函数
void framebuffer_size_callback(GLFWwindow *window, int width, int height)
{
    // 确保视口（渲染区域）与窗口新尺寸匹配
    // 注意：在视网膜屏等设备上，width和height可能远大于实际窗口尺寸（因像素密度导致）
    glViewport(0, 0, width, height);  // 设置视口坐标（左下角为(0,0)）和宽高
}