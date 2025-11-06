const y = Number(prompt("Enter a year:")) || 0
const isLeap = y % 4 === 0 && (y % 100 !== 0 || y % 400 === 0)
document.getElementById("output").innerText = `${y} is ${isLeap ? "" : "not "}a leap year.`
