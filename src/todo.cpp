#include "todo.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <filesystem>

ToDo::ToDo() {
    loadTasks();
}

ToDo::~ToDo() {
    saveTasks();
}

void ToDo::addTask(const std::string& task) {
    tasks.push_back(task);
}

void ToDo::removeTask(int index) {
    // accept 1-based index (matches listTasks numbering)
    int idx0 = index - 1;
    if (idx0 >= 0 && static_cast<size_t>(idx0) < tasks.size()) {
        tasks.erase(tasks.begin() + idx0);
    } else {
        std::cerr << "Invalid task index: " << index << std::endl;
    }
}

void ToDo::listTasks() const {
    for (size_t i = 0; i < tasks.size(); ++i) {
        std::cout << i + 1 << ". " << tasks[i] << std::endl;
    }
}

void ToDo::loadTasks() {
    tasks.clear();

    std::filesystem::path dir("data");
    std::filesystem::path filePath = dir / "todos.txt";

    if (!std::filesystem::exists(filePath)) {
        // No file yet, nothing to load
        return;
    }

    std::ifstream file(filePath);
    if (!file.is_open()) {
        std::cerr << "Failed to open todo file for reading: " << filePath.string() << std::endl;
        return;
    }

    std::string line;
    while (std::getline(file, line)) {
        tasks.push_back(line);
    }
}

void ToDo::saveTasks() const {
    std::filesystem::path dir("data");
    std::filesystem::path filePath = dir / "todos.txt";

    std::error_code ec;
    if (!std::filesystem::exists(dir) && !std::filesystem::create_directories(dir, ec)) {
        std::cerr << "Failed to create data directory: " << ec.message() << std::endl;
        return;
    }

    std::ofstream file(filePath, std::ios::out | std::ios::trunc);
    if (!file.is_open()) {
        std::cerr << "Failed to open todo file for writing: " << filePath.string() << std::endl;
        return;
    }

    for (const auto& task : tasks) {
        file << task << std::endl;
    }
}