const express = require("express");

const app = express();
app.use(express.json());

const PORT = 3000;

const students = [
    {
        id: 1,
        name: "Ali",
        age: 19,
        semester: 2,
        gpa: 3.2
    },
    {
        id: 2,
        name: "Ahmed",
        age: 20,
        semester: 2,
        gpa: 3.5
    }
];

app.get("/", (req, res) => {
    res.send("Student Management API is running!");
});

app.get("/about", (req, res) => {
    res.send("This is the Student Management API.");
});

app.get("/students", (req, res) => {
    res.json(students);
});
app.get("/students/:id", (req, res) => {
    const id = Number(req.params.id);

    const student = students.find(student => student.id === id);

    if (!student) {
        return res.status(404).json({
            message: "Student not found"
        });
    }

    res.json(student);
});
app.post("/students", (req, res) => {
    console.log("🔥 NEW POST CODE IS RUNNING");
    console.log(req.body);
    const { name, age, semester, gpa } = req.body;

    if (!name || !age || !semester || gpa === undefined) {
        return res.status(400).json({
            message: "All fields are required"
        });
    }

    if (typeof name !== "string") {
        return res.status(400).json({
            message: "Name must be a string"
        });
    }

    if (typeof age !== "number" || age <= 0) {
        return res.status(400).json({
            message: "Age must be a positive number"
        });
    }

    if (typeof semester !== "number" || semester <= 0) {
        return res.status(400).json({
            message: "Semester must be a positive number"
        });
    }

    if (typeof gpa !== "number" || gpa < 0 || gpa > 4) {
        return res.status(400).json({
            message: "GPA must be between 0 and 4"
        });
    }

    const newStudent = {
        id: students.length + 1,
        name,
        age,
        semester,
        gpa
    };

    students.push(newStudent);

    res.status(201).json(newStudent);
});
app.listen(PORT, () => {
    console.log(`Server running on http://localhost:3000/students`);
});