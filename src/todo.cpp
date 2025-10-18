// This file contains the implementation of the ToDo class and its associated methods for managing tasks.

#include "todo.h"
#include <fstream>
#include <iostream>
#include <sstream>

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
    if (index >= 0 && index < tasks.size()) {
        tasks.erase(tasks.begin() + index);
    } else {
        std::cerr << "Invalid task index." << std::endl;
    }
}

void ToDo::listTasks() const {
    for (size_t i = 0; i < tasks.size(); ++i) {
        std::cout << i + 1 << ". " << tasks[i] << std::endl;
    }
}

void ToDo::loadTasks() {
    std::ifstream file("data/todos.txt");
    std::string line;
    while (std::getline(file, line)) {
        tasks.push_back(line);
    }
}

void ToDo::saveTasks() const {
    std::ofstream file("data/todos.txt");
    for (const auto& task : tasks) {
        file << task << std::endl;
    }
}