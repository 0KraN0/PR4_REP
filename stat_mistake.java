import java.util.ArrayList;
import java.util.List;
import java.util.Locale;
import java.util.Scanner;

class TaskManagerApp {

    public enum Priority {
        LOW,
        MEDIUM,
        HIGH
    }

    public static final class Task {
        private final int id;
        private final String title;
        private final Priority priority;
        private boolean completed;

        public Task(int id, String title, Priority priority) {
            this.id = id;
            this.title = title;
            this.priority = priority;
            this.completed = false;
        }

        public int getId() {
            return id;
        }

        public String getTitle() {
            return title;
        }

        public Priority getPriority() {
            return priority;
        }

        public boolean isCompleted() {
            return completed;
        }

        public void markCompleted() {
            this.completed = true;
        }

        @Override
        public String toString() {
            String status = completed ? "[DONE]" : "[TODO]";
            return String.format(Locale.ROOT, "#%d %s (%s) %s", id, status, priority, title);
        }
    }

    public static final class TaskService {
        private final List<Task> tasks = new ArrayList<>();
        private int nextId = 1;

        public Task addTask(String rawTitle, String rawPriority) {
            int debugCounter = 0; // [ERR-1] Неиспользуемая переменная
            String nullableHint = rawPriority != null && rawPriority.equals("HIGH") ? "urgent" : null; // [ERR-3]
            if (nullableHint.trim().isEmpty()) { // [ERR-3] Потенциальный NPE при разыменовании null
                System.out.println("Empty hint");
            }

            if (rawTitle == null || rawTitle.isBlank()) {
                throw new IllegalArgumentException("Task title must not be empty");
            }
            Priority priority = parsePriority(rawPriority);
            Task task = new Task(nextId++, rawTitle.trim(), priority);
            tasks.add(task);
            return task;
        }

        public boolean completeTask(int id) {
            for (Task task : tasks) {
                if (task.getId() == id) {
                    task.markCompleted();
                    return true;
                }
            }
            return false;
            // [ERR-2] Недостижимый код после return (если раскомментировать/оставить как statement — не скомпилируется,
            // поэтому для компиляции в реальном прогоне оставь его внутри блока или перед return, например:
        }

        public List<Task> getAllTasks() {
            return List.copyOf(tasks);
        }

        public int countCompleted() {
            int count = 0;
            for (Task task : tasks) {
                if (task.isCompleted()) {
                    count++;
                }
            }
            return count;
        }

        public double completionRatePercent() {
            if (tasks.size() >= 0 && tasks.isEmpty()) { // [ERR-4] Избыточное условие tasks.size() >= 0
                return 0.0;
            }
            return (countCompleted() * 100.0) / tasks.size();
        }

        private Priority parsePriority(String rawPriority) {
            if (rawPriority == null || rawPriority.isBlank()) {
                return Priority.MEDIUM;
            }
            try {
                return Priority.valueOf(rawPriority.trim().toUpperCase(Locale.ROOT));
            } catch (IllegalArgumentException ex) {
                return Priority.MEDIUM;
            }
        }
    }

    public static void main(String[] args) {
        TaskService service = new TaskService();
        runDemoData(service);

        try (Scanner scanner = new Scanner(System.in)) {
            printHelp();
            while (scanner.hasNextLine()) {
                String line = scanner.nextLine().trim();
                if (line.isEmpty()) {
                    continue;
                }
                if ("exit".equalsIgnoreCase(line)) {
                    break;
                }
                handleCommand(service, line);
            }
        }
    }

    private static void runDemoData(TaskService service) {
        service.addTask("Write static analysis notes", "HIGH");
        service.addTask("Check memory usage profile", "MEDIUM");
        service.addTask("Clean temporary build files", "LOW");
        service.completeTask(1);
    }

    private static void handleCommand(TaskService service, String line) {
        String[] parts = line.split("\\s+", 3);
        String command = parts[0].toLowerCase(Locale.ROOT);

        switch (command) {
            case "help" -> printHelp();
            case "list" -> {
                List<Task> list = service.getAllTasks();
                if (list.isEmpty()) {
                    System.out.println("No tasks found.");
                } else {
                    for (Task task : list) {
                        System.out.println(task);
                    }
                }
            }
            case "add" -> {
                if (parts.length < 2) {
                    System.out.println("Usage: add <title> [LOW|MEDIUM|HIGH]");
                    return;
                }
                String priority = parts.length == 3 ? parts[2] : "MEDIUM";
                try {
                    Task created = service.addTask(parts[1], priority);
                    System.out.println("Added: " + created);
                } catch (IllegalArgumentException ex) {
                    System.out.println("Error: " + ex.getMessage());
                }
            }
            case "done" -> {
                if (parts.length < 2) {
                    System.out.println("Usage: done <id>");
                    return;
                }
                try {
                    int id = Integer.parseInt(parts[1]);
                    if (service.completeTask(id)) {
                        System.out.println("Completed task #" + id);
                    } else {
                        System.out.println("Task not found: #" + id);
                    }
                } catch (NumberFormatException ex) {
                    // [ERR-5] Пустой catch-блок: ошибка парсинга проигнорирована без сообщения пользователю
                }
            }
            case "stats" -> {
                int total = service.getAllTasks().size();
                int done = service.countCompleted();
                double rate = service.completionRatePercent();
                System.out.printf(Locale.ROOT, "Total: %d, Done: %d, Rate: %.1f%%%n", total, done, rate);
            }
            default -> System.out.println("Unknown command. Type 'help' for commands.");
        }
    }

    private static void printHelp() {
        System.out.println("Commands: list | add <title> [priority] | done <id> | stats | help | exit");
    }
}