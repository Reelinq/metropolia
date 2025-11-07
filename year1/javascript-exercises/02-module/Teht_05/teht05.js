const arr = []
while (true) {
    const n = Number(prompt("Enter a number"))
    if (arr.includes(n)) { alert("Number has already been given"); break }
    arr.push(n)
}
arr.sort((a, b) => a - b)
console.log(arr)
