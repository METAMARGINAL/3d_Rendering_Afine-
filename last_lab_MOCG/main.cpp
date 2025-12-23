#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <iostream>
#include <vector>

#include "GLShader.h"
#include "GLModel.h"
#include "Models.h"

const unsigned int SCR_WIDTH = 800;   // Ширина окна в пикселях
const unsigned int SCR_HEIGHT = 600;  // Высота окна в пикселях

// Индекс текущей активной модели (0 = quad, 1 = cube, 2 = pyramid)
int currentModelIndex = 0;

void processInput(GLFWwindow* window);  // Обработка ввода (ESC для выхода)
void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods);  // Обработка нажатий клавиш (1/2/3)

// Функция создания и компиляции шейдерной программы
static unsigned int createShaderProgram()
{

    // Исходный код вершинного шейдера в формате raw string literal
    const char* vertexSrc = R"(#version 330 core
layout(location = 0) in vec3 aPos;       // Входной атрибут 0: позиция вершины
layout(location = 1) in vec2 aTexCoord;  // Входной атрибут 1: текстурные координаты
layout(location = 2) in vec3 aNormal;    // Входной атрибут 2: нормаль

out vec2 TexCoord;   // Передаём в фрагментный шейдер текстурные координаты
out vec3 Normal;     // Передаём нормаль (для освещения)
out vec3 FragPos;    // Передаём мировую позицию фрагмента (для расчёта света)

uniform mat4 u_Model;       // Модельная матрица (Model Matrix)
uniform mat4 u_View;        // Видовая матрица (View Matrix)
uniform mat4 u_Projection;  // Матрица проекции (Projection Matrix)

void main()
{
    // Преобразуем вершину в мировые координаты
    vec4 worldPos = u_Model * vec4(aPos, 1.0);
    FragPos = worldPos.xyz;  // Сохраняем мировую позицию для фрагментного шейдера
    
    // Преобразуем нормаль в мировые координаты (учитываем неравномерное масштабирование)
    Normal = mat3(transpose(inverse(u_Model))) * aNormal;
    
    // Передаём текстурные координаты дальше
    TexCoord = aTexCoord;

    // Финальная позиция вершины в clip space: Projection * View * Model * vertex
    gl_Position = u_Projection * u_View * worldPos;
})";

    
    // Исходный код фрагментного шейдера
    const char* fragmentSrc = R"(#version 330 core
out vec4 FragColor;  // Выходной цвет пикселя

in vec2 TexCoord;   // Текстурные координаты (не используются в этой версии)
in vec3 Normal;     // Нормаль фрагмента (из вершинного шейдера)
in vec3 FragPos;    // Мировая позиция фрагмента

uniform vec3 u_ObjectColor;  // Цвет объекта
uniform vec3 u_LightColor;   // Цвет источника света
uniform vec3 u_LightPos;     // Позиция источника света

void main()
{
    // === AMBIENT (фоновое освещение) ===
    float ambientStrength = 0.3;  // Сила фонового света (30%)
    vec3 ambient = ambientStrength * u_LightColor;  // Фоновая составляющая

    // === DIFFUSE (диффузное освещение) ===
    vec3 norm = normalize(Normal);  // Нормализуем нормаль
    vec3 lightDir = normalize(u_LightPos - FragPos);  // Направление от фрагмента к источнику света
    
    // Косинус угла между нормалью и направлением света (чем больше, тем ярче)
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = diff * u_LightColor;  // Диффузная составляющая

    // === ИТОГОВЫЙ ЦВЕТ ===
    vec3 result = (ambient + diffuse) * u_ObjectColor;  // Освещение * цвет объекта
    FragColor = vec4(result, 1.0);  // Финальный цвет пикселя
})";

    
    // Проверяет, успешно ли скомпилировался шейдер или слинковалась программа
    auto checkCompile = [](unsigned int shader, const std::string& type)
        {
            int success;
            char infoLog[1024];

            // Если это шейдер (не программа)
            if (type != "PROGRAM")
            {
                glGetShaderiv(shader, GL_COMPILE_STATUS, &success);  // Проверяем статус компиляции
                if (!success)
                {
                    glGetShaderInfoLog(shader, 1024, nullptr, infoLog);  // Получаем лог ошибок
                    std::cout << "ERROR::SHADER::" << type << "::COMPILATION_FAILED\n"
                        << infoLog << std::endl;
                }
            }
            // Если это программа (линковка)
            else
            {
                glGetProgramiv(shader, GL_LINK_STATUS, &success);  // Проверяем статус линковки
                if (!success)
                {
                    glGetProgramInfoLog(shader, 1024, nullptr, infoLog);  // Получаем лог ошибок
                    std::cout << "ERROR::PROGRAM::LINKING_FAILED\n"
                        << infoLog << std::endl;
                }
            }
        };

    
    // КОМПИЛЯЦИЯ ВЕРШИННОГО ШЕЙДЕРА
    unsigned int v = glCreateShader(GL_VERTEX_SHADER);  // Создаём объект вершинного шейдера
    glShaderSource(v, 1, &vertexSrc, nullptr);          // Загружаем исходный код
    glCompileShader(v);                                 // Компилируем
    checkCompile(v, "VERTEX");                          // Проверяем на ошибки
   
    // КОМПИЛЯЦИЯ ФРАГМЕНТНОГО ШЕЙДЕРА
    unsigned int f = glCreateShader(GL_FRAGMENT_SHADER);  // Создаём объект фрагментного шейдера
    glShaderSource(f, 1, &fragmentSrc, nullptr);          // Загружаем исходный код
    glCompileShader(f);                                   // Компилируем
    checkCompile(f, "FRAGMENT");                          // Проверяем на ошибки

    // СОЗДАНИЕ И ЛИНКОВКА ШЕЙДЕРНОЙ ПРОГРАММЫ
    unsigned int program = glCreateProgram();  // Создаём программу
    glAttachShader(program, v);                // Прикрепляем вершинный шейдер
    glAttachShader(program, f);                // Прикрепляем фрагментный шейдер
    glLinkProgram(program);                    // Линкуем программу
    checkCompile(program, "PROGRAM");          // Проверяем на ошибки линковки

    // ОЧИСТКА (шейдеры больше не нужны, они уже в программе)
    glDeleteShader(v);  // Удаляем вершинный шейдер
    glDeleteShader(f);  // Удаляем фрагментный шейдер

    return program;  // Возвращаем ID шейдерной программы
}


int main()
{
    // ИНИЦИАЛИЗАЦИЯ GLFW
    glfwInit();  // Инициализируем библиотеку GLFW
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);  // Используем OpenGL 3.x
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);  // Конкретно OpenGL 3.3
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);  // Core profile (без устаревших функций)

    // СОЗДАНИЕ ОКНА
    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Lab 3D", nullptr, nullptr);
    if (!window)  // Если окно не создалось
    {
        std::cout << "Failed to create window\n";
        glfwTerminate();  // Завершаем GLFW
        return -1;
    }
    glfwMakeContextCurrent(window);  // Делаем контекст OpenGL текущим для этого окна
    glfwSetKeyCallback(window, key_callback);  // Устанавливаем callback для обработки клавиш

    // ИНИЦИАЛИЗАЦИЯ GLAD (загрузка указателей на функции OpenGL)
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to init GLAD\n";
        return -1;
    }

    // НАСТРОЙКА OPENGL
    glViewport(0, 0, SCR_WIDTH, SCR_HEIGHT);  // Устанавливаем viewport (область рендеринга)
    glEnable(GL_DEPTH_TEST);  // Включаем тест глубины (объекты сзади не рисуются поверх передних)

    // СОЗДАНИЕ ШЕЙДЕРА
    unsigned int programId = createShaderProgram();  // Компилируем и линкуем шейдеры
    GLShader* shader = new GLShader(programId);      // Оборачиваем ID программы в класс GLShader

    // СОЗДАНИЕ ГЕОМЕТРИИ МОДЕЛЕЙ
    std::vector<VertexData> quadV, cubeV, pyrV;      // Массивы вершин для каждой модели
    std::vector<unsigned int> quadI, cubeI, pyrI;    // Массивы индексов

    Models::MakeQuad(quadV, quadI);      // Генерируем плоскость
    Models::MakeCube(cubeV, cubeI);      // Генерируем куб
    Models::MakePyramid(pyrV, pyrI);     // Генерируем пирамиду

    // СОЗДАНИЕ МОДЕЛЕЙ (используют общий шейдер)
    std::vector<GLModel*> models;
    models.push_back(new GLModel(quadV, quadI, shader));   // Модель 0: плоскость
    models.push_back(new GLModel(cubeV, cubeI, shader));   // Модель 1: куб
    models.push_back(new GLModel(pyrV, pyrI, shader));     // Модель 2: пирамида

    // НАСТРОЙКА ТРАНСФОРМАЦИЙ И ЦВЕТОВ
    // Модель 0: Quad (плоскость)
    models[0]->transform().setPosition({ 0.f, 0.f, -3.f });  // Позиция: отодвинуть на 3 единицы по Z
    models[0]->transform().setScale(2.f);                     // Масштаб: увеличить в 2 раза
    models[0]->setColor({ 0.2f, 0.8f, 0.2f });               // Цвет: зелёный

    // Модель 1: Cube (куб)
    models[1]->transform().setPosition({ 0.f, 0.f, -3.f });  // Позиция
    models[1]->transform().setScale(1.5f);                    // Масштаб
    models[1]->setColor({ 0.8f, 0.3f, 0.2f });               // Цвет: красноватый

    // Модель 2: Pyramid (пирамида)
    models[2]->transform().setPosition({ 0.f, 0.f, -3.f });  // Позиция
    models[2]->transform().setScale(1.5f);                    // Масштаб
    models[2]->setColor({ 0.2f, 0.5f, 0.9f });               // Цвет: синий

    // НАСТРОЙКА VIEW И PROJECTION МАТРИЦ
    // View Matrix (упрощённая для варианта на 4: единичная матрица)
    // Камера стоит в начале координат и смотрит вдоль оси -Z
    glm::mat4 view = glm::mat4(1.f);

    // Projection Matrix (перспективная проекция)
    glm::mat4 projection = glm::perspective(
        glm::radians(60.f),  // FoV (Field of View) — угол обзора 60 градусов
        static_cast<float>(SCR_WIDTH) / static_cast<float>(SCR_HEIGHT),  // aspect ratio (соотношение сторон)
        0.1f,   // near plane — ближняя плоскость отсечения (всё ближе не видно)
        100.f   // far plane — дальняя плоскость отсечения (всё дальше не видно)
    );



    // ГЛАВНЫЙ ЦИКЛ РЕНДЕРИНГА
    while (!glfwWindowShouldClose(window))  // Пока окно не закрыто
    {
        // === 1. ОБРАБОТКА ВВОДА ===
        processInput(window);  // Проверяем, нажата ли клавиша ESC

        // === 2. ОЧИСТКА ЭКРАНА ===
        glClearColor(0.1f, 0.1f, 0.1f, 1.f);  // Устанавливаем цвет фона (тёмно-серый)
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);  // Очищаем буферы цвета и глубины

        // === 3. ОБНОВЛЕНИЕ ТРАНСФОРМАЦИИ ===
        // Каждый кадр чуть-чуть вращаем текущую модель
        models[currentModelIndex]->transform().rotate({ 0.2f, 0.5f, 0.f });
        // Добавляем 0.2° по оси X, 0.5° по оси Y, 0° по оси Z → модель крутится

        // === 4. РЕНДЕРИНГ ===
        // Вызываем draw() у текущей модели, передаём View и Projection матрицы
        models[currentModelIndex]->draw(view, projection);

        // === 5. ОБМЕН БУФЕРОВ ===
        // Показываем нарисованный кадр на экране (double buffering)
        glfwSwapBuffers(window);

        // === 6. ОБРАБОТКА СОБЫТИЙ ===
        // Обрабатываем события ОС (нажатия клавиш, движение мыши и т.д.)
        glfwPollEvents();
    }

    // ОЧИСТКА РЕСУРСОВ
    for (auto m : models)  // Удаляем все модели
        delete m;
    delete shader;  // Удаляем шейдер

    glfwTerminate();  // Завершаем работу GLFW
    return 0;
}

// ФУНКЦИЯ ОБРАБОТКИ НЕПРЕРЫВНОГО ВВОДА
void processInput(GLFWwindow* window)
{
    // Если нажата клавиша ESC
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);  // Закрываем окно
}

// CALLBACK ДЛЯ ОБРАБОТКИ НАЖАТИЙ КЛАВИШ
void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
    // Если клавиша была нажата (не отпущена или удерживается)
    if (action == GLFW_PRESS)
    {
        if (key == GLFW_KEY_1) currentModelIndex = 0;  // Клавиша 1 → показать плоскость
        if (key == GLFW_KEY_2) currentModelIndex = 1;  // Клавиша 2 → показать куб
        if (key == GLFW_KEY_3) currentModelIndex = 2;  // Клавиша 3 → показать пирамиду
    }
}
