let times = parseInt(prompt("How many dice rolls?"), 10)
if (isNaN(times) || times < 0) times = 0
let sum = 0
for (let i = 0; i < times; i++) {
  let roll = Math.floor(Math.random() * 6) + 1
  sum = sum + roll
}
document.getElementById("output").innerText = "Rolled " + times + " dice. Sum of results: " + sum
