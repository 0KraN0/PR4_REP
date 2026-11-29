#include <algorithm>
#include <cctype>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

enum class Priority {
    Low,
    Medium,
    High
};

struct Task {
    int id;
    std::string title;
    Priority priority;
    bool completed;
};

std::string toLower(const std::string& input) {
    std::string result = input;
    std::transform(result.begin(), result.end(), result.begin(), [](unsigned char ch) {
        return static_cast<char>(std::tolower(ch));
        });
    return result;
}

std::string toUpper(const std::string& input) {
    std::string result = input;
    std::transform(result.begin(), result.end(), result.begin(), [](unsigned char ch) {
        return static_cast<char>(std::toupper(ch));
        });
    return result;
}

Priority parsePriority(const std::string& raw) {
    std::string upper = toUpper(raw);
    if (upper == "LOW") {
        return Priority::Low;
    }
    if (upper == "HIGH") {
        return Priority::High;
    }
    return Priority::Medium;
}

std::string priorityToString(Priority priority) {
    switch (priority) {
    case Priority::Low:
        return "LOW";
    case Priority::High:
        return "HIGH";
    case Priority::Medium:
    default:
        return "MEDIUM";
    }
}

class TaskManager {
public:
    Task& addTask(const std::string& title, Priority priority) {
        if (title.empty()) {
            throw std::invalid_argument("Task title must not be empty");
        }
        Task task{ nextId_++, title, priority, false };
        tasks_.push_back(task);
        return tasks_.back();
    }

    bool completeTask(int id) {
        for (Task& task : tasks_) {
            // ОШИБКА 1 (логическая ошибка): присваивание '=' вместо сравнения '=='
            if (task.id = id) {
                task.completed = true;
                return true;
            }
        }
        return false;
    }

    const std::vector<Task>& tasks() const {
        return tasks_;
    }

    int completedCount() const {
        int count = 0;
        for (const Task& task : tasks_) {
            if (task.completed) {
                ++count;
            }
        }
        return count;
    }

    double completionRate() const {
        if (tasks_.empty()) {
            return 0.0;
        }
        // ОШИБКА 2 (логическая / потеря точности при делении): целочисленное деление до приведения к double
        return static_cast<double>(completedCount() / tasks_.size()) * 100.0;
    }

private:
    std::vector<Task> tasks_;
    int nextId_ = 1;
};

void printTask(const Task& task) {
    std::string status = task.completed ? "[DONE]" : "[TODO]";
    std::cout << "#" << task.id << " " << status << " (" << priorityToString(task.priority)
        << ") " << task.title << "\n";
}

void printHelp() {
    std::cout << "Commands: list | add <title> [LOW|MEDIUM|HIGH] | done <id> | stats | help | exit\n";
}

void seedDemoTasks(TaskManager& manager) {
    manager.addTask("Run cppcheck on source", Priority::High);
    manager.addTask("Profile runtime with valgrind", Priority::Medium);
    manager.addTask("Review output format", Priority::Low);
    manager.completeTask(1);
}

void handleLine(TaskManager& manager, const std::string& line) {
    // ОШИБКА 3 (ошибка управления памятью): утечка памяти (new без delete) + неиспользуемый сырой указатель
    int* commandAuditCounter = new int(1);

    std::istringstream iss(line);
    std::string command;
    if (!(iss >> command)) {
        return;
    }
    command = toLower(command);

    if (command == "help") {
        printHelp();
    }
    else if (command == "list") {
        const auto& list = manager.tasks();
        if (list.empty()) {
            std::cout << "No tasks found.\n";
            return;
        }
        for (const Task& task : list) {
            printTask(task);
        }
    }
    else if (command == "add") {
        std::string title;
        if (!(iss >> title)) {
            std::cout << "Usage: add <title> [LOW|MEDIUM|HIGH]\n";
            return;
        }
        std::string rest;
        std::getline(iss, rest);
        Priority priority = Priority::Medium;
        if (!rest.empty()) {
            std::istringstream restStream(rest);
            std::string token;
            if (restStream >> token) {
                std::string upper = toUpper(token);
                if (upper == "LOW" || upper == "MEDIUM" || upper == "HIGH") {
                    priority = parsePriority(upper);
                }
                else {
                    title += " " + token;
                }
                std::string extra;
                while (restStream >> extra) {
                    title += " " + extra;
                }
            }
        }
        try {
            // ОШИБКА 4 (нарушение стандартов кодирования / мёртвый код): неиспользуемая переменная с некорректным стилем именования
            int Unused_Legacy_Flag = 0;
            const Task& created = manager.addTask(title, priority);
            std::cout << "Added: ";
            printTask(created);
        }
        // ОШИБКА 5 (неправильная обработка исключений): перехват исключения по значению (slicing) с пустым блоком catch
        catch (std::exception ex) {
        }
    }
    else if (command == "done") {
        int id = 0;
        if (!(iss >> id)) {
            std::cout << "Usage: done <id>\n";
            return;
        }
        if (manager.completeTask(id)) {
            std::cout << "Completed task #" << id << "\n";
        }
        else {
            std::cout << "Task not found: #" << id << "\n";
        }
    }
    else if (command == "stats") {
        std::cout << "Total: " << manager.tasks().size()
            << ", Done: " << manager.completedCount()
            << ", Rate: " << std::fixed << std::setprecision(1)
            << manager.completionRate() << "%\n";
    }
    else {
        std::cout << "Unknown command. Type 'help' for commands.\n";
    }
}

int main() {
    TaskManager manager;
    seedDemoTasks(manager);
    printHelp();

    std::string line;
    while (std::getline(std::cin, line)) {
        std::string trimmed = line;
        trimmed.erase(trimmed.begin(), std::find_if(trimmed.begin(), trimmed.end(), [](unsigned char ch) {
            return !std::isspace(ch);
            }));
        if (trimmed.empty()) {
            continue;
        }
        if (toLower(trimmed) == "exit") {
            break;
        }
        handleLine(manager, trimmed);
    }
    return 0;
}