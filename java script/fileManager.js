const fs = require("fs");

function loadStudents() {
    return JSON.parse(
        fs.readFileSync("students.json", "utf-8")
    );
}

function saveStudents(students) {
    fs.writeFileSync(
        "students.json",
        JSON.stringify(students, null, 2)
    );
}
module.exports = {
    loadStudents,
    saveStudents
};