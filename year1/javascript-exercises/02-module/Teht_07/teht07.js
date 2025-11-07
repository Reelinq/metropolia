function rollDiceSides(sides) { return Math.floor(Math.random() * sides) + 1 }
const out = document.getElementById("output")
const ul = document.createElement("ul")
out.appendChild(ul)
const max = Math.max(2, Number(prompt("Enter the number of sides")) || 6)
while (true) {
    const r = rollDiceSides(max)
    const li = document.createElement("li")
    li.textContent = r
    ul.appendChild(li)
    if (r === max) break
}
