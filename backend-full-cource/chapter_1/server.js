//URL => http://localhost:8383
//ip => 127.0.0.1:8383
const express = require('express')
const app = express()
const PORT = 8383

let data = ['james']

//Middleware:
app.use(express.json())
//Type-1 html endpoints
app.get('/',(req,res)=>{
    //this is endpoint 1
    res.send(`
        <body style="background:pink; 
        color: blue;">
        <h1>DATA:</h1>
        <p>${JSON.stringify
        (data)}</p>
        </bode>
        `)
})
app.get('/dashboard',(req,res)=>{
console.log("ooh now i hit /dashboard endpoint")
res.send('<h1>dashboard</h1>')
})
//Type-2 API endpoints (non visual endpoints)
//CRUD-method = create-post read-get update-put delete-delets
app.get('/api/data', (req,res)=>{
    console.log('This one was for data')
    res.send(data)
})
app.post('/api/data', (req,res)=>{
    //someone wants to create a user for exp when they click sign up button.
   // the user clicks the sign up button after entering their credentials,
    // and their browser is wired up to send out a network request
    //  to the server to handle that action
   
    const newEntry = req.body
     console.log(newEntry)
    data.push(newEntry.name)
    res.sendStatus(201)

})
app.delete('/api/data',(req,res)=>{
    data.pop()
    console.log('we deleted the element off the end of array')
    res.sendStatus(203)
})
app.listen(PORT,() => console.log(`Server has started on:${PORT}`))