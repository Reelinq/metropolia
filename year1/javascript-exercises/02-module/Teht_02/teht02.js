const count = Number(prompt("How many participants?")) || 0
const names = []
for (let i = 0; i < count; i++) names.push(prompt("Name for participant " + (i + 1)))
names.sort((a, b) => a.localeCompare(b))
const ol = document.createElement("ol")
for (const name of names) { const li = document.createElement("li"); li.textContent = name; ol.appendChild(li) }
document.getElementById("output").appendChild(ol)
