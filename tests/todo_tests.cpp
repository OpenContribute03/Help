#include <iostream>
#include <cassert>
#include "todo.h"

void testAddTask() {
    TodoList todoList;
    todoList.addTask("Test task 1");
    assert(todoList.getTasks().size() == 1);
    assert(todoList.getTasks()[0] == "Test task 1");
}

void testRemoveTask() {
    TodoList todoList;
    todoList.addTask("Test task 1");
    todoList.removeTask(0);
    assert(todoList.getTasks().empty());
}

void testListTasks() {
    TodoList todoList;
    todoList.addTask("Test task 2");
    todoList.addTask("Test task 1");
    std::vector<std::string> tasks = todoList.getTasks();
    assert(tasks.size() == 2);
    assert(tasks[0] == "Test task 2");
    assert(tasks[1] == "Test task 1");
}

int main() {
    testAddTask();
    testRemoveTask();
    testListTasks();
    std::cout << "All tests passed!" << std::endl;
    return 0;
}