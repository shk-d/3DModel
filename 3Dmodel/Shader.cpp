#include "Shader.h"
#include <fstream>
#include <sstream>
#include <iostream>

Shader::Shader(const char* vertexPath, const char* fragmentPath) {
    // Загружаем исходники из файлов
    std::string vertexCode, fragmentCode;
    std::ifstream vShaderFile(vertexPath), fShaderFile(fragmentPath);

    if (!vShaderFile.is_open() || !fShaderFile.is_open()) {
        std::cerr << "[Ошибка] Не удалось открыть файлы шейдеров: "
            << vertexPath << " или " << fragmentPath << std::endl;
        ID = 0;
        return;
    }

    std::stringstream vStream, fStream;
    vStream << vShaderFile.rdbuf();
    fStream << fShaderFile.rdbuf();
    vertexCode = vStream.str();
    fragmentCode = fStream.str();

    const char* vCode = vertexCode.c_str();
    const char* fCode = fragmentCode.c_str();

    // --- Компиляция вершинного шейдера ---
    unsigned int vertex = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertex, 1, &vCode, nullptr);
    glCompileShader(vertex);

    GLint success;
    glGetShaderiv(vertex, GL_COMPILE_STATUS, &success);
    if (!success) {
        char infoLog[512];
        glGetShaderInfoLog(vertex, 512, NULL, infoLog);
        std::cerr << "[Ошибка] Вершинный шейдер: " << infoLog << std::endl;
    }

    // --- Компиляция фрагментного шейдера ---
    unsigned int fragment = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragment, 1, &fCode, nullptr);
    glCompileShader(fragment);

    glGetShaderiv(fragment, GL_COMPILE_STATUS, &success);
    if (!success) {
        char infoLog[512];
        glGetShaderInfoLog(fragment, 512, NULL, infoLog);
        std::cerr << "[Ошибка] Фрагментный шейдер: " << infoLog << std::endl;
    }

    if (success) std::cout << "[OK] Шейдер собран\n";


    // --- Линковка программы ---
    ID = glCreateProgram();
    glAttachShader(ID, vertex);
    glAttachShader(ID, fragment);
    glLinkProgram(ID);

    glGetProgramiv(ID, GL_LINK_STATUS, &success);
    if (!success) {
        char infoLog[512];
        glGetProgramInfoLog(ID, 512, NULL, infoLog);
        std::cerr << "[Ошибка] Линковка программы: " << infoLog << std::endl;
        ID = 0;
    }

    // --- Очистка ---
    glDeleteShader(vertex);
    glDeleteShader(fragment);
}

void Shader::use() const {
    if (ID != 0) {
        glUseProgram(ID);
    }
}

void Shader::setInt(const std::string& name, int value) const {
    int loc = glGetUniformLocation(ID, name.c_str());
    if (loc != -1) glUniform1i(loc, value);
}

void Shader::setFloat(const std::string& name, float value) const {
    int loc = glGetUniformLocation(ID, name.c_str());
    if (loc != -1) glUniform1f(loc, value);
}

void Shader::setVec3(const std::string& name, float x, float y, float z) const {
    int loc = glGetUniformLocation(ID, name.c_str());
    if (loc != -1) glUniform3f(loc, x, y, z);
}

void Shader::setVec4(const std::string& name, float x, float y, float z, float w) const {
    int loc = glGetUniformLocation(ID, name.c_str());
    if (loc != -1) glUniform4f(loc, x, y, z, w);
}

void Shader::setMat4(const std::string& name, const float* value) const {
    int loc = glGetUniformLocation(ID, name.c_str());
    if (loc != -1) glUniformMatrix4fv(loc, 1, GL_FALSE, value);
}

bool Shader::isCompiled() const {
    return ID != 0;
}
