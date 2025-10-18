// This file defines the Todo class and its associated methods for managing tasks in the to-do application.

#ifndef TODO_H
#define TODO_H

#include <string>
#include <vector>

class Todo {
public:
    Todo(const std::string& task);
    std::string getTask() const;
    bool isCompleted() const;
    void markCompleted();

private:
    std::string task;
    bool completed;
};

class TodoList {
public:
    void addTask(const std::string& task);
    void removeTask(int index);
    void markTaskCompleted(int index);
    void listTasks() const;
    void loadFromFile(const std::string& filename);
    void saveToFile(const std::string& filename) const;

private:
    std::vector<Todo> tasks;
};

#endif // TODO_H