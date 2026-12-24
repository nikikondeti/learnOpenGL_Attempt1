#include <glad/glad.h>
#include <GLFW/glfw3.h> //do I need this?
#include <iostream>

//comments = my own understanding explained in my own words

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

    glViewport(0, 0, 800, 600); //size of rendering window to know the data + coor 
    //whenever the user resizes the window, the viewport must be adjusted too
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    //keep drawing images with user input until told to stop -- render loop
    while (!glfwWindowShouldClose(window)) {

        //input
        processInput(window);

        //rendering commands for each frame here
            //clear the screen's color buffer
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f); //specificy color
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

