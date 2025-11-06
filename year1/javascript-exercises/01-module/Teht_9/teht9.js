let n = parseInt(prompt("Enter an integer to check for primality:"), 10)
if (isNaN(n)) n = 0
let prime = n > 1
for (let i = 2; i < n; i++) {
    if (n % i === 0) {
        prime = false
        break
    }
}
const out = prime ? `${n} is a prime number.` : `${n} is not a prime number.`
document.getElementById("output").innerText = out
