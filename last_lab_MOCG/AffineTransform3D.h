#pragma once
#include <glm/glm.hpp>                    
#include <glm/gtc/matrix_transform.hpp>

// Класс для хранения и применения аффинных преобразований 3D-объекта
// (позиция, поворот, масштаб) и формирования из них модельной матрицы
class AffineTransform3D
{
public:
    AffineTransform3D()
        : m_position(0.f)// Позиция в начале координат (0, 0, 0)
        , m_rotation(0.f)// Нет поворотов (0, 0, 0 градусов)
        , m_scale(1.f)// Единичный масштаб (1, 1, 1) — объект не увеличен/не уменьшен
    {
    }

    const glm::vec3& getPosition() const { return m_position; }  // Возвращает текущую позицию
    const glm::vec3& getRotation() const { return m_rotation; }  // Возвращает текущие углы поворота (Эйлеровы углы в градусах)
    const glm::vec3& getScale()    const { return m_scale; }     // Возвращает текущий масштаб

    void setPosition(const glm::vec3& p) { m_position = p; }  // Устанавливает новую позицию (перезаписывает старую)
    void setRotation(const glm::vec3& r) { m_rotation = r; }  // Устанавливает новые углы поворота (перезаписывает)
    void setScale(const glm::vec3& s) { m_scale = s; }     // Устанавливает новый масштаб по всем осям (перезаписывает)
    void setScale(float s) { m_scale = glm::vec3(s); }  // Устанавливает uniform-масштаб (одинаковый по X, Y, Z)


    void translate(const glm::vec3& d) { m_position += d; }  // Сдвигает объект на вектор d (добавляет к текущей позиции)
    void rotate(const glm::vec3& d) { m_rotation += d; }  // Добавляет углы поворота d к текущим углам
    void scale(const glm::vec3& s) { m_scale *= s; }     // Умножает текущий масштаб на s (накопительное масштабирование)


    glm::mat4 getModelMatrix() const
    {
        glm::mat4 m(1.f);  // Создаём единичную матрицу 4x4 (нейтральная для умножения)

        // Применяем трансформации в порядке: T (translate) → R (rotate) → S (scale)
        // Этот порядок означает: сначала масштабируем, потом вращаем, потом переносим
        // (в коде порядок обратный из-за умножения матриц справа налево)

        m = glm::translate(m, m_position);  // 1. Перенос: сдвигаем объект в позицию m_position

        // 2. Вращения вокруг осей (применяются последовательно: X → Y → Z)
        m = glm::rotate(m, glm::radians(m_rotation.x), glm::vec3(1, 0, 0));  // Вращение вокруг оси X (pitch)
        m = glm::rotate(m, glm::radians(m_rotation.y), glm::vec3(0, 1, 0));  // Вращение вокруг оси Y (yaw)
        m = glm::rotate(m, glm::radians(m_rotation.z), glm::vec3(0, 0, 1));  // Вращение вокруг оси Z (roll)
        // glm::radians() конвертирует градусы в радианы (OpenGL работает с радианами)

        m = glm::scale(m, m_scale);  // 3. Масштабирование: изменяем размер объекта по осям X, Y, Z

        return m;  // Возвращаем итоговую модельную матрицу Model
    }

private:
    glm::vec3 m_position;  // Позиция объекта в мировых координатах (x, y, z)
    glm::vec3 m_rotation;  // Углы поворота вокруг осей X, Y, Z (Эйлеровы углы в градусах)
    glm::vec3 m_scale;     // Масштаб объекта по осям X, Y, Z (1.0 = исходный размер)
};
