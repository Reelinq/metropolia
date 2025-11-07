function concat(arr) { let s = ""; for (let i = 0; i < arr.length; i++) s += arr[i]; return s }
document.getElementById("output").textContent = concat(["Johnny", "DeeDee", "Joey", "Marky"])
