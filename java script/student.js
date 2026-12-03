const readline = require("readline");
const fileManager = require("./fileManager");
const rl = readline.createInterface({
    input: process.stdin,
    output: process.stdout
});
const students = fileManager.loadStudents();

// --Menu--//
function showmenu() {
    console.log("================================");
    console.log("   Student Management System    ");
    console.log("================================")
    console.log("[1]. Add Student");
    console.log("[2]. View Student");
    console.log("[3]. Search Student");
    console.log("[4]. Delete Student");
    console.log("[5]. Update Student Information");
    console.log("[6]. Exit");
    console.log("-----------------------------")
    rl.question("Enter Your Choice: ",function(choice){
        const cleanChoice = choice.trim();
        if(choice == 1){
            addstudent();
        }
        else if(choice == 2){
            viewstudent();
        }
        else if(choice == 3){
            searchstudent();
        }
        else if(choice == 4){
            deletestudent();
        }
        else if(choice == 5) {
            updatestudent();
        }
        else if(choice == 6){
            console.log("Exiting...");
            rl.close();
        }
        else {
            console.log("Invalid Choice");
            showmenu();
        }

    });
}
// Adding student
function addstudent(){
    rl.question("Enter Student ID: ",function(id)
    {const idNum = Number(id);
    {
    if(isNaN(idNum)){
        console.log("id must be a number");
        showmenu();
         return;
    }
        for(let i = 0; i < students.length; i++){
            if(students[i].id === idNum) {
                console.log("Student ID already exists");
                showmenu();
                return;
            }
        }
        
         {
    rl.question("Enter Student Name: ",function(name)
    { if (name.trim()==="") {
        console.log("!Error: Student name cannot be empty.")
        showmenu();
        return;
    
    }
        {
    rl.question("Enter Age: ",function(age){
        rl.question("Enter Semester: ",function(semester) {
            const semNum=Number(semester);
            if (isNaN(semNum) || !Number.isInteger(semNum) || semNum < 1 || semNum > 8) {
        console.log("Error: Semester must be a whole number between 1 and 8!");
        showmenu();
        return;}
        {
            rl.question("Enter Gpa: ",function(gpa){
        const gpaNum = Number(gpa);

        // 2. Validate GPA (must be between 0.0 and 4.0)
        if (isNaN(gpaNum) || gpaNum < 0 || gpaNum > 4) {
            console.log("Error: GPA must be a number between 0.0 and 4.0!");
            showmenu();
            return; // Stops execution before saving
        }
    
    
             {
            const student = {
               
                id: idNum,
                name: name,
                age: Number(age),
                semester: Number(semester),
                gpa: Number(gpa)
            };
            students.push(student);
           fileManager.saveStudents(students);
    console.log("\nStudent Added Successfully! ");
    showmenu();
        }
        });
        }
    
    });

});
        }
    

});

};
        
    
    }
    });

}
//viewing student//
function viewstudent(){
    console.log("\n===student===");
    if(students.length===0) {
        console.log("No Student Found");
    }
    else {
        for(let i=0;i<students.length;i++){
            console.log(`\nStudent ${i+1}`);
            console.log(`ID     : ${students[i].id}`);
            console.log(`Name   : ${students[i].name}`);
            console.log(`Age    : ${students[i].age}`);
            console.log(`semester: ${students[i].semester}`);
            console.log(`Gpa    : ${students[i].gpa}`);
            console.log("--------------------");
        
        }
    }
    rl.question("\nPress ENTER to return to main menu...", function() {
        showmenu();
    });

}
// searching student://
function searchstudent(){
    rl.question ("Enter Student ID to Search: ",function(id){
        let found = false;
        for(let i=0;i<students.length;i++){
            if(students[i].id.toLowerCase()===id.toLowerCase()){
                console.log(`\n====Student Found====:`);
                console.log(`ID     : ${students[i].id}`);
                console.log(`Name   : ${students[i].name}`);
                console.log(`Age    : ${students[i].age}`);
                console.log(`Semester: ${students[i].semester}`);
                console.log(`Gpa    : ${students[i].gpa}`);
                console.log(`Position: ${i+1}`);
                found = true;
                break;

            }
        }
        if(found===false){
            console.log("\nStudent Not Found");
        }
showmenu();



    });
}
//deleting student
function deletestudent(){
    rl.question("Enter Student ID to Delete: ",function(id){
        let found = false;
        for(let i=0;i<students.length;i++){
            if(students[i].id.toLowerCase()===id.toLowerCase()){
                students.splice(i,1);
                fileManager.saveStudents(students);
                console.log("\nStudent Deleted Successfully");
                found = true;
                break;
            
            }
        }
        if(!found){
            console.log("\nStudent Not Found");
        }
// start the program //
showmenu()
    });
}
// Updating Student
function updatestudent() {
    rl.question("Enter Student ID: ",function(id) {
        let found = false;
        for(let i=0;i<students.length;i++){
            if(students[i].id == Number(id)){
                console.log(`\n====Student Found====:`);
                console.log(`ID     : ${students[i].id}`);
                console.log(`Name   : ${students[i].name}`);
                console.log(`Age    : ${students[i].age}`);
                console.log(`Semester: ${students[i].semester}`);
                console.log(`Gpa    : ${students[i].gpa}`);
                console.log(`Position: ${i+1}`);
                found = true;
                rl.question("Choose option to update:\n1. Name\n2. Age\n3. Semester\n4. Gpa\n5. Exit\nEnter your choice: ",function(choice){
                    if(choice==1){
                        rl.question("Enter new name:",function(newName){
                            students[i].name = newName;
                            fileManager.saveStudents(students);
                            console.log("Name updated successfully!");
                            showmenu();
                        });
                    }
                    if(choice==2){
                        rl.question("Enter new age:",function(newAge){
                            students[i].age = Number(newAge);
                            fileManager.saveStudents(students);
                            console.log("Age updated successfully!");
                            showmenu();
                        });
                    }
                    if(choice==3) {
                        rl.question("Enter new semester:",function(newsemester){
                            students[i].semester=newsemester;
                            fileManager.saveStudents(students);
                            console.log("Semester updated successfully:")
                            showmenu();

                        });
                    }
                    if(choice == 4){
                        rl.question("Enter new Gpa:",function(newGpa){
                            students[i].gpa=newGpa;
                            fileManager.saveStudents(students);
                            console.log("Gpa updated successfully!")
                            showmenu();
                        });
                    }


                });
                

               

                
                
            }
        }

    });

}
showmenu();
