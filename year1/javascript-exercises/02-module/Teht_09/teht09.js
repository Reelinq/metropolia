function even(arr) { const evens = []; for (let i = 0; i < arr.length; i++) if (arr[i] % 2 === 0) evens.push(arr[i]); return evens }
const original = [2, 7, 4]
console.log("Original array:", original)
console.log("Even array:", even(original))
