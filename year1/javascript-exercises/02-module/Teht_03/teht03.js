const dogs = []
for (let i = 0; i < 6; i++) dogs.push(prompt("Enter dog name " + (i + 1)))
dogs.sort((a, b) => b.localeCompare(a))
const ul = document.createElement("ul")
for (const name of dogs) { const li = document.createElement("li"); li.textContent = name; ul.appendChild(li) }
document.getElementById("output").appendChild(ul)
