#define GLEW_STATIC      // Для статической линковки GLEW
#define GLFW_STATIC      // Для статической линковки GLFW
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <cstdio>

int main() {
    // Инициализация GLFW
    if (!glfwInit()) {
        fprintf(stderr, "Ошибка инициализации GLFW\n");
        return -1;
    }

    // Настройка версии OpenGL 1.0 
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 1);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);
    // Для OpenGL 1.0 параметры совместимости и профиля не задаются
    //glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_FALSE);
    //glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // Создание окна размером 512x512 и контекста OpenGL
    GLFWwindow* window = glfwCreateWindow(512, 512, "Lab 1 - Var 14", nullptr, nullptr);
    if (!window) {
        fprintf(stderr, "Ошибка создания окна\n");
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    // Инициализация GLEW
    glewExperimental = GL_TRUE;  
    GLenum ret = glewInit();
    if (ret != GLEW_OK) {
        fprintf(stderr, "Ошибка GLEW: %s\n", glewGetErrorString(ret));
        return -1;
    }

    // Вывод информации о версиях 
    printf("OpenGL version: %s\n", glGetString(GL_VERSION));
    printf("Renderer: %s\n", glGetString(GL_RENDERER));
    printf("GLEW version: %s\n", glewGetString(GLEW_VERSION));

    // Цвет фона (по варианту 14: 1.0, 1.0, 0.3)
    glClearColor(1.0f, 1.0f, 0.3f, 1.0f);

    // Основной цикл 
    while (!glfwWindowShouldClose(window)) {
        // Очистка буфера цвета
        glClear(GL_COLOR_BUFFER_BIT);

        // Установка цвета фигуры (по варианту 14: 0.5, 0.5, 1.0)
        glColor3f(0.5f, 0.5f, 1.0f);

        // Рисование шестиугольника (координаты правильного шестиугольника с радиусом 0.5)
        glBegin(GL_POLYGON);
        glVertex2f(0.5f, 0.0f);
        glVertex2f(0.25f, 0.433f);
        glVertex2f(-0.25f, 0.433f);
        glVertex2f(-0.5f, 0.0f);
        glVertex2f(-0.25f, -0.433f);
        glVertex2f(0.25f, -0.433f);
        glEnd();

        // Смена буферов и обработка событий
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // Завершение работы
    glfwTerminate();
    return 0;
}