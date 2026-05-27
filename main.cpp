#include <glad/glad.h>  // 必须最先引入！它包含了正确的 OpenGL 4.6 函数指针
#include <GLFW/glfw3.h>
#include <iostream>

// 声明窗口大小改变的回调函数
void framebuffer_size_callback(GLFWwindow* window, int width, int height);
// 声明输入处理函数
void processInput(GLFWwindow *window);

// penGL 4.6 特有的高级 Debug 回调函数（告别老旧的 glGetError）
void APIENTRY openGLDebugCallback(GLenum source, GLenum type, unsigned int id, GLenum severity,
                                  GLsizei length, const char* message, const void* userParam) {
    // 忽略不重要的通知/性能提示信息，只抓关键错误和警告
    if(severity == GL_DEBUG_SEVERITY_NOTIFICATION) return;

    std::cerr << "\n=================== OPENGL DEBUG ===================" << std::endl;
    std::cerr << "Message: " << message << std::endl;
    std::cerr << "Type: ";
    switch (type) {
        case GL_DEBUG_TYPE_ERROR:               std::cerr << "ERROR"; break;
        case GL_DEBUG_TYPE_DEPRECATED_BEHAVIOR: std::cerr << "DEPRECATED BEHAVIOR"; break;
        case GL_DEBUG_TYPE_UNDEFINED_BEHAVIOR:  std::cerr << "UNDEFINED BEHAVIOR"; break;
        case GL_DEBUG_TYPE_PORTABILITY:         std::cerr << "PORTABILITY"; break;
        case GL_DEBUG_TYPE_PERFORMANCE:         std::cerr << "PERFORMANCE"; break;
        default:                                std::cerr << "OTHER"; break;
    }
    std::cerr << " | Severity: ";
    switch (severity) {
        case GL_DEBUG_SEVERITY_HIGH:            std::cerr << "HIGH"; break;
        case GL_DEBUG_SEVERITY_MEDIUM:          std::cerr << "MEDIUM"; break;
        case GL_DEBUG_SEVERITY_LOW:             std::cerr << "LOW"; break;
        default:                                break;
    }
    std::cerr << "\n====================================================" << std::endl;
}

int main() {
    // 1. 初始化 GLFW 库
    if (!glfwInit()) {
        std::cout << "Failed to initialize GLFW" << std::endl;
        return -1;
    }

    // 2. 配置 GLFW：明确申请使用 OpenGL 4.6 Core Profile
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // 开启高级 Debug 上下文（配合下面的 glDebugMessageCallback 使用）
    glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, GL_TRUE);

    // 3. 创建窗口对象
    GLFWwindow* window = glfwCreateWindow(800, 600, "Modern OpenGL 4.6 - CLion Template", NULL, NULL);
    if (window == NULL) {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window); // 绑定当前上下文
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback); // 注册视口回调

    // 4. 初始化 GLAD (在调用任何 OpenGL 核心函数之前，必须先加载函数指针)
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    // 5. 开启并配置 OpenGL 4.6 的原生 Debug 提示
    int flags;
    glGetIntegerv(GL_CONTEXT_FLAGS, &flags);
    if (flags & GL_CONTEXT_FLAG_DEBUG_BIT) {
        glEnable(GL_DEBUG_OUTPUT);
        glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS); // 开启同步输出，方便你在回调函数里打断点直接定位错误代码行
        glDebugMessageCallback(openGLDebugCallback, nullptr);
        glDebugMessageControl(GL_DONT_CARE, GL_DONT_CARE, GL_DONT_CARE, 0, nullptr, GL_TRUE);
    }

    // 6. 打印环境信息：确认你的显卡驱动是否真的成功开启了 4.6
    std::cout << "GPU Vendor:   " << glGetString(GL_VENDOR) << std::endl;
    std::cout << "GPU Renderer: " << glGetString(GL_RENDERER) << std::endl;
    std::cout << "GL Version:   " << glGetString(GL_VERSION) << std::endl;

    // 7. 渲染循环 (Render Loop)
    while (!glfwWindowShouldClose(window)) {
        // 检测并处理键盘输入
        processInput(window);

        // 渲染指令：设置清屏颜色（这次换个深邃的深蓝色），并执行清屏
        glClearColor(0.1f, 0.15f, 0.23f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // 交换颜色缓冲（双缓冲机制），并轮询系统事件（鼠标移动、键盘按下等）
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // 8. 优雅地退出，释放 GLFW 分配的所有资源
    glfwTerminate();
    return 0;
}

// 每当窗口大小发生改变（无论是拖拽还是最大化），这个回调函数就会被触发
void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    // 确保 OpenGL 的渲染视口贴合新的窗口尺寸
    glViewport(0, 0, width, height);
}

// 处理所有的键盘/鼠标输入
void processInput(GLFWwindow *window) {
    // 如果按下了 ESC 键，就标记窗口应该关闭，从而安全退出主循环
    if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}