function rollDice() { return Math.floor(Math.random() * 6) + 1 }
const out = document.getElementById("output")
const ul = document.createElement("ul")
out.appendChild(ul)
while (true) {
    const r = rollDice()
    const li = document.createElement("li")
    li.textContent = r
    ul.appendChild(li)
    if (r === 6) break
}
