const a = Number(prompt("Enter first integer:")) || 0
const b = Number(prompt("Enter second integer:")) || 0
const c = Number(prompt("Enter third integer:")) || 0
const sum = a + b + c
const product = a * b * c
const average = sum / 3
document.getElementById("output").innerText = `Sum: ${sum} Product: ${product} Average: ${average}`
