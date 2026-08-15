[14.08.2026 22:24] Muhammad Rasul: <!DOCTYPE html>
<html lang="ru">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Умный планировщик задач</title>
    <style>
        body { 
            font-family: Arial, sans-serif; 
            background-color: #f7f9fc;
            padding: 20px; 
            max-width: 400px; 
            margin: 0 auto; 
        }
        h1 { text-align: center; color: #333; }
        .input-group { display: flex; gap: 10px; margin-bottom: 20px; }
        input { 
            flex: 1; 
            padding: 12px; 
            border: 1px solid #ccc; 
            border-radius: 8px; 
            font-size: 16px; 
        }
        button { 
            padding: 12px 20px; 
            background-color: #4CAF50; 
            color: white; 
            border: none; 
            border-radius: 8px; 
            cursor: pointer; 
            font-size: 16px; 
        }
        button:hover { background-color: #45a049; }
        ul { list-style: none; padding: 0; }
        li { 
            background: white; 
            margin-bottom: 8px; 
            padding: 12px; 
            border-radius: 8px; 
            display: flex; 
            justify-content: space-between; 
            align-items: center; 
            box-shadow: 0 2px 4px rgba(0,0,0,0.05);
        }
        .task-text {
            cursor: pointer;
            flex: 1;
            word-break: break-all;
        }
        .delete-btn { 
            background-color: #ff5252; 
            color: white; 
            border: none; 
            padding: 6px 10px; 
            border-radius: 6px; 
            cursor: pointer; 
        }
        .delete-btn:hover { background-color: #ff1744; }
    </style>
</head>
<body>

    <h1>Мой Планировщик</h1>
    
    <div class="input-group">
        <input type="text" id="taskInput" placeholder="Что нужно сделать?" onkeypress="checkEnter(event)">
        <button onclick="addTask()">Добавить</button>
    </div>

    <ul id="taskList"></ul>

    <script>
        document.addEventListener("DOMContentLoaded", loadTasks);

        function addTask() {
            let input = document.getElementById("taskInput");
            let taskText = input.value.trim();
            
            if (taskText !== "") {
                let task = { text: taskText, id: Date.now(), completed: false };
                saveTaskToStorage(task);
                renderTask(task);
                input.value = "";
            }
        }

        function checkEnter(event) {
            if (event.key === "Enter") {
                addTask();
            }
        }

        function renderTask(task) {
            let list = document.getElementById("taskList");
            let li = document.createElement("li");
            li.setAttribute("data-id", task.id);
            
            let textDecoration = task.completed ? "line-through" : "none";
            let textColor = task.completed ? "#888" : "#000";

            li.innerHTML = 
                <span class="task-text" onclick="toggleTask(${task.id})" style="text-decoration: ${textDecoration}; color: ${textColor};">${task.text}</span>
                <button class="delete-btn" onclick="deleteTask(${task.id})">Удалить</button>
            ;
            list.appendChild(li);
        }

        function saveTaskToStorage(task) {
            let tasks = JSON.parse(localStorage.getItem("tasks")) || [];
            tasks.push(task);
            localStorage.setItem("tasks", JSON.stringify(tasks));
        }

        function loadTasks() {
            let tasks = JSON.parse(localStorage.getItem("tasks")) || [];
            tasks.forEach(task => renderTask(task));
        }

        function toggleTask(id) {
            let tasks = JSON.parse(localStorage.getItem("tasks")) || [];
            tasks = tasks.map(task => {
                if (task.id === id) {
                    task.completed = !task.completed;
                }
                return task;
            });
            localStorage.setItem("tasks", JSON.stringify(tasks));
[14.08.2026 22:24] Muhammad Rasul: // Перерисовываем список заново, чтобы обновить стили
            let list = document.getElementById("taskList");
            list.innerHTML = "";
            tasks.forEach(task => renderTask(task));
        }

        function deleteTask(id) {
            let li = document.querySelector([data-id="${id}"]);
            if (li) li.remove();

            let tasks = JSON.parse(localStorage.getItem("tasks")) || [];
            tasks = tasks.filter(task => task.id !== id);
            localStorage.setItem("tasks", JSON.stringify(tasks));
        }
    </script>
</body>
</html>