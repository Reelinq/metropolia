const who = prompt("Enter student name:") || ""
const r = Math.floor(Math.random() * 4) + 1
let house
if (r === 1) house = "Gryffindor"
else if (r === 2) house = "Slytherin"
else if (r === 3) house = "Hufflepuff"
else house = "Ravenclaw"
document.getElementById("output").innerText = who + ", you are " + house + "."
