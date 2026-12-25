#include <glad/glad.h>
#include <GLFW/glfw3.h> //do I need this?
#include <iostream>

//comments = my own understanding explained in my own words

const char *vertexShaderSource = "#version 330 core\n"
    "layout (location = 0) in vec3 aPos;\n"
    "void main()\n"
    "{\n"
    "   gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
    "}\0";

const char *fragmentShaderSource = "#version 330 core\n "
    "out vec4 FragColor;\n"
    "void main()"
    "{\n"
    "   FragColor = vec4(1.0f, 0.5f, 0.2f, 1.0f);\n"
    "}\n\0";

void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
        glViewport(0, 0, width, height);
};

void processInput(GLFWwindow *window) { //want input control, takes window + key
    //keeps input code organized
    if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) //if user used esc key
        glfwSetWindowShouldClose(window, true);
}
//for initial compile + searching for linker issues 
int main() {
    //instantiating the GLFW window
    glfwInit();
    //telling glfw which ver of openGL to use to get access to gl features
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE); //for macOS only

    //need a window to use GLFW's functions 
    GLFWwindow* window = glfwCreateWindow(800, 600, "LearnOpenGLWindow", NULL, NULL);
    if (window ==  NULL) {
        std:: cout << "Failed to create a GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    //GLAD manages function ptrs for opengl so need to initialize it to call an opengl function
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) { 
        std::cout << "Failed to initalize GLAD" << std::endl;
        return -1;
    }


    //write the vertex shader in shader language GLSL
    unsigned int vertexShader;
    vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);
    //checking if glShaderSource compiled (for compile errors)
    int success;
    char infoLog[512];
    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);

    if (!success) {
        glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
        std:: cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl; 
    }


    //fragment shader = calculating color output of pixels
    unsigned int fragmentShader;
    fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);
    //checking for compile errors
    glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
        std:: cout << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n" << infoLog << std::endl;
    }


    //vertex input
    float vertices[] = { //c-style array?
        -0.5f, -0.5f, 0.0f, 
        0.5f, -0.5f, 0.0f,
        0.0f, 0.5f, 0.0f //z is zero to make depth 0 for 2d orientation
    };

    unsigned int VBO;
    glGenBuffers(1, &VBO); //vertex buffer obj
    glBindBuffer(GL_ARRAY_BUFFER, VBO); //stored vertex within memory using buffer obj
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

   

    



    glViewport(0, 0, 800, 600); //size of rendering window to know the data + coor 
    //whenever the user resizes the window, the viewport must be adjusted too
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    //keep drawing images with user input until told to stop -- render loop
    while (!glfwWindowShouldClose(window)) {

        //input
        processInput(window);

        //rendering commands for each frame here
            //clear the screen's color buffer
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f); //specify color
        glClear(GL_COLOR_BUFFER_BIT);

        //check, call events, swap buffers
        glfwSwapBuffers(window); //swap color buffer
        glfwPollEvents(); //chks for keyboard input/mouse movement
    }
    //*an iteration of a render loop = frame
    //clean/delete allocated glfw resources

    glfwTerminate();
    return 0;
}

