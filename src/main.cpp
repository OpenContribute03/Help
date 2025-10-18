#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include "todo.h"

void loadTasks(const std::string& filename, std::vector<std::string>& tasks) {
    std::ifstream file(filename);
    std::string task;
    while (std::getline(file, task)) {
        tasks.push_back(task);
    }
}

void saveTasks(const std::string& filename, const std::vector<std::string>& tasks) {
    std::ofstream file(filename);
    for (const auto& task : tasks) {
        file << task << std::endl;
    }
}

void listTasks(const std::vector<std::string>& tasks) {
    for (size_t i = 0; i < tasks.size(); ++i) {
        std::cout << i + 1 << ". " << tasks[i] << std::endl;
    }
}

void addTask(std::vector<std::string>& tasks, const std::string& task) {
    tasks.push_back(task);
}

void removeTask(std::vector<std::string>& tasks, size_t index) {
    if (index < tasks.size()) {
        tasks.erase(tasks.begin() + index);
    } else {
        std::cerr << "Invalid task number." << std::endl;
    }
}

int main(int argc, char* argv[]) {
    std::vector<std::string> tasks;
    const std::string filename = "data/todos.txt";

    loadTasks(filename, tasks);

    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " [list|add|remove] [task]" << std::endl;
        return 1;
    }

    std::string command = argv[1];

    if (command == "list") {
        listTasks(tasks);
    } else if (command == "add" && argc == 3) {
        addTask(tasks, argv[2]);
        saveTasks(filename, tasks);
    } else if (command == "remove" && argc == 3) {
        size_t index = std::stoi(argv[2]) - 1;
        removeTask(tasks, index);
        saveTasks(filename, tasks);
    } else {
        std::cerr << "Invalid command or arguments." << std::endl;
        return 1;
    }

    return 0;
}